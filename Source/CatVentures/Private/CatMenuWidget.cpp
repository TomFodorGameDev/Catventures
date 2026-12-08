#include "CatMenuWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "GameFramework/GameUserSettings.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Input/Reply.h"
#include "InputCoreTypes.h"

UCatMenuWidget::UCatMenuWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
    SetIsFocusable(true);
}

TSharedRef<SWidget> UCatMenuWidget::RebuildWidget()
{
    if (!WidgetTree) WidgetTree = NewObject<UWidgetTree>(this, TEXT("MenuWidgetTree"));
    RootPanel = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootPanel"));
    WidgetTree->RootWidget = RootPanel;
    MainPanel = MakePanel(TEXT("MainPanel"));
    SelectionPanel = MakePanel(TEXT("SelectionPanel"));
    OptionsPanel = MakePanel(TEXT("OptionsPanel"));
    Place(RootPanel, MainPanel, FVector2D(0,0), FVector2D::ZeroVector, FVector2D::ZeroVector);
    Place(RootPanel, SelectionPanel, FVector2D(0,0), FVector2D::ZeroVector, FVector2D::ZeroVector);
    Place(RootPanel, OptionsPanel, FVector2D(0,0), FVector2D::ZeroVector, FVector2D::ZeroVector);
    for (UCanvasPanel* Panel : {MainPanel.Get(), SelectionPanel.Get(), OptionsPanel.Get()})
    {
        if (UCanvasPanelSlot* PanelSlot = Cast<UCanvasPanelSlot>(Panel->Slot))
        {
            PanelSlot->SetAnchors(FAnchors(0,0,1,1));
            PanelSlot->SetOffsets(FMargin(0));
        }
    }
    BuildMain();
    BuildSelection();
    BuildOptions();
    SetActivePanel(ECatMenuScreen::Main);
    return Super::RebuildWidget();
}

UCanvasPanel* UCatMenuWidget::MakePanel(FName Name)
{
    return WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), Name);
}

UTextBlock* UCatMenuWidget::MakeText(const FText& Label, int32 Size)
{
    UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>();
    Text->SetText(Label);
    Text->SetColorAndOpacity(FSlateColor(TextColor));
    FSlateFontInfo Font = Text->GetFont();
    if (FontAsset) Font.FontObject = FontAsset.Get();
    Font.Size = Size;
    Text->SetFont(Font);
    Text->SetShadowOffset(FVector2D(1.5, 1.5));
    Text->SetShadowColorAndOpacity(FLinearColor(0,0,0,0.65f));
    return Text;
}

UButton* UCatMenuWidget::MakeButton(const FText& Label, FName Name)
{
    UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
    FButtonStyle Style = Button->GetStyle();
    Style.Normal.DrawAs = ESlateBrushDrawType::NoDrawType;
    Style.Hovered.DrawAs = ESlateBrushDrawType::RoundedBox;
    Style.Pressed.DrawAs = ESlateBrushDrawType::RoundedBox;
    Style.Hovered.TintColor = FSlateColor(HoverColor);
    Style.Pressed.TintColor = FSlateColor(PressedColor);
    Style.NormalPadding = FMargin(12, 8);
    Style.PressedPadding = FMargin(12, 8);
    Button->SetStyle(Style);
    Button->AddChild(MakeText(Label, ButtonFontSize));
    return Button;
}

void UCatMenuWidget::Place(UCanvasPanel* Parent, UWidget* Child, FVector2D Anchor,
                           FVector2D Offset, FVector2D Size, FVector2D Alignment)
{
    UCanvasPanelSlot* ChildSlot = Parent->AddChildToCanvas(Child);
    ChildSlot->SetAnchors(FAnchors(Anchor.X, Anchor.Y));
    ChildSlot->SetPosition(Offset);
    ChildSlot->SetSize(Size);
    ChildSlot->SetAlignment(Alignment);
}

void UCatMenuWidget::BuildMain()
{
    Place(MainPanel, MakeText(GameTitle, TitleFontSize), MainTitleAnchor, FVector2D::ZeroVector, FVector2D(500,65));
    UVerticalBox* List = WidgetTree->ConstructWidget<UVerticalBox>();
    Place(MainPanel, List, MainButtonAnchor, FVector2D::ZeroVector, MainButtonListSize);
    auto Add = [this, List](const FText& Text, FName Name) {
        UButton* Button = MakeButton(Text, Name);
        UVerticalBoxSlot* Slot = List->AddChildToVerticalBox(Button);
        Slot->SetPadding(FMargin(0,0,0,MainButtonSpacing));
        Slot->SetHorizontalAlignment(HAlign_Left);
        return Button;
    };
    Add(FText::FromString(TEXT("New Game")), TEXT("NewGameButton"))->OnClicked.AddDynamic(this, &UCatMenuWidget::NewGameClicked);
    ContinueButton = Add(FText::FromString(TEXT("Continue")), TEXT("ContinueButton"));
    ContinueButton->OnClicked.AddDynamic(this, &UCatMenuWidget::ContinueClicked);
    Add(FText::FromString(TEXT("Options")), TEXT("OptionsButton"))->OnClicked.AddDynamic(this, &UCatMenuWidget::OptionsClicked);
    Add(FText::FromString(TEXT("Quit")), TEXT("QuitButton"))->OnClicked.AddDynamic(this, &UCatMenuWidget::QuitClicked);
}

void UCatMenuWidget::BuildSelection()
{
    Place(SelectionPanel, MakeText(SelectionTitle, TitleFontSize), SelectionHeadingAnchor, FVector2D::ZeroVector, FVector2D(600,65), FVector2D(0.5,0));
    UButton* Previous = MakeButton(FText::FromString(TEXT("<")), TEXT("PreviousButton"));
    UButton* Next = MakeButton(FText::FromString(TEXT(">")), TEXT("NextButton"));
    Previous->OnClicked.AddDynamic(this, &UCatMenuWidget::PreviousClicked);
    Next->OnClicked.AddDynamic(this, &UCatMenuWidget::NextClicked);
    Place(SelectionPanel, Previous, SelectionControlsAnchor, FVector2D(-SelectionArrowOffset,0), SelectionArrowSize, FVector2D(0.5,0));
    CounterText = MakeText(FText::FromString(TEXT("1 / 12")), ButtonFontSize);
    Place(SelectionPanel, CounterText, SelectionControlsAnchor, FVector2D::ZeroVector, SelectionCounterSize, FVector2D(0.5,0));
    Place(SelectionPanel, Next, SelectionControlsAnchor, FVector2D(SelectionArrowOffset,0), SelectionArrowSize, FVector2D(0.5,0));
    UButton* Back = MakeButton(FText::FromString(TEXT("Back")), TEXT("SelectionBackButton"));
    Back->OnClicked.AddDynamic(this, &UCatMenuWidget::BackClicked);
    Place(SelectionPanel, Back, SelectionBackAnchor, FVector2D::ZeroVector, SelectionBackSize, FVector2D(0,1));
    UButton* Start = MakeButton(FText::FromString(TEXT("Start Game")), TEXT("StartGameButton"));
    Start->OnClicked.AddDynamic(this, &UCatMenuWidget::StartClicked);
    Place(SelectionPanel, Start, SelectionStartAnchor, FVector2D::ZeroVector, SelectionStartSize, FVector2D(1,1));
}

void UCatMenuWidget::BuildOptions()
{
    Place(OptionsPanel, MakeText(FText::FromString(TEXT("OPTIONS")), TitleFontSize), FVector2D(0.055,0.075), FVector2D::ZeroVector, FVector2D(500,65));
    UButton* Fullscreen = MakeButton(FText::FromString(TEXT("Display Mode")), TEXT("FullscreenButton"));
    Fullscreen->OnClicked.AddDynamic(this, &UCatMenuWidget::FullscreenClicked);
    Place(OptionsPanel, Fullscreen, OptionsButtonAnchor, FVector2D::ZeroVector, OptionsButtonSize);
    FullscreenValue = MakeText(FText::GetEmpty(), ButtonFontSize);
    Place(OptionsPanel, FullscreenValue, OptionsButtonAnchor + FVector2D(0.225,0), FVector2D::ZeroVector, OptionsButtonSize);
    UButton* VSync = MakeButton(FText::FromString(TEXT("VSync")), TEXT("VSyncButton"));
    VSync->OnClicked.AddDynamic(this, &UCatMenuWidget::VSyncClicked);
    Place(OptionsPanel, VSync, OptionsButtonAnchor + FVector2D(0,OptionsRowGap), FVector2D::ZeroVector, OptionsButtonSize);
    VSyncValue = MakeText(FText::GetEmpty(), ButtonFontSize);
    Place(OptionsPanel, VSyncValue, OptionsButtonAnchor + FVector2D(0.225,OptionsRowGap), FVector2D::ZeroVector, OptionsButtonSize);
    UButton* Back = MakeButton(FText::FromString(TEXT("Back")), TEXT("OptionsBackButton"));
    Back->OnClicked.AddDynamic(this, &UCatMenuWidget::BackClicked);
    Place(OptionsPanel, Back, OptionsBackAnchor, FVector2D::ZeroVector, SelectionBackSize);
    RefreshOptions();
}

void UCatMenuWidget::InitializeMenu(ACatMenuPlayerController* InController)
{
    MenuController = InController;
    if (ContinueButton) ContinueButton->SetIsEnabled(MenuController && MenuController->HasCompatibleSave());
    SetActivePanel(ECatMenuScreen::Main);
}

void UCatMenuWidget::SetActivePanel(ECatMenuScreen Screen)
{
    CurrentScreen = Screen;
    MainPanel->SetVisibility(Screen == ECatMenuScreen::Main ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    SelectionPanel->SetVisibility(Screen == ECatMenuScreen::Selection ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    OptionsPanel->SetVisibility(Screen == ECatMenuScreen::Options ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    FocusedButtons.Reset();
    if (Screen == ECatMenuScreen::Main)
    {
        for (FName Name : {TEXT("NewGameButton"), TEXT("ContinueButton"), TEXT("OptionsButton"), TEXT("QuitButton")})
            FocusedButtons.Add(Cast<UButton>(WidgetTree->FindWidget(Name)));
        if (ContinueButton) ContinueButton->SetIsEnabled(MenuController && MenuController->HasCompatibleSave());
    }
    else if (Screen == ECatMenuScreen::Selection)
    {
        for (FName Name : {TEXT("PreviousButton"), TEXT("NextButton"), TEXT("SelectionBackButton"), TEXT("StartGameButton")})
            FocusedButtons.Add(Cast<UButton>(WidgetTree->FindWidget(Name)));
    }
    else
    {
        for (FName Name : {TEXT("FullscreenButton"), TEXT("VSyncButton"), TEXT("OptionsBackButton")})
            FocusedButtons.Add(Cast<UButton>(WidgetTree->FindWidget(Name)));
        RefreshOptions();
    }
    FocusButton(0);
}

void UCatMenuWidget::TransitionTo(ECatMenuScreen NewScreen)
{
    if (NewScreen == CurrentScreen && !bTransitioning) return;
    PendingScreen = NewScreen;
    TransitionElapsed = 0.f;
    bTransitioning = ScreenTransitionSeconds > 0.f;
    bSwitchedHalfway = false;
    if (!bTransitioning) SetActivePanel(NewScreen);
}

void UCatMenuWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (!bTransitioning) return;
    TransitionElapsed += InDeltaTime;
    const float Half = ScreenTransitionSeconds * 0.5f;
    if (!bSwitchedHalfway && TransitionElapsed >= Half)
    {
        SetActivePanel(PendingScreen);
        bSwitchedHalfway = true;
    }
    const float Alpha = Half > 0.f ? FMath::Clamp(FMath::Abs(TransitionElapsed - Half) / Half, 0.f, 1.f) : 1.f;
    RootPanel->SetRenderOpacity(Alpha);
    if (TransitionElapsed >= ScreenTransitionSeconds)
    {
        RootPanel->SetRenderOpacity(1.f);
        bTransitioning = false;
    }
}

void UCatMenuWidget::FocusButton(int32 Index)
{
    if (FocusedButtons.IsEmpty()) return;
    FocusIndex = ((Index % FocusedButtons.Num()) + FocusedButtons.Num()) % FocusedButtons.Num();
    for (int32 Attempts = 0; Attempts < FocusedButtons.Num(); ++Attempts)
    {
        UButton* Button = FocusedButtons[FocusIndex];
        if (Button && Button->GetIsEnabled()) { Button->SetKeyboardFocus(); return; }
        FocusIndex = (FocusIndex + 1) % FocusedButtons.Num();
    }
}

FReply UCatMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    const FKey Key = InKeyEvent.GetKey();
    if (bTransitioning) return FReply::Handled();
    if (Key == EKeys::Up || Key == EKeys::Gamepad_DPad_Up) { FocusButton(FocusIndex - 1); return FReply::Handled(); }
    if (Key == EKeys::Down || Key == EKeys::Gamepad_DPad_Down) { FocusButton(FocusIndex + 1); return FReply::Handled(); }
    if (Key == EKeys::Escape || Key == EKeys::Gamepad_FaceButton_Right)
    { if (CurrentScreen != ECatMenuScreen::Main) BackClicked(); return FReply::Handled(); }
    if (CurrentScreen == ECatMenuScreen::Selection)
    {
        if (Key == EKeys::Left || Key == EKeys::Gamepad_DPad_Left) { PreviousClicked(); return FReply::Handled(); }
        if (Key == EKeys::Right || Key == EKeys::Gamepad_DPad_Right) { NextClicked(); return FReply::Handled(); }
    }
    if (Key == EKeys::Enter || Key == EKeys::SpaceBar || Key == EKeys::Gamepad_FaceButton_Bottom)
    {
        if (FocusedButtons.IsValidIndex(FocusIndex) && FocusedButtons[FocusIndex] && FocusedButtons[FocusIndex]->GetIsEnabled())
            FocusedButtons[FocusIndex]->OnClicked.Broadcast();
        return FReply::Handled();
    }
    return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UCatMenuWidget::UpdateCounter(int32 ZeroBasedIndex, int32 Count)
{
    if (CounterText) CounterText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), Count > 0 ? ZeroBasedIndex + 1 : 0, Count)));
}

void UCatMenuWidget::RefreshOptions()
{
    UGameUserSettings* Settings = GEngine ? GEngine->GetGameUserSettings() : nullptr;
    if (!Settings) return;
    if (FullscreenValue) FullscreenValue->SetText(FText::FromString(Settings->GetFullscreenMode() == EWindowMode::Fullscreen ? TEXT("Fullscreen") : TEXT("Windowed")));
    if (VSyncValue) VSyncValue->SetText(FText::FromString(Settings->IsVSyncEnabled() ? TEXT("On") : TEXT("Off")));
}

void UCatMenuWidget::NewGameClicked() { if (MenuController) MenuController->ShowScreen(ECatMenuScreen::Selection); }
void UCatMenuWidget::ContinueClicked() { if (MenuController) MenuController->ContinueGame(); }
void UCatMenuWidget::OptionsClicked() { if (MenuController) MenuController->ShowScreen(ECatMenuScreen::Options); }
void UCatMenuWidget::QuitClicked() { if (MenuController) MenuController->QuitGame(); }
void UCatMenuWidget::PreviousClicked() { if (MenuController) MenuController->ChangeAppearance(-1); }
void UCatMenuWidget::NextClicked() { if (MenuController) MenuController->ChangeAppearance(1); }
void UCatMenuWidget::BackClicked() { if (MenuController) MenuController->ShowScreen(ECatMenuScreen::Main); }
void UCatMenuWidget::StartClicked() { if (MenuController) MenuController->StartGame(); }
void UCatMenuWidget::FullscreenClicked()
{
    if (UGameUserSettings* Settings = GEngine ? GEngine->GetGameUserSettings() : nullptr)
    {
        Settings->SetFullscreenMode(Settings->GetFullscreenMode() == EWindowMode::Fullscreen ? EWindowMode::Windowed : EWindowMode::Fullscreen);
        Settings->ApplySettings(false);
        RefreshOptions();
    }
}
void UCatMenuWidget::VSyncClicked()
{
    if (UGameUserSettings* Settings = GEngine ? GEngine->GetGameUserSettings() : nullptr)
    {
        Settings->SetVSyncEnabled(!Settings->IsVSyncEnabled());
        Settings->ApplySettings(false);
        RefreshOptions();
    }
}
