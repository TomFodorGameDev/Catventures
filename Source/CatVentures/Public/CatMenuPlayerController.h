#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CatMenuPlayerController.generated.h"

class ACameraActor;
class AMenuCatPreview;
class UCatMenuWidget;
class UMaterialInterface;

UENUM(BlueprintType)
enum class ECatMenuScreen : uint8
{
    Main,
    Selection,
    Options
};

UCLASS(Blueprintable)
class CATVENTURES_API ACatMenuPlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|UI")
    TSubclassOf<UCatMenuWidget> MenuWidgetClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Navigation")
    FName GameplayDestination = TEXT("/Game/ThirdPerson/Maps/ThirdPersonMap");

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Navigation", meta=(ClampMin="0.0"))
    float CameraBlendSeconds = 0.4f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Navigation")
    FName CompatibleSaveSlot = TEXT("CatVentures_v1");

    UFUNCTION(BlueprintCallable, Category="Menu")
    void ShowScreen(ECatMenuScreen Screen);

    UFUNCTION(BlueprintCallable, Category="Menu")
    void ChangeAppearance(int32 Direction);

    UFUNCTION(BlueprintCallable, Category="Menu")
    void StartGame();

    UFUNCTION(BlueprintPure, Category="Menu")
    bool HasCompatibleSave() const;

    UFUNCTION(BlueprintCallable, Category="Menu")
    void ContinueGame();

    UFUNCTION(BlueprintCallable, Category="Menu")
    void QuitGame();

    UFUNCTION(BlueprintPure, Category="Menu")
    AMenuCatPreview* GetSelectionPreview() const { return SelectionPreview; }

private:
    UPROPERTY()
    TObjectPtr<UCatMenuWidget> MenuWidget;
    UPROPERTY()
    TObjectPtr<AMenuCatPreview> MainPreview;
    UPROPERTY()
    TObjectPtr<AMenuCatPreview> SelectionPreview;
    UPROPERTY()
    TObjectPtr<ACameraActor> MainCamera;
    UPROPERTY()
    TObjectPtr<ACameraActor> SelectionCamera;

    void FindMenuActors();
    void StoreSelection(UMaterialInterface* Material, int32 Index);
};
