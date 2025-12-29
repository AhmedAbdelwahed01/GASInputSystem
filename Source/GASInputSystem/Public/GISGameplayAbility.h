// GISGameplayAbility.h

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GISGameplayAbility.generated.h"

UENUM(BlueprintType)
enum class EGISAbilityActivationPolicy : uint8
{
    OnInputTriggered,
    WhileInputActive,
    OnSpawn,
    Manual
};

UCLASS(Abstract)
class GASINPUTSYSTEM_API UGISGameplayAbility : public UGameplayAbility
{
    GENERATED_BODY()

public:
    UGISGameplayAbility();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Activation")
    EGISAbilityActivationPolicy ActivationPolicy = EGISAbilityActivationPolicy::OnInputTriggered;

    EGISAbilityActivationPolicy GetActivationPolicy() const { return ActivationPolicy; }

protected:
    virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
};
