#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MenuCatPreview.generated.h"

class UAnimMontage;
class UAnimSequence;
class UMaterialInterface;
class USkeletalMeshComponent;

UCLASS(Blueprintable)
class CATVENTURES_API AMenuCatPreview : public AActor
{
    GENERATED_BODY()
public:
    AMenuCatPreview();
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Preview")
    TObjectPtr<USkeletalMeshComponent> CatMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Appearance")
    TObjectPtr<UMaterialInterface> DefaultCatMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Appearance")
    TArray<TObjectPtr<UMaterialInterface>> CatMaterials;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Animation")
    TObjectPtr<UAnimSequence> DefaultIdleAnimation;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Animation")
    TArray<TObjectPtr<UAnimMontage>> AnimationMontages;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Animation")
    bool bRandomPlayback = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Animation", meta=(ClampMin="0.0"))
    float MinimumDelayBetweenMontages = 3.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Animation", meta=(ClampMin="0.0"))
    float MaximumDelayBetweenMontages = 7.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Animation", meta=(ClampMin="0.1"))
    float MontagePlaybackSpeed = 1.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Animation")
    bool bAutomaticAnimationPlayback = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Animation")
    bool bRepeatAnimationSequence = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Transform", meta=(ClampMin="0.01"))
    float PreviewScale = 1.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Preview|Transform")
    FRotator PreviewRotation = FRotator::ZeroRotator;

    UFUNCTION(BlueprintCallable, Category="Preview|Appearance")
    void SetAppearanceIndex(int32 Index);

    UFUNCTION(BlueprintPure, Category="Preview|Appearance")
    int32 GetAppearanceCount() const { return CatMaterials.Num(); }

    UFUNCTION(BlueprintPure, Category="Preview|Appearance")
    int32 GetAppearanceIndex() const { return CurrentAppearanceIndex; }

    UFUNCTION(BlueprintPure, Category="Preview|Appearance")
    UMaterialInterface* GetSelectedMaterial() const;

    UFUNCTION(BlueprintCallable, Category="Preview|Animation")
    void RestartAnimationCycle();

private:
    int32 CurrentAppearanceIndex = 0;
    int32 NextMontageIndex = 0;
    int32 PlayedMontages = 0;
    FTimerHandle NextMontageTimer;
    FTimerHandle MontageFinishedTimer;

    void PlayIdle();
    void PlayNextMontage();
    void MontageFinished();
    void ScheduleNextMontage();
};
