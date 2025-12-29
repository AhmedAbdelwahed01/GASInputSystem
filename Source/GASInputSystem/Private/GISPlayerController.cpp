// GISPlayerController.cpp

#include "GISPlayerController.h"
#include "GISAbilitySystemComponent.h"
#include "AbilitySystemInterface.h"

UGISAbilitySystemComponent* AGISPlayerController::GetGISAbilitySystemComponent() const
{
    if (PlayerState)
    {
        if (IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(PlayerState))
            return Cast<UGISAbilitySystemComponent>(ASI->GetAbilitySystemComponent());
    }
    
    if (APawn* ControlledPawn = GetPawn())
    {
        if (IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(ControlledPawn))
            return Cast<UGISAbilitySystemComponent>(ASI->GetAbilitySystemComponent());
    }
    
    return nullptr;
}

void AGISPlayerController::PostProcessInput(const float DeltaTime, const bool bGamePaused)
{
    if (UGISAbilitySystemComponent* ASC = GetGISAbilitySystemComponent())
        ASC->ProcessAbilityInput(DeltaTime, bGamePaused);
    
    Super::PostProcessInput(DeltaTime, bGamePaused);
}
