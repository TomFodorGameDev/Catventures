#include "MenuCatPreview.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Materials/MaterialInterface.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AMenuCatPreview::AMenuCatPreview()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("PreviewRoot"));
    CatMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CatMesh"));
    CatMesh->SetupAttachment(RootComponent);
    CatMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    CatMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    CatMesh->SetCanEverAffectNavigation(false);
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("/Game/Assets/CartoonCats/Cat/Meshes/Mesh_CartoonCat.Mesh_CartoonCat"));
    if (MeshAsset.Succeeded()) CatMesh->SetSkeletalMesh(MeshAsset.Object);
}

void AMenuCatPreview::BeginPlay()
{
    Super::BeginPlay();
    CatMesh->SetRelativeScale3D(FVector(PreviewScale));
    CatMesh->SetRelativeRotation(PreviewRotation);
    if (DefaultCatMaterial) CatMesh->SetMaterial(0, DefaultCatMaterial);
    if (!CatMaterials.IsEmpty()) SetAppearanceIndex(CurrentAppearanceIndex);
    RestartAnimationCycle();
}

void AMenuCatPreview::SetAppearanceIndex(int32 Index)
{
    if (CatMaterials.IsEmpty()) return;
    const int32 Count = CatMaterials.Num();
    const int32 Wrapped = ((Index % Count) + Count) % Count;
    if (UMaterialInterface* Material = CatMaterials[Wrapped])
    {
        CurrentAppearanceIndex = Wrapped;
        const int32 Slot = CatMesh->GetMaterialIndex(TEXT("CartoonCat"));
        CatMesh->SetMaterial(Slot == INDEX_NONE ? 0 : Slot, Material);
    }
}

UMaterialInterface* AMenuCatPreview::GetSelectedMaterial() const
{
    return CatMaterials.IsValidIndex(CurrentAppearanceIndex) ? CatMaterials[CurrentAppearanceIndex] : DefaultCatMaterial;
}

void AMenuCatPreview::RestartAnimationCycle()
{
    GetWorldTimerManager().ClearTimer(NextMontageTimer);
    GetWorldTimerManager().ClearTimer(MontageFinishedTimer);
    NextMontageIndex = 0;
    PlayedMontages = 0;
    PlayIdle();
    ScheduleNextMontage();
}

void AMenuCatPreview::PlayIdle()
{
    CatMesh->SetRelativeLocation(FVector::ZeroVector);
    if (DefaultIdleAnimation)
    {
        CatMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
        CatMesh->PlayAnimation(DefaultIdleAnimation, true);
    }
}

void AMenuCatPreview::ScheduleNextMontage()
{
    if (!bAutomaticAnimationPlayback || AnimationMontages.IsEmpty()) return;
    if (!bRepeatAnimationSequence && PlayedMontages >= AnimationMontages.Num()) return;
    const float MinDelay = FMath::Max(0.f, MinimumDelayBetweenMontages);
    const float MaxDelay = FMath::Max(MinDelay, MaximumDelayBetweenMontages);
    GetWorldTimerManager().SetTimer(NextMontageTimer, this, &AMenuCatPreview::PlayNextMontage,
        FMath::FRandRange(MinDelay, MaxDelay), false);
}

void AMenuCatPreview::PlayNextMontage()
{
    if (AnimationMontages.IsEmpty()) return;
    const int32 Index = bRandomPlayback ? FMath::RandRange(0, AnimationMontages.Num() - 1)
                                         : NextMontageIndex++ % AnimationMontages.Num();
    ++PlayedMontages;
    UAnimMontage* Montage = AnimationMontages[Index];
    if (!Montage)
    {
        ScheduleNextMontage();
        return;
    }
    CatMesh->SetRelativeLocation(FVector::ZeroVector);
    CatMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    CatMesh->PlayAnimation(Montage, false);
    if (UAnimSingleNodeInstance* Anim = CatMesh->GetSingleNodeInstance())
    {
        Anim->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
        Anim->SetPlayRate(FMath::Max(0.1f, MontagePlaybackSpeed));
    }
    const float Duration = FMath::Max(0.05f, Montage->GetPlayLength() / FMath::Max(0.1f, MontagePlaybackSpeed));
    GetWorldTimerManager().SetTimer(MontageFinishedTimer, this, &AMenuCatPreview::MontageFinished, Duration, false);
}

void AMenuCatPreview::MontageFinished()
{
    PlayIdle();
    ScheduleNextMontage();
}
