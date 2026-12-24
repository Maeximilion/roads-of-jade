#pragma once

#include "ArenaStrike.h"
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameFramework/Actor.h"
#include "ArenaStandIns.generated.h"

class USkeletalMeshComponent;

namespace RoadsOfJade
{
struct FCombatCue;

// Hangs a new actor of this class on the figure's model, before it begins play.
AActor* PutOn(UClass* Outfit, USkeletalMeshComponent& Figure);
}

class UAnimSequence;
class UBlendSpace;
class UPoseableMeshComponent;
class UPostProcessComponent;
class USkyLightComponent;
class USkeletalMesh;
class UStaticMesh;
class UStaticMeshComponent;

// Models on one computer that stand in for the cylinder and the box of the combat arena (docs/combat-arena.md). The
// asset and everything it names live outside the repository; without it the arena keeps its engine primitives.
UCLASS()
class UArenaStandIns : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, Category = "Player")
    TObjectPtr<USkeletalMesh> PlayerMesh;

    // Standing, walking and running over the ground speed in cm/s.
    UPROPERTY(EditAnywhere, Category = "Player")
    TObjectPtr<UBlendSpace> PlayerMoves;

    // A clip of strikes without root motion, optional; it needs PlayerMoves. Each strike starts and ends at the times below.
    UPROPERTY(EditAnywhere, Category = "Player")
    TObjectPtr<UAnimSequence> PlayerStrikes;

    // The attack takes them in random order, an ability with the weapon the last one: the big strike.
    UPROPERTY(EditAnywhere, Category = "Player")
    TArray<FArenaStrike> Strikes;

    // A loop for the time between the strikes of a fight, without root motion, optional; it needs PlayerMoves. Without
    // it the figure holds the first moment of PlayerStrikes.
    UPROPERTY(EditAnywhere, Category = "Player")
    TObjectPtr<UAnimSequence> PlayerStance;

    // An actor that dresses the player, optional: clothes, head or hair of its own. It is attached to the component that
    // shows PlayerMesh, takes the pose from there and may hide that model. The portrait gets one of its own.
    UPROPERTY(EditAnywhere, Category = "Player")
    TSubclassOf<AActor> PlayerOutfit;

    // Puts the model on the ground at the origin, facing +X.
    UPROPERTY(EditAnywhere, Category = "Player")
    FTransform PlayerPlacement;

    // Its origin is the middle of the grip, the blade runs along +Z and the edge looks to +X. The sockets BladeBase and
    // BladeTip name the blade's ends; without them it runs from the origin to the top of the mesh.
    UPROPERTY(EditAnywhere, Category = "Player")
    TObjectPtr<UStaticMesh> WeaponMesh;

    // A bone or socket of PlayerMesh.
    UPROPERTY(EditAnywhere, Category = "Player")
    FName WeaponBone = TEXT("hand_r");

    UPROPERTY(EditAnywhere, Category = "Player")
    FTransform WeaponPlacement;

    UPROPERTY(EditAnywhere, Category = "Opponent")
    TObjectPtr<UStaticMesh> OpponentMesh;

    // The same with bones, instead of OpponentMesh: a hit bends it (GetFlinchPose), while the mesh without bones only jerks.
    UPROPERTY(EditAnywhere, Category = "Opponent")
    TObjectPtr<USkeletalMesh> OpponentFigure;

    UPROPERTY(EditAnywhere, Category = "Opponent")
    FTransform OpponentPlacement;
};

// Shows the stand-ins where the fight is. Show only: no collision, and no rule reads them.
UCLASS(NotPlaceable)
class AArenaFigures : public AActor
{
    GENERATED_BODY()

public:
    AArenaFigures();
    // Only the first figures bring the light; more of it would add up.
    void Show(const UArenaStandIns& StandIns, bool bLight = true);

    bool HasPlayer() const;
    bool HasOpponent() const;

    // Follows the player's point on the ground and turns to where the player runs, at rest towards LookAt.
    void FollowPlayer(FVector Ground, const TOptional<FVector>& LookAt, float Scale, float DeltaSeconds);
    // The blows of the player and the hits on the opponent among the cues of one frame.
    void React(const TArray<RoadsOfJade::FCombatCue>& Cues, int32 PlayerId, int32 OpponentId);
    // Both before FollowPlayer.
    void Take(RoadsOfJade::EStance InStance) { WantedStance = InStance; }
    void ExpectBlow(const TOptional<RoadsOfJade::FComingBlow>& Blow) { ComingBlow = Blow; }

    // An unset Ground hides the opponent; it always faces LookAt.
    void FollowOpponent(const TOptional<FVector>& Ground, FVector LookAt, float DeltaSeconds);

    const USceneComponent* GetPlayer() const { return PlayerRoot; }
    const USkeletalMeshComponent* GetPlayerMesh() const { return Player; }
    // Null when the model wears nothing of its own.
    const AActor* GetOutfit() const { return Outfit; }
    const USceneComponent* GetOpponent() const { return OpponentRoot; }
    // Rides on the blade: at its base, +X to the tip, +Z to the edge, in the size of the figure. Null without a weapon.
    USceneComponent* GetBlade() const { return BladeCm > 0.0f ? Blade.Get() : nullptr; }
    // At the normal size of the figure.
    float GetBladeCm() const { return BladeCm; }
    RoadsOfJade::FBladeStrike GetBladeStrike() const { return Strikes.GetBlade(StrikeTimes); }
    // Until the blade lands a reported blow; without a blade in the hand nothing waits.
    float GetToHit() const { return GetBlade() ? Strikes.GetToHit(StrikeTimes) : 0.0f; }

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> PlayerRoot;

    UPROPERTY()
    TObjectPtr<USkeletalMeshComponent> Player;

    UPROPERTY()
    TObjectPtr<AActor> Outfit;

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Weapon;

    UPROPERTY()
    TObjectPtr<USceneComponent> Blade;

    float BladeCm = 0.0f;

    UPROPERTY()
    TObjectPtr<USceneComponent> OpponentRoot;

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Opponent;

    UPROPERTY()
    TObjectPtr<UPoseableMeshComponent> OpponentBones;

    FTransform OpponentPlacement;
    RoadsOfJade::FArenaFlinch Flinches;
    double OpponentSeconds = 0.0;

    RoadsOfJade::FArenaStrikes Strikes;
    TArray<FArenaStrike> StrikeTimes;
    TOptional<RoadsOfJade::FComingBlow> ComingBlow;
    float LegWeight = 1.0f;
    RoadsOfJade::FArenaStance Stance;
    float StanceLoopSeconds = 0.0f;
    RoadsOfJade::EStance WantedStance = RoadsOfJade::EStance::AtEase;

    // Soft light from all sides; the arena's single lamp leaves a model's shaded side black.
    UPROPERTY()
    TObjectPtr<USkyLightComponent> Fill;

    // The arena exposes for its dark ground, which washes out the colours of a model.
    UPROPERTY()
    TObjectPtr<UPostProcessComponent> Exposure;
};
