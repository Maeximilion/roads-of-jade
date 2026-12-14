#pragma once

#include "Containers/Array.h"
#include "Containers/Map.h"
#include "Math/IntPoint.h"
#include "Math/IntVector.h"
#include "UObject/NameTypes.h"

namespace RoadsOfJade
{
// Server rules for travel in the caravan region (MMO-G03-05, #26). Positions are integer centimetres.
// Prototype values; every number is a balance proposal for #55.
struct FTravelRules
{
    // Owner decision of 2026-12-14: players, mounts and caravans move 10% faster on a marked road.
    int32 RoadSpeedPercent = 110;
    // Allowance for latency when the server checks a reported move.
    int32 MoveTolerancePercent = 5;
    // At most this much time counts toward one reported step, so idle time cannot be banked for a jump.
    int32 MaxStepMs = 1000;
    // Upward movement per second; falling is free.
    int32 MaxClimbCmPerSecond = 400;
    // The path of a step is checked for walkable ground at this spacing.
    int32 PathSampleCm = 100;
    // No zone change and no return scroll within this time after combat.
    int32 CombatLockMs = 15000;
    // A player's caravan must be this close to change zone with its owner.
    int32 CaravanReachCm = 3000;
    // The return scroll as in Silkroad Online: the player stands still while it works; only death stops it.
    int32 ReturnScrollCastMs = 30000;
};

// A walkable rectangle of a zone; the ground lies between MinZ and MaxZ.
struct FGroundArea
{
    FIntPoint Min;
    FIntPoint Max;
    int32 MinZ;
    int32 MaxZ;
};

// A marked road section: a polyline the traveller must stay within HalfWidthCm of.
struct FRoadSection
{
    TArray<FIntPoint> Points;
    int32 HalfWidthCm;
};

// A defined exit area of one zone and the defined entry point in the next.
struct FZonePortal
{
    FName Id;
    FName FromZone;
    FIntVector ExitCm;
    int32 ExitRadiusCm;
    FName ToZone;
    FIntVector EntryCm;
};

struct FTravelZone
{
    FName Id;
    TArray<FGroundArea> Ground;
    TArray<FRoadSection> Roads;
};

struct FTownRecall
{
    FName Town;
    FName Zone;
    FIntVector PointCm;
};

struct FTravelMap
{
    TArray<FTravelZone> Zones;
    TArray<FZonePortal> Portals;
    TArray<FTownRecall> Towns;

    const FTravelZone* FindZone(FName Id) const;
    const FZonePortal* FindPortal(FName Id) const;
    const FTownRecall* FindTown(FName Town) const;
    bool IsValidGround(FName Zone, const FIntVector& PositionCm) const;
    bool IsOnRoad(FName Zone, const FIntVector& PositionCm) const;
};

enum class ETravelerKind : uint8
{
    Player,
    // A pack animal or cart owned by a player.
    Caravan,
};

enum class ETravelResult : uint8
{
    Accepted,
    UnknownTraveler,
    UnknownPortal,
    WrongZone,
    NotAtExit,
    InCombat,
    CaravanTooFar,
    CaravanLoaded,
    TooFast,
    Rooted,
    Defeated,
    NoScroll,
    UnknownTown,
    AlreadyCasting,
    NotCasting,
    // A reported position off the ground; the server put the traveller back.
    Rescued,
};

struct FTraveler
{
    int32 Id = 0;
    ETravelerKind Kind = ETravelerKind::Player;
    FName Zone;
    FIntVector PositionCm = FIntVector::ZeroValue;
    // The last position on valid ground; the rescue returns here.
    FName SafeZone;
    FIntVector SafePositionCm = FIntVector::ZeroValue;
    int64 LastMoveMs = 0;
    bool bDefeated = false;

    // Players
    int32 CaravanId = 0;
    int64 LastCombatMs = MIN_int64 / 2;
    int32 ReturnScrolls = 0;
    FName RecallTown;
    bool bCasting = false;
    int64 CastEndsMs = 0;

    // Caravans
    int32 OwnerId = 0;
    bool bLoaded = false;
};

class FRegionTravel
{
public:
    explicit FRegionTravel(const FTravelMap& InMap, const FTravelRules& InRules = FTravelRules()) : Map(InMap), Rules(InRules) {}

    // Server setup; a start off the ground is refused with 0.
    int32 AddPlayer(FName Zone, const FIntVector& PositionCm, int64 NowMs);
    int32 AddCaravan(int32 OwnerId, const FIntVector& PositionCm, bool bLoaded, int64 NowMs);

    // Facts from other server systems.
    void MarkCombat(int32 PlayerId, int64 NowMs);
    void SetDefeated(int32 PlayerId, bool bDefeated, int64 NowMs);
    bool SetReturnScrolls(int32 PlayerId, int32 Count);
    bool SetRecallTown(int32 PlayerId, FName Town);
    // A login restores the stored position; off the ground it becomes the stored safe position.
    ETravelResult Login(int32 TravelerId, FName Zone, const FIntVector& PositionCm, int64 NowMs);
    void AdvanceTo(int64 NowMs);

    // Client reports and commands.
    ETravelResult Move(int32 TravelerId, const FIntVector& PositionCm, int32 BaseSpeedCmPerSecond, int64 NowMs);
    ETravelResult ChangeZone(int32 PlayerId, FName PortalId, int64 NowMs);
    ETravelResult StartReturnScroll(int32 PlayerId, int64 NowMs);
    ETravelResult CancelReturnScroll(int32 PlayerId, int64 NowMs);

    int32 GetSpeedPercent(int32 TravelerId) const;
    const FTraveler* Find(int32 Id) const;
    int64 GetNowMs() const { return NowMs; }

private:
    FTraveler* FindMutable(int32 Id);
    void Place(FTraveler& Traveler, FName Zone, const FIntVector& PositionCm);
    bool InCombat(const FTraveler& Player) const;

    const FTravelMap& Map;
    const FTravelRules Rules;
    TArray<FTraveler> Travelers;
    int64 NowMs = 0;
};

// Pack animal speed (owner decision 35): the build sets the base as in Silkroad Online, load slows it, each tier
// adds a little; never faster than a running character. Percent of a running character; balance proposals.
enum class ECaravanBuild : uint8
{
    // A horse-like animal: fast, carries less.
    Fast,
    // A camel-like animal: slow, carries more.
    Heavy,
};

struct FCaravanSpeedRules
{
    int32 FastPercent = 96;
    int32 HeavyPercent = 72;
    int32 FullLoadSlowdownPercent = 20;
    int32 TierBonusPercent = 4;
};

// LoadPermille is the share of the animal's capacity in use, 0 to 1000; tiers count from 1.
int32 GetCaravanSpeedPercent(ECaravanBuild Build, int32 LoadPermille, int32 Tier,
    const FCaravanSpeedRules& Rules = FCaravanSpeedRules());

// Length of a route in centimetres and its travel time at a base speed, with the road bonus on road points.
struct FRouteMeasure
{
    int64 LengthCm = 0;
    int64 TravelMs = 0;
};

FRouteMeasure MeasureRoute(const FTravelMap& Map, FName Zone, const TArray<FIntVector>& Points, int32 BaseSpeedCmPerSecond,
    const FTravelRules& Rules = FTravelRules());
}
