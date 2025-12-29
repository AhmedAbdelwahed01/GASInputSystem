// GISInputComponent.cpp

#include "GISInputComponent.h"

void UGISInputComponent::RemoveBinds(TArray<uint32>& BindHandles)
{
    for (const uint32 Handle : BindHandles)
        RemoveBindingByHandle(Handle);
    BindHandles.Reset();
}
