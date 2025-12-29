// GISInputComponent.h

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "GISInputConfig.h"
#include "GISInputComponent.generated.h"

UCLASS()
class GASINPUTSYSTEM_API UGISInputComponent : public UEnhancedInputComponent
{
    GENERATED_BODY()

public:
    template<class UserClass, typename FuncType>
    void BindNativeAction(const UGISInputConfig* InputConfig, const FGameplayTag& InputTag, ETriggerEvent TriggerEvent, UserClass* Object, FuncType Func);

    template<class UserClass, typename PressedFuncType, typename ReleasedFuncType>
    void BindAbilityActions(const UGISInputConfig* InputConfig, UserClass* Object, PressedFuncType PressedFunc, ReleasedFuncType ReleasedFunc, TArray<uint32>& OutBindHandles);

    void RemoveBinds(TArray<uint32>& BindHandles);
};

template<class UserClass, typename FuncType>
void UGISInputComponent::BindNativeAction(const UGISInputConfig* InputConfig, const FGameplayTag& InputTag, ETriggerEvent TriggerEvent, UserClass* Object, FuncType Func)
{
    check(InputConfig);
    if (const UInputAction* IA = InputConfig->FindNativeInputActionForTag(InputTag))
    {
        BindAction(IA, TriggerEvent, Object, Func);
    }
}

template<class UserClass, typename PressedFuncType, typename ReleasedFuncType>
void UGISInputComponent::BindAbilityActions(const UGISInputConfig* InputConfig, UserClass* Object, PressedFuncType PressedFunc, ReleasedFuncType ReleasedFunc, TArray<uint32>& OutBindHandles)
{
    check(InputConfig);
    for (const FGISInputAction& Action : InputConfig->AbilityInputActions)
    {
        if (Action.InputAction && Action.InputTag.IsValid())
        {
            if (PressedFunc)
                OutBindHandles.Add(BindAction(Action.InputAction, ETriggerEvent::Started, Object, PressedFunc, Action.InputTag).GetHandle());
            if (ReleasedFunc)
                OutBindHandles.Add(BindAction(Action.InputAction, ETriggerEvent::Completed, Object, ReleasedFunc, Action.InputTag).GetHandle());
        }
    }
}
