#include "CatMenuPlayerController.h"
#include "CatMenuSaveGame.h"
#include "CatMenuWidget.h"
#include "MenuCatPreview.h"
#include "Camera/CameraActor.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Materials/MaterialInterface.h"
#include "UObject/UnrealType.h"
#include "EngineUtils.h"

void ACatMenuPlayerController::BeginPlay()
{
    Super::BeginPlay();
    FindMenuActors();
    MenuWidget = CreateWidget<UCatMenuWidget>(this, MenuWidgetClass.Get() ? MenuWidgetClass.Get() : UCatMenuWidget::StaticClass());
    UE_LOG(LogTemp, Display, TEXT("CatMenu: widget=%s mainPreview=%s selectionPreview=%s mainCamera=%s selectionCamera=%s gameInstance=%s"),
        MenuWidget ? TEXT("ready") : TEXT("missing"),
        MainPreview ? TEXT("ready") : TEXT("missing"), SelectionPreview ? TEXT("ready") : TEXT("missing"),
        MainCamera ? TEXT("ready") : TEXT("missing"), SelectionCamera ? TEXT("ready") : TEXT("missing"),
        GetGameInstance() ? *GetGameInstance()->GetClass()->GetName() : TEXT("missing"));
    if (MenuWidget)
    {
        MenuWidget->AddToViewport();
        MenuWidget->InitializeMenu(this);
        FInputModeUIOnly InputMode;
        InputMode.SetWidgetToFocus(MenuWidget->TakeWidget());
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        SetInputMode(InputMode);
        bShowMouseCursor = true;
        ShowScreen(ECatMenuScreen::Main);
    }
}

void ACatMenuPlayerController::FindMenuActors()
{
    for (TActorIterator<AMenuCatPreview> It(GetWorld()); It; ++It)
    {
        if (It->ActorHasTag(TEXT("MainPreview"))) MainPreview = *It;
        if (It->ActorHasTag(TEXT("SelectionPreview"))) SelectionPreview = *It;
    }
    for (TActorIterator<ACameraActor> It(GetWorld()); It; ++It)
    {
        if (It->ActorHasTag(TEXT("MainMenuCamera"))) MainCamera = *It;
        if (It->ActorHasTag(TEXT("CatSelectionCamera"))) SelectionCamera = *It;
    }
}

void ACatMenuPlayerController::ShowScreen(ECatMenuScreen Screen)
{
    if (MainPreview) MainPreview->SetActorHiddenInGame(Screen != ECatMenuScreen::Main);
    if (SelectionPreview) SelectionPreview->SetActorHiddenInGame(Screen != ECatMenuScreen::Selection);
    ACameraActor* Target = Screen == ECatMenuScreen::Selection ? SelectionCamera.Get() : MainCamera.Get();
    if (Target) SetViewTargetWithBlend(Target, CameraBlendSeconds);
    if (MenuWidget)
    {
        MenuWidget->TransitionTo(Screen);
        if (Screen == ECatMenuScreen::Selection && SelectionPreview)
            MenuWidget->UpdateCounter(SelectionPreview->GetAppearanceIndex(), SelectionPreview->GetAppearanceCount());
    }
}

void ACatMenuPlayerController::ChangeAppearance(int32 Direction)
{
    if (!SelectionPreview) return;
    SelectionPreview->SetAppearanceIndex(SelectionPreview->GetAppearanceIndex() + Direction);
    if (MenuWidget) MenuWidget->UpdateCounter(SelectionPreview->GetAppearanceIndex(), SelectionPreview->GetAppearanceCount());
}

void ACatMenuPlayerController::StoreSelection(UMaterialInterface* Material, int32 Index)
{
    UGameInstance* GI = GetGameInstance();
    if (!GI || !Material) return;
    if (FObjectProperty* Prop = FindFProperty<FObjectProperty>(GI->GetClass(), TEXT("SelectedCatMaterial")))
        Prop->SetObjectPropertyValue_InContainer(GI, Material);
    if (FIntProperty* Prop = FindFProperty<FIntProperty>(GI->GetClass(), TEXT("SelectedCatMaterialIndex")))
        Prop->SetPropertyValue_InContainer(GI, Index);
    if (FBoolProperty* Prop = FindFProperty<FBoolProperty>(GI->GetClass(), TEXT("bHasSelectedCatMaterial")))
        Prop->SetPropertyValue_InContainer(GI, true);
}

void ACatMenuPlayerController::StartGame()
{
    if (!SelectionPreview || !SelectionPreview->GetSelectedMaterial()) return;
    StoreSelection(SelectionPreview->GetSelectedMaterial(), SelectionPreview->GetAppearanceIndex());
    UGameplayStatics::OpenLevel(this, GameplayDestination);
}

bool ACatMenuPlayerController::HasCompatibleSave() const
{
    if (!UGameplayStatics::DoesSaveGameExist(CompatibleSaveSlot.ToString(), 0)) return false;
    const UCatMenuSaveGame* Save = Cast<UCatMenuSaveGame>(UGameplayStatics::LoadGameFromSlot(CompatibleSaveSlot.ToString(), 0));
    return Save && Save->FormatVersion == 1 && !Save->GameplayMap.IsNone() && !Save->SelectedMaterial.IsNull();
}

void ACatMenuPlayerController::ContinueGame()
{
    if (!HasCompatibleSave()) return;
    const UCatMenuSaveGame* Save = Cast<UCatMenuSaveGame>(UGameplayStatics::LoadGameFromSlot(CompatibleSaveSlot.ToString(), 0));
    if (!Save) return;
    UMaterialInterface* Material = Save->SelectedMaterial.LoadSynchronous();
    if (!Material) return;
    StoreSelection(Material, 0);
    UGameplayStatics::OpenLevel(this, Save->GameplayMap);
}

void ACatMenuPlayerController::QuitGame()
{
    UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
}
