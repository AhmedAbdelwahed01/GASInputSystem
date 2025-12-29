// GISAssetManager.cpp

#include "GISAssetManager.h"
#include "GISGameplayTags.h"

void UGISAssetManager::StartInitialLoading()
{
    Super::StartInitialLoading();
    FGISGameplayTags::InitializeNativeTags();
}
