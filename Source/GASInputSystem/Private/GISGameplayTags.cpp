// GISGameplayTags.cpp

#include "GISGameplayTags.h"
#include "GameplayTagsManager.h"

FGISGameplayTags FGISGameplayTags::GameplayTags;

void FGISGameplayTags::InitializeNativeTags()
{
    UGameplayTagsManager& Manager = UGameplayTagsManager::Get();
    GameplayTags.AddAllTags(Manager);
    Manager.DoneAddingNativeTags();
}

void FGISGameplayTags::AddAllTags(UGameplayTagsManager& Manager)
{
    // Example tags - customize for your game
    AddTag(InputTag_Move, "InputTag.Move", "Move input");
    AddTag(InputTag_Look, "InputTag.Look", "Look input");
    AddTag(InputTag_Jump, "InputTag.Jump", "Jump");
    AddTag(InputTag_PrimaryAction, "InputTag.PrimaryAction", "Primary action");
    AddTag(InputTag_SecondaryAction, "InputTag.SecondaryAction", "Secondary action");
    AddTag(InputTag_Ability1, "InputTag.Ability1", "Ability 1");
    AddTag(InputTag_Ability2, "InputTag.Ability2", "Ability 2");
    AddTag(InputTag_Ability3, "InputTag.Ability3", "Ability 3");
    AddTag(InputTag_Interact, "InputTag.Interact", "Interact");
    AddTag(InputTag_Dash, "InputTag.Dash", "Dash");
}

void FGISGameplayTags::AddTag(FGameplayTag& OutTag, const ANSICHAR* TagName, const ANSICHAR* TagComment)
{
    OutTag = UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TagName), FString(TEXT("(Native) ")) + FString(TagComment));
}
