// GISAssetManager.h

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "GISAssetManager.generated.h"

UCLASS()
class GASINPUTSYSTEM_API UGISAssetManager : public UAssetManager
{
    GENERATED_BODY()

public:
    virtual void StartInitialLoading() override;
};
