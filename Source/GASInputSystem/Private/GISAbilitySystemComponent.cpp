// GISAbilitySystemComponent.cpp

#include "GISAbilitySystemComponent.h"
#include "GISGameplayAbility.h"
#include "GISGameplayTags.h"
#include "AbilitySystemBlueprintLibrary.h"

void UGISAbilitySystemComponent::AbilityInputTagPressed(const FGameplayTag& InputTag)
{
    if (!InputTag.IsValid()) return;

    // Queue abilities for activation
    for (const FGameplayAbilitySpec& AbilitySpec : ActivatableAbilities.Items)
    {
        if (AbilitySpec.Ability && AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
        {
            InputPressedSpecHandles.AddUnique(AbilitySpec.Handle);
            InputHeldSpecHandles.AddUnique(AbilitySpec.Handle);
        }
    }

    //==========================================================================
    // GAMEPLAY EVENT - Fire so active abilities can react to this input
    //
    // USE CASE: Combo inputs, modifier keys, context-sensitive actions
    //
    // Example 1: Charged shot + switch ammo
    //   - Hold LMB to charge (activates GA_ChargedShot)
    //   - In GA_ChargedShot: "Wait Gameplay Event" with InputTag.Interact
    //   - Press F while charging → switches ammo type
    //
    // Example 2: Dash attack combo
    //   - Press Space to dash (activates GA_Dash)
    //   - In GA_Dash: "Wait Gameplay Event" with InputTag.PrimaryAction
    //   - Press LMB during dash → performs dash attack
    //
    // Example 3: Block + parry
    //   - Hold RMB to block (activates GA_Block)
    //   - In GA_Block: "Wait Gameplay Event" with InputTag.Ability1
    //   - Press Q while blocking → parry counter
    //==========================================================================
    SendInputEvent(InputTag);
}

void UGISAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
    if (!InputTag.IsValid()) return;

    for (const FGameplayAbilitySpec& AbilitySpec : ActivatableAbilities.Items)
    {
        if (AbilitySpec.Ability && AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
        {
            InputReleasedSpecHandles.AddUnique(AbilitySpec.Handle);
            InputHeldSpecHandles.Remove(AbilitySpec.Handle);
        }
    }

    // Released uses its own tag ("InputTag.Released.X"), so an ability waiting
    // for a press is not triggered when the button is let go.
    const FGameplayTag ReleasedTag = FGISGameplayTags::GetReleasedTag(InputTag);
    if (ReleasedTag.IsValid())
    {
        SendInputEvent(ReleasedTag);
    }
}

void UGISAbilitySystemComponent::SendInputEvent(const FGameplayTag& EventTag)
{
    // On a client this opens a prediction window, so anything the event triggers can be predicted.
    // With authority it does nothing.
    FScopedPredictionWindow PredictionWindow(this);

    if (!IsOwnerActorAuthoritative())
    {
        ServerSendInputEvent(EventTag, ScopedPredictionKey);
    }

    FGameplayEventData EventData;
    EventData.EventTag = EventTag;
    HandleGameplayEvent(EventTag, &EventData);
}

void UGISAbilitySystemComponent::ServerSendInputEvent_Implementation(FGameplayTag EventTag, FPredictionKey PredictionKey)
{
    FScopedPredictionWindow PredictionWindow(this, PredictionKey);

    // Clients may only send input events, never arbitrary gameplay events
    const FGameplayTag InputRootTag = FGameplayTag::RequestGameplayTag(TEXT("InputTag"), /*ErrorIfNotFound=*/ false);
    if (!InputRootTag.IsValid() || !EventTag.MatchesTag(InputRootTag))
    {
        return;
    }

    FGameplayEventData EventData;
    EventData.EventTag = EventTag;
    HandleGameplayEvent(EventTag, &EventData);
}

void UGISAbilitySystemComponent::ProcessAbilityInput(float DeltaTime, bool bGamePaused)
{
    if (bGamePaused)
    {
        ClearAbilityInput();
        return;
    }

    static TArray<FGameplayAbilitySpecHandle> AbilitiesToActivate;
    AbilitiesToActivate.Reset();

    for (const FGameplayAbilitySpecHandle& SpecHandle : InputPressedSpecHandles)
    {
        if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromHandle(SpecHandle))
        {
            if (AbilitySpec->Ability)
            {
                AbilitySpec->InputPressed = true;

                if (AbilitySpec->IsActive())
                {
                    AbilitySpecInputPressed(*AbilitySpec);
                }
                else
                {
                    const UGISGameplayAbility* AbilityCDO = Cast<UGISGameplayAbility>(AbilitySpec->Ability);
                    if (AbilityCDO && AbilityCDO->GetActivationPolicy() == EGISAbilityActivationPolicy::OnInputTriggered)
                    {
                        AbilitiesToActivate.AddUnique(AbilitySpec->Handle);
                    }
                }
            }
        }
    }

    for (const FGameplayAbilitySpecHandle& SpecHandle : InputHeldSpecHandles)
    {
        if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromHandle(SpecHandle))
        {
            if (AbilitySpec->Ability && !AbilitySpec->IsActive())
            {
                const UGISGameplayAbility* AbilityCDO = Cast<UGISGameplayAbility>(AbilitySpec->Ability);
                if (AbilityCDO && AbilityCDO->GetActivationPolicy() == EGISAbilityActivationPolicy::WhileInputActive)
                {
                    AbilitiesToActivate.AddUnique(AbilitySpec->Handle);
                }
            }
        }
    }

    for (const FGameplayAbilitySpecHandle& Handle : AbilitiesToActivate)
    {
        TryActivateAbility(Handle);
    }

    for (const FGameplayAbilitySpecHandle& SpecHandle : InputReleasedSpecHandles)
    {
        if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromHandle(SpecHandle))
        {
            if (AbilitySpec->Ability)
            {
                AbilitySpec->InputPressed = false;
                if (AbilitySpec->IsActive())
                {
                    AbilitySpecInputReleased(*AbilitySpec);
                }
            }
        }
    }

    InputPressedSpecHandles.Reset();
    InputReleasedSpecHandles.Reset();
}

void UGISAbilitySystemComponent::ClearAbilityInput()
{
    InputPressedSpecHandles.Reset();
    InputReleasedSpecHandles.Reset();
    InputHeldSpecHandles.Reset();
}

void UGISAbilitySystemComponent::AbilitySpecInputPressed(FGameplayAbilitySpec& Spec)
{
    Super::AbilitySpecInputPressed(Spec);
    
    if (Spec.IsActive())
    {
        const UGameplayAbility* Instance = Spec.GetPrimaryInstance();
        PRAGMA_DISABLE_DEPRECATION_WARNINGS
        FPredictionKey PredictionKey = Instance ? 
            Instance->GetCurrentActivationInfo().GetActivationPredictionKey() : 
            Spec.ActivationInfo.GetActivationPredictionKey();
        PRAGMA_ENABLE_DEPRECATION_WARNINGS
        InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, Spec.Handle, PredictionKey);
    }
}

void UGISAbilitySystemComponent::AbilitySpecInputReleased(FGameplayAbilitySpec& Spec)
{
    Super::AbilitySpecInputReleased(Spec);
    
    if (Spec.IsActive())
    {
        const UGameplayAbility* Instance = Spec.GetPrimaryInstance();
        PRAGMA_DISABLE_DEPRECATION_WARNINGS
        FPredictionKey PredictionKey = Instance ? 
            Instance->GetCurrentActivationInfo().GetActivationPredictionKey() : 
            Spec.ActivationInfo.GetActivationPredictionKey();
        PRAGMA_ENABLE_DEPRECATION_WARNINGS
        InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, Spec.Handle, PredictionKey);
    }
}
