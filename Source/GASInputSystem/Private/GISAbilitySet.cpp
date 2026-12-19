// GISAbilitySet.cpp

#include "GISAbilitySet.h"
#include "AbilitySystemComponent.h"
#include "GameplayAbilitySpec.h"

void FGISAbilitySet_GrantedHandles::AddAbilitySpecHandle(const FGameplayAbilitySpecHandle& Handle)
{
    if (Handle.IsValid()) AbilitySpecHandles.Add(Handle);
}

void FGISAbilitySet_GrantedHandles::AddGameplayEffectHandle(const FActiveGameplayEffectHandle& Handle)
{
    if (Handle.IsValid()) GameplayEffectHandles.Add(Handle);
}

void FGISAbilitySet_GrantedHandles::AddAttributeSet(UAttributeSet* Set)
{
    if (Set) GrantedAttributeSets.Add(Set);
}

void FGISAbilitySet_GrantedHandles::TakeFromAbilitySystem(UAbilitySystemComponent* ASC)
{
    if (!ASC) return;

    for (const FGameplayAbilitySpecHandle& Handle : AbilitySpecHandles)
        if (Handle.IsValid()) ASC->ClearAbility(Handle);

    for (const FActiveGameplayEffectHandle& Handle : GameplayEffectHandles)
        if (Handle.IsValid()) ASC->RemoveActiveGameplayEffect(Handle);

    for (UAttributeSet* Set : GrantedAttributeSets)
        ASC->RemoveSpawnedAttribute(Set);

    AbilitySpecHandles.Reset();
    GameplayEffectHandles.Reset();
    GrantedAttributeSets.Reset();
}

void UGISAbilitySet::GiveToAbilitySystem(UAbilitySystemComponent* ASC, FGISAbilitySet_GrantedHandles* OutGrantedHandles, UObject* SourceObject) const
{
    check(ASC);
    if (!ASC->IsOwnerActorAuthoritative()) return;

    for (const FGISAbilitySet_GameplayAbility& AbilityToGrant : GrantedGameplayAbilities)
    {
        if (!IsValid(AbilityToGrant.Ability)) continue;

        FGameplayAbilitySpec AbilitySpec(AbilityToGrant.Ability, AbilityToGrant.AbilityLevel);
        AbilitySpec.SourceObject = SourceObject;
        AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilityToGrant.InputTag);

        const FGameplayAbilitySpecHandle Handle = ASC->GiveAbility(AbilitySpec);
        if (OutGrantedHandles) OutGrantedHandles->AddAbilitySpecHandle(Handle);
    }

    for (const FGISAbilitySet_GameplayEffect& EffectToGrant : GrantedGameplayEffects)
    {
        if (!IsValid(EffectToGrant.GameplayEffect)) continue;

        const FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(EffectToGrant.GameplayEffect, EffectToGrant.EffectLevel, ASC->MakeEffectContext());
        const FActiveGameplayEffectHandle EffectHandle = ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
        if (OutGrantedHandles) OutGrantedHandles->AddGameplayEffectHandle(EffectHandle);
    }

    for (const FGISAbilitySet_AttributeSet& SetToGrant : GrantedAttributes)
    {
        if (!IsValid(SetToGrant.AttributeSet)) continue;

        UAttributeSet* NewSet = NewObject<UAttributeSet>(ASC->GetOwner(), SetToGrant.AttributeSet);
        ASC->AddAttributeSetSubobject(NewSet);
        if (OutGrantedHandles) OutGrantedHandles->AddAttributeSet(NewSet);
    }
}
