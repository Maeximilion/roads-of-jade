#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArenaPortrait.generated.h"

class UMeshComponent;
class UPointLightComponent;
class USceneCaptureComponent2D;
class USkeletalMeshComponent;
class UStaticMeshComponent;
class UTextureRenderTarget2D;

// The face of the own figure for the HUD, with everything it wears: a double of the figure stands far above the arena,
// seen by nobody, and has its picture taken only when something about the figure has changed. Client only.
UCLASS(NotPlaceable)
class AArenaPortrait : public AActor
{
    GENERATED_BODY()

public:
    AArenaPortrait();
    virtual void Tick(float DeltaSeconds) override;

    // Compares the figure with the double; another mesh, material or attached part dresses the double anew.
    void Follow(const USkeletalMeshComponent& Figure);

    // Null until the first picture is taken.
    UTextureRenderTarget2D* GetPicture() const { return Taken > 0 ? Picture.Get() : nullptr; }
    int32 GetTaken() const { return Taken; }

private:
    void Dress(const USkeletalMeshComponent& Figure);
    void Take();

    UPROPERTY()
    TObjectPtr<USkeletalMeshComponent> Body;

    // What hangs on the figure: a weapon, a helmet, a mask.
    UPROPERTY()
    TArray<TObjectPtr<UMeshComponent>> Parts;

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Backdrop;

    UPROPERTY()
    TObjectPtr<UPointLightComponent> Key;

    UPROPERTY()
    TObjectPtr<USceneCaptureComponent2D> Camera;

    UPROPERTY()
    TObjectPtr<UTextureRenderTarget2D> Picture;

    // Everything visible about the figure when the double was dressed.
    TArray<TWeakObjectPtr<const UObject>> Worn;
    int32 Taken = 0;
    // Pictures still to take for the present dress, and the time since then.
    int32 Retakes = 0;
    float Seconds = 0.0f;
};
