// GISPlayerController.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GISPlayerController.generated.h"

class UGISAbilitySystemComponent;

UCLASS()
class GASINPUTSYSTEM_API AGISPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "GIS")
    UGISAbilitySystemComponent* GetGISAbilitySystemComponent() const;

protected:
    virtual void PostProcessInput(const float DeltaTime, const bool bGamePaused) override;
};
