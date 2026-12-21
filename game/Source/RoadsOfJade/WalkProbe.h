#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "WalkProbe.generated.h"

namespace RoadsOfJade
{
// A piece of planned ground and the ways to walk on it (MMO-G03-05, #26; docs/walk-probe.md). Centimetres in the
// axes of the town plans, which are Unreal's: X north, Y east, Z up. The ground is a measuring surface, not a map.
struct FWalkRoute
{
    FString Id;
    // The height of a point is not used; the walker stands on the ground below or above it.
    TArray<FVector> Points;
};

struct FWalkPlan
{
    TArray<FVector> Vertices;
    // Indices into Vertices, counted from 0; either winding.
    TArray<FIntVector> Triangles;
    TArray<FWalkRoute> Routes;
};

// {"vertices":[[x,y,z]],"triangles":[[a,b,c]],"routes":[{"id":"A-B","points":[[x,y],[x,y]]}]}
// Refuses a plan a walk could not use and names the reason.
bool ParseWalkPlan(const FString& Json, FWalkPlan& Plan, FString& Error);

enum class EWalkEnd : uint8
{
    Arrived,
    // No ground below the start, or on the way none below the figure, a drop higher than it can climb, or a slide.
    LeftGround,
    // Still on the ground, but not at the end in twice the time the route needs.
    TimedOut,
};

struct FWalkResult
{
    EWalkEnd End = EWalkEnd::Arrived;
    // Where the feet stood at the end; after leaving the ground, the last point of it below the figure.
    FVector StoppedCm = FVector::ZeroVector;
    double Seconds = 0.0;
    double WalkedCm = 0.0;
    double RouteCm = 0.0;
};

const TCHAR* ToString(EWalkEnd End);

// One actor whose visible surface is its collision: exactly the plan's triangles, nothing below them.
AActor* SpawnWalkGround(UWorld& World, const FWalkPlan& Plan);
}

// The engine's standard character at the walking speed of the combat rules, walking a route by itself.
UCLASS()
class AWalkProbeWalker : public ACharacter
{
    GENERATED_BODY()

public:
    AWalkProbeWalker();
    virtual void Tick(float DeltaSeconds) override;

    // Starts on the ground at the first point; without ground there the walk has ended at once.
    void StartRoute(const TArray<FVector>& Points);
    bool IsWalking() const { return bWalking; }
    const RoadsOfJade::FWalkResult& GetResult() const { return Result; }

private:
    bool PlaceAt(const FVector& PointCm);
    // The first ground straight below a point.
    bool FindGround(const FVector& From, FVector& Ground) const;
    void Finish(RoadsOfJade::EWalkEnd End, const FVector& Where);
    FVector GetFeet() const;

    TArray<FVector> Route;
    int32 Next = 0;
    bool bWalking = false;
    FVector Last = FVector::ZeroVector;
    // The ground below the figure when it last walked on it.
    FVector Grounded = FVector::ZeroVector;
    float InAir = 0.0f;
    RoadsOfJade::FWalkResult Result;
};

// -RojWalkPlan=<file> builds the ground of a plan kept outside the repository and walks every route once;
// -RojWalkReport=<file> receives the results, then the game quits.
UCLASS()
class AWalkProbeMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AWalkProbeMode();
    virtual void StartPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    void Quit(const FString& Reason);

    RoadsOfJade::FWalkPlan Plan;
    FString ReportFile;
    TArray<RoadsOfJade::FWalkResult> Results;

    UPROPERTY()
    TObjectPtr<AWalkProbeWalker> Walker;
};
