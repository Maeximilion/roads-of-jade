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

    // Compares the figure with the double; another mesh, material or attached part dresses the double anew. FigureOutfit is the
    // actor that dresses the figure (UArenaStandIns::PlayerOutfit); the double wears a new one of the same class.
    void Follow(const USkeletalMeshComponent& Figure, const AActor* FigureOutfit = nullptr);

    // Null without a figure and until its first picture is taken; after a change the old one stays until the new one.
    // Of every dress there are two, at rest and in the light of the unleashing, so the HUD can blend them.
    UTextureRenderTarget2D* GetPicture(bool bUnleashed = false) const { return bHasPicture ? Pictures[bUnleashed].Get() : nullptr; }
    // Pictures of the present dress.
    int32 GetTaken() const { return Taken; }

private:
    void Dress(const USkeletalMeshComponent& Figure, const AActor* FigureOutfit);
    void Take();

    UPROPERTY()
    TObjectPtr<USkeletalMeshComponent> Body;

    // What hangs on the figure: a weapon, a helmet, a mask.
    UPROPERTY()
    TArray<TObjectPtr<UMeshComponent>> Parts;

    UPROPERTY()
    TObjectPtr<AActor> Outfit;

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Backdrop;

    UPROPERTY()
    TObjectPtr<UPointLightComponent> Key;

    UPROPERTY()
    TObjectPtr<USceneCaptureComponent2D> Camera;

    // Behind the figure while unleashed: a light on each shoulder and hair, and one on the wall that makes the aura.
    UPROPERTY()
    TArray<TObjectPtr<UPointLightComponent>> Aura;

    UPROPERTY()
    TObjectPtr<UTextureRenderTarget2D> Pictures[2];

    // The meshes and materials of the figure when the double was dressed.
    // shortcut: a morph, a new value in the same material or a part moved elsewhere goes unseen, until characters can be
    // customised.
    TArray<TWeakObjectPtr<const UObject>> Worn;
    bool bHasPicture = false;
    int32 Taken = 0;
    // Pictures still to take for the present dress, and the time since then.
    int32 Retakes = 0;
    float Seconds = 0.0f;
};
