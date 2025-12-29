// GISInputConfig.h

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GISInputConfig.generated.h"

class UInputAction;

USTRUCT(BlueprintType)
struct FGISInputAction
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    TObjectPtr<const UInputAction> InputAction = nullptr;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (Categories = "InputTag"))
    FGameplayTag InputTag;
};

UCLASS(BlueprintType)
class GASINPUTSYSTEM_API UGISInputConfig : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (TitleProperty = "InputAction"))
    TArray<FGISInputAction> NativeInputActions;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (TitleProperty = "InputAction"))
    TArray<FGISInputAction> AbilityInputActions;

    const UInputAction* FindNativeInputActionForTag(const FGameplayTag& InputTag) const;
    const UInputAction* FindAbilityInputActionForTag(const FGameplayTag& InputTag) const;
};
