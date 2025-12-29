// GISAbilitySystemComponent.h

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GISAbilitySystemComponent.generated.h"

UCLASS(meta = (BlueprintSpawnableComponent))
class GASINPUTSYSTEM_API UGISAbilitySystemComponent : public UAbilitySystemComponent
{
    GENERATED_BODY()

public:
    /**
     * Called when an ability input is pressed.
     * - Queues the ability for activation in ProcessAbilityInput
     * - Fires a Gameplay Event so active abilities can react (use "Wait Gameplay Event" node)
     * 
     * Example: Hold LMB (PrimaryAction) then press F (Interact) to trigger combo
     *          Your ability uses "Wait Gameplay Event" with tag "InputTag.Interact"
     */
    void AbilityInputTagPressed(const FGameplayTag& InputTag);

    /**
     * Called when an ability input is released.
     * - Notifies active abilities of release
     * - Fires a Gameplay Event with tag "InputTag.Released.X" for released state
     */
    void AbilityInputTagReleased(const FGameplayTag& InputTag);

    /** Process all queued input - call from PlayerController::PostProcessInput */
    void ProcessAbilityInput(float DeltaTime, bool bGamePaused);
    
    void ClearAbilityInput();

protected:
    virtual void AbilitySpecInputPressed(FGameplayAbilitySpec& Spec) override;
    virtual void AbilitySpecInputReleased(FGameplayAbilitySpec& Spec) override;

    TArray<FGameplayAbilitySpecHandle> InputPressedSpecHandles;
    TArray<FGameplayAbilitySpecHandle> InputReleasedSpecHandles;
    TArray<FGameplayAbilitySpecHandle> InputHeldSpecHandles;
};
