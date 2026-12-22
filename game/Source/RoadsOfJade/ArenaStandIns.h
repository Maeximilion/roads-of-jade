#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameFramework/Actor.h"
#include "ArenaStandIns.generated.h"

class UBlendSpace;
class UPostProcessComponent;
class USkyLightComponent;
class USkeletalMesh;
class USkeletalMeshComponent;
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

    // Puts the model on the ground at the origin, facing +X.
    UPROPERTY(EditAnywhere, Category = "Player")
    FTransform PlayerPlacement;

    UPROPERTY(EditAnywhere, Category = "Opponent")
    TObjectPtr<UStaticMesh> OpponentMesh;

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
    void Show(const UArenaStandIns& StandIns);

    bool HasPlayer() const;
    bool HasOpponent() const;

    // Follows the player's point on the ground and turns to where the player runs, at rest towards LookAt.
    void FollowPlayer(FVector Ground, const TOptional<FVector>& LookAt, float Scale, float DeltaSeconds);
    // An unset Ground hides the opponent; it always faces LookAt.
    void FollowOpponent(const TOptional<FVector>& Ground, FVector LookAt, float DeltaSeconds);

    const USceneComponent* GetPlayer() const { return PlayerRoot; }
    const USceneComponent* GetOpponent() const { return OpponentRoot; }

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> PlayerRoot;

    UPROPERTY()
    TObjectPtr<USkeletalMeshComponent> Player;

    UPROPERTY()
    TObjectPtr<USceneComponent> OpponentRoot;

    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Opponent;

    // Soft light from all sides; the arena's single lamp leaves a model's shaded side black.
    UPROPERTY()
    TObjectPtr<USkyLightComponent> Fill;

    // The arena exposes for its dark ground, which washes out the colours of a model.
    UPROPERTY()
    TObjectPtr<UPostProcessComponent> Exposure;
};
