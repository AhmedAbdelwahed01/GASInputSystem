// GISInputConfig.cpp

#include "GISInputConfig.h"

const UInputAction* UGISInputConfig::FindNativeInputActionForTag(const FGameplayTag& InputTag) const
{
    for (const FGISInputAction& Action : NativeInputActions)
    {
        if (Action.InputAction && Action.InputTag == InputTag)
            return Action.InputAction;
    }
    return nullptr;
}

const UInputAction* UGISInputConfig::FindAbilityInputActionForTag(const FGameplayTag& InputTag) const
{
    for (const FGISInputAction& Action : AbilityInputActions)
    {
        if (Action.InputAction && Action.InputTag == InputTag)
            return Action.InputAction;
    }
    return nullptr;
}
