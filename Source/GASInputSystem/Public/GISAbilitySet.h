// GISAbilitySet.h

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GameplayAbilitySpecHandle.h"
#include "ActiveGameplayEffectHandle.h"
#include "GISAbilitySet.generated.h"

class UGameplayAbility;
class UGameplayEffect;
class UAttributeSet;
class UAbilitySystemComponent;

USTRUCT(BlueprintType)
struct FGISAbilitySet_GameplayAbility
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly)
    TSubclassOf<UGameplayAbility> Ability = nullptr;

    UPROPERTY(EditDefaultsOnly)
    int32 AbilityLevel = 1;

    UPROPERTY(EditDefaultsOnly, Meta = (Categories = "InputTag"))
    FGameplayTag InputTag;
};

USTRUCT(BlueprintType)
struct FGISAbilitySet_GameplayEffect
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly)
    TSubclassOf<UGameplayEffect> GameplayEffect = nullptr;

    UPROPERTY(EditDefaultsOnly)
    float EffectLevel = 1.0f;
};

USTRUCT(BlueprintType)
struct FGISAbilitySet_AttributeSet
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly)
    TSubclassOf<UAttributeSet> AttributeSet = nullptr;
};

USTRUCT(BlueprintType)
struct GASINPUTSYSTEM_API FGISAbilitySet_GrantedHandles
{
    GENERATED_BODY()

    void AddAbilitySpecHandle(const FGameplayAbilitySpecHandle& Handle);
    void AddGameplayEffectHandle(const FActiveGameplayEffectHandle& Handle);
    void AddAttributeSet(UAttributeSet* Set);
    void TakeFromAbilitySystem(UAbilitySystemComponent* ASC);

protected:
    UPROPERTY()
    TArray<FGameplayAbilitySpecHandle> AbilitySpecHandles;

    UPROPERTY()
    TArray<FActiveGameplayEffectHandle> GameplayEffectHandles;

    UPROPERTY()
    TArray<TObjectPtr<UAttributeSet>> GrantedAttributeSets;
};

UCLASS(BlueprintType)
class GASINPUTSYSTEM_API UGISAbilitySet : public UDataAsset
{
    GENERATED_BODY()

public:
    void GiveToAbilitySystem(UAbilitySystemComponent* ASC, FGISAbilitySet_GrantedHandles* OutGrantedHandles, UObject* SourceObject = nullptr) const;

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Abilities", Meta = (TitleProperty = "Ability"))
    TArray<FGISAbilitySet_GameplayAbility> GrantedGameplayAbilities;

    UPROPERTY(EditDefaultsOnly, Category = "Effects", Meta = (TitleProperty = "GameplayEffect"))
    TArray<FGISAbilitySet_GameplayEffect> GrantedGameplayEffects;

    UPROPERTY(EditDefaultsOnly, Category = "Attributes", Meta = (TitleProperty = "AttributeSet"))
    TArray<FGISAbilitySet_AttributeSet> GrantedAttributes;
};
