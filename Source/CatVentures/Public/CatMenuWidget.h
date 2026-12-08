#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CatMenuPlayerController.h"
#include "CatMenuWidget.generated.h"

class UButton;
class UCanvasPanel;
class UFont;
class UTextBlock;
class UVerticalBox;

UCLASS(Blueprintable)
class CATVENTURES_API UCatMenuWidget : public UUserWidget
{
    GENERATED_BODY()
public:
    UCatMenuWidget(const FObjectInitializer& ObjectInitializer);
    virtual TSharedRef<SWidget> RebuildWidget() override;
    virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    void InitializeMenu(ACatMenuPlayerController* InController);
    void TransitionTo(ECatMenuScreen NewScreen);
    void UpdateCounter(int32 ZeroBasedIndex, int32 Count);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Text")
    FText GameTitle = FText::FromString(TEXT("CAT VENTURES"));

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Text")
    FText SelectionTitle = FText::FromString(TEXT("SELECT YOUR CAT"));

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Style")
    FLinearColor TextColor = FLinearColor::White;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Style")
    FLinearColor HoverColor = FLinearColor(1.f, 1.f, 1.f, 0.18f);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Style")
    FLinearColor PressedColor = FLinearColor(1.f, 1.f, 1.f, 0.34f);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Style")
    TObjectPtr<UFont> FontAsset;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Style", meta=(ClampMin="8"))
    int32 TitleFontSize = 42;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Style", meta=(ClampMin="8"))
    int32 ButtonFontSize = 26;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Style", meta=(ClampMin="0.0"))
    float ScreenTransitionSeconds = 0.28f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D MainTitleAnchor = FVector2D(0.055, 0.075);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D MainButtonAnchor = FVector2D(0.055, 0.49);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D MainButtonListSize = FVector2D(310, 330);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    float MainButtonSpacing = 10.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D SelectionHeadingAnchor = FVector2D(0.5, 0.07);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D SelectionControlsAnchor = FVector2D(0.5, 0.78);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    float SelectionArrowOffset = 140.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D SelectionArrowSize = FVector2D(70, 60);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D SelectionCounterSize = FVector2D(100, 50);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D SelectionBackAnchor = FVector2D(0.04, 0.93);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D SelectionStartAnchor = FVector2D(0.96, 0.93);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D SelectionBackSize = FVector2D(180, 60);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D SelectionStartSize = FVector2D(210, 60);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D OptionsButtonAnchor = FVector2D(0.055, 0.35);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    float OptionsRowGap = 0.11f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D OptionsButtonSize = FVector2D(250, 60);

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Menu|Layout")
    FVector2D OptionsBackAnchor = FVector2D(0.055, 0.87);

private:
    UPROPERTY()
    TObjectPtr<ACatMenuPlayerController> MenuController;
    UPROPERTY()
    TObjectPtr<UCanvasPanel> RootPanel;
    UPROPERTY()
    TObjectPtr<UCanvasPanel> MainPanel;
    UPROPERTY()
    TObjectPtr<UCanvasPanel> SelectionPanel;
    UPROPERTY()
    TObjectPtr<UCanvasPanel> OptionsPanel;
    UPROPERTY()
    TObjectPtr<UTextBlock> CounterText;
    UPROPERTY()
    TObjectPtr<UTextBlock> FullscreenValue;
    UPROPERTY()
    TObjectPtr<UTextBlock> VSyncValue;
    UPROPERTY()
    TObjectPtr<UButton> ContinueButton;

    TArray<UButton*> FocusedButtons;
    int32 FocusIndex = 0;
    ECatMenuScreen CurrentScreen = ECatMenuScreen::Main;
    ECatMenuScreen PendingScreen = ECatMenuScreen::Main;
    float TransitionElapsed = 0.f;
    bool bTransitioning = false;
    bool bSwitchedHalfway = false;

    UCanvasPanel* MakePanel(FName Name);
    UTextBlock* MakeText(const FText& Label, int32 Size);
    UButton* MakeButton(const FText& Label, FName Name);
    void Place(UCanvasPanel* Parent, UWidget* Child, FVector2D Anchor, FVector2D Offset,
               FVector2D Size, FVector2D Alignment = FVector2D::ZeroVector);
    void BuildMain();
    void BuildSelection();
    void BuildOptions();
    void SetActivePanel(ECatMenuScreen Screen);
    void FocusButton(int32 Index);
    void RefreshOptions();

    UFUNCTION() void NewGameClicked();
    UFUNCTION() void ContinueClicked();
    UFUNCTION() void OptionsClicked();
    UFUNCTION() void QuitClicked();
    UFUNCTION() void PreviousClicked();
    UFUNCTION() void NextClicked();
    UFUNCTION() void BackClicked();
    UFUNCTION() void StartClicked();
    UFUNCTION() void FullscreenClicked();
    UFUNCTION() void VSyncClicked();
};
