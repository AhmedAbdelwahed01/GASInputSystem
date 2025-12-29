// GISGameplayTags.h
// EXAMPLE TAGS - Copy and customize for your project

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

class UGameplayTagsManager;

struct GASINPUTSYSTEM_API FGISGameplayTags
{
public:
    static const FGISGameplayTags& Get() { return GameplayTags; }
    static void InitializeNativeTags();

    // Example Input Tags - customize for your game
    FGameplayTag InputTag_Move;
    FGameplayTag InputTag_Look;
    FGameplayTag InputTag_Jump;
    FGameplayTag InputTag_PrimaryAction;
    FGameplayTag InputTag_SecondaryAction;
    FGameplayTag InputTag_Ability1;
    FGameplayTag InputTag_Ability2;
    FGameplayTag InputTag_Ability3;
    FGameplayTag InputTag_Interact;
    FGameplayTag InputTag_Dash;

protected:
    void AddAllTags(UGameplayTagsManager& Manager);
    void AddTag(FGameplayTag& OutTag, const ANSICHAR* TagName, const ANSICHAR* TagComment);

private:
    static FGISGameplayTags GameplayTags;
};
