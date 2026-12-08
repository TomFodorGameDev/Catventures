#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "CatMenuSaveGame.generated.h"

// Compatibility marker for a future save system. This task does not write saves.
UCLASS()
class CATVENTURES_API UCatMenuSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY()
    int32 FormatVersion = 1;

    UPROPERTY()
    FName GameplayMap = TEXT("/Game/ThirdPerson/Maps/ThirdPersonMap");

    UPROPERTY()
    TSoftObjectPtr<UMaterialInterface> SelectedMaterial;
};
