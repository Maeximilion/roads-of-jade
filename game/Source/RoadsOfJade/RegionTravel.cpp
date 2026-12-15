#include "RegionTravel.h"

#include "Math/UnrealMathUtility.h"
#include "Math/Vector.h"

namespace RoadsOfJade
{
namespace
{
double HorizontalDistance(const FIntVector& A, const FIntVector& B)
{
    const double Dx = static_cast<double>(A.X) - B.X;
    const double Dy = static_cast<double>(A.Y) - B.Y;
    return FMath::Sqrt(Dx * Dx + Dy * Dy);
}

double DistanceToSegment(const FIntPoint P, const FIntPoint A, const FIntPoint B)
{
    const double Abx = static_cast<double>(B.X) - A.X;
    const double Aby = static_cast<double>(B.Y) - A.Y;
    const double Apx = static_cast<double>(P.X) - A.X;
    const double Apy = static_cast<double>(P.Y) - A.Y;
    const double LengthSquared = Abx * Abx + Aby * Aby;
    const double T = LengthSquared > 0.0 ? FMath::Clamp((Apx * Abx + Apy * Aby) / LengthSquared, 0.0, 1.0) : 0.0;
    const double Dx = Apx - T * Abx;
    const double Dy = Apy - T * Aby;
    return FMath::Sqrt(Dx * Dx + Dy * Dy);
}
}

const FTravelZone* FTravelMap::FindZone(const FName Id) const
{
    return Zones.FindByPredicate([Id](const FTravelZone& Zone) { return Zone.Id == Id; });
}

const FZonePortal* FTravelMap::FindPortal(const FName Id) const
{
    return Portals.FindByPredicate([Id](const FZonePortal& Portal) { return Portal.Id == Id; });
}

const FTownRecall* FTravelMap::FindTown(const FName Town) const
{
    return Towns.FindByPredicate([Town](const FTownRecall& Entry) { return Entry.Town == Town; });
}

bool FTravelMap::IsValidGround(const FName Zone, const FIntVector& PositionCm) const
{
    const FTravelZone* Found = FindZone(Zone);
    return Found && Found->Ground.ContainsByPredicate([&PositionCm](const FGroundArea& Area)
    {
        return Area.Min.X <= PositionCm.X && PositionCm.X <= Area.Max.X && Area.Min.Y <= PositionCm.Y
            && PositionCm.Y <= Area.Max.Y && Area.MinZ <= PositionCm.Z && PositionCm.Z <= Area.MaxZ;
    });
}

bool FTravelMap::IsOnRoad(const FName Zone, const FIntVector& PositionCm) const
{
    const FTravelZone* Found = FindZone(Zone);
    if (!Found)
    {
        return false;
    }
    const FIntPoint Point(PositionCm.X, PositionCm.Y);
    for (const FRoadSection& Road : Found->Roads)
    {
        for (int32 Index = 1; Index < Road.Points.Num(); ++Index)
        {
            if (DistanceToSegment(Point, Road.Points[Index - 1], Road.Points[Index]) <= Road.HalfWidthCm)
            {
                return true;
            }
        }
    }
    return false;
}

int32 FRegionTravel::AddPlayer(const FName Zone, const FIntVector& PositionCm, const int64 AtMs)
{
    AdvanceTo(AtMs);
    if (!Map.IsValidGround(Zone, PositionCm))
    {
        return 0;
    }
    FTraveler& Player = Travelers.AddDefaulted_GetRef();
    Player.Id = Travelers.Num();
    Player.Kind = ETravelerKind::Player;
    Player.LastMoveMs = NowMs;
    Place(Player, Zone, PositionCm);
    return Player.Id;
}

int32 FRegionTravel::AddCaravan(const int32 OwnerId, const FIntVector& PositionCm, const bool bLoaded, const int64 AtMs)
{
    AdvanceTo(AtMs);
    const FTraveler* Owner = Find(OwnerId);
    if (!Owner || Owner->Kind != ETravelerKind::Player || Owner->CaravanId != 0 || Owner->bCasting
        || !Map.IsValidGround(Owner->Zone, PositionCm))
    {
        return 0;
    }
    const FName Zone = Owner->Zone;
    FTraveler& Caravan = Travelers.AddDefaulted_GetRef();
    Caravan.Id = Travelers.Num();
    Caravan.Kind = ETravelerKind::Caravan;
    Caravan.OwnerId = OwnerId;
    Caravan.bLoaded = bLoaded;
    Caravan.LastMoveMs = NowMs;
    Place(Caravan, Zone, PositionCm);
    FindMutable(OwnerId)->CaravanId = Caravan.Id;
    return Caravan.Id;
}

const FTraveler* FRegionTravel::Find(const int32 Id) const
{
    return Id > 0 && Travelers.IsValidIndex(Id - 1) ? &Travelers[Id - 1] : nullptr;
}

FTraveler* FRegionTravel::FindMutable(const int32 Id)
{
    return Id > 0 && Travelers.IsValidIndex(Id - 1) ? &Travelers[Id - 1] : nullptr;
}

void FRegionTravel::Place(FTraveler& Traveler, const FName Zone, const FIntVector& PositionCm)
{
    Traveler.Zone = Zone;
    Traveler.PositionCm = PositionCm;
    Traveler.SafeZone = Zone;
    Traveler.SafePositionCm = PositionCm;
}

bool FRegionTravel::InCombat(const FTraveler& Player) const
{
    return NowMs - Player.LastCombatMs < Rules.CombatLockMs;
}

void FRegionTravel::MarkCombat(const int32 PlayerId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    if (FTraveler* Player = FindMutable(PlayerId))
    {
        Player->LastCombatMs = NowMs;
    }
}

void FRegionTravel::SetDefeated(const int32 PlayerId, const bool bDefeated, const int64 AtMs)
{
    AdvanceTo(AtMs);
    if (FTraveler* Player = FindMutable(PlayerId))
    {
        Player->bDefeated = bDefeated;
        // Death ends the return scroll's cast; the scroll is spent.
        Player->bCasting &= !bDefeated;
    }
}

bool FRegionTravel::SetReturnScrolls(const int32 PlayerId, const int32 Count)
{
    FTraveler* Player = FindMutable(PlayerId);
    if (!Player || Player->Kind != ETravelerKind::Player || Count < 0)
    {
        return false;
    }
    Player->ReturnScrolls = Count;
    return true;
}

bool FRegionTravel::SetRecallTown(const int32 PlayerId, const FName Town)
{
    FTraveler* Player = FindMutable(PlayerId);
    if (!Player || Player->Kind != ETravelerKind::Player || !Map.FindTown(Town))
    {
        return false;
    }
    Player->RecallTown = Town;
    return true;
}

ETravelResult FRegionTravel::Login(const int32 TravelerId, const FName Zone, const FIntVector& PositionCm, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FTraveler* Traveler = FindMutable(TravelerId);
    if (!Traveler)
    {
        return ETravelResult::UnknownTraveler;
    }
    Traveler->LastMoveMs = NowMs;
    if (!Map.IsValidGround(Zone, PositionCm))
    {
        Traveler->Zone = Traveler->SafeZone;
        Traveler->PositionCm = Traveler->SafePositionCm;
        return ETravelResult::Rescued;
    }
    Place(*Traveler, Zone, PositionCm);
    return ETravelResult::Accepted;
}

void FRegionTravel::AdvanceTo(int64 TargetMs)
{
    NowMs = FMath::Max(NowMs, TargetMs);
    for (FTraveler& Player : Travelers)
    {
        if (Player.bCasting && Player.CastEndsMs <= NowMs)
        {
            Player.bCasting = false;
            const FTownRecall* Town = Map.FindTown(Player.RecallTown);
            Place(Player, Town->Zone, Town->PointCm);
            Player.LastMoveMs = Player.CastEndsMs;
        }
    }
}

int32 FRegionTravel::GetSpeedPercent(const int32 TravelerId) const
{
    const FTraveler* Traveler = Find(TravelerId);
    return Traveler && Map.IsOnRoad(Traveler->Zone, Traveler->PositionCm) ? Rules.RoadSpeedPercent : 100;
}

ETravelResult FRegionTravel::Move(const int32 TravelerId, const FIntVector& PositionCm, const int32 BaseSpeedCmPerSecond, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FTraveler* Traveler = FindMutable(TravelerId);
    if (!Traveler)
    {
        return ETravelResult::UnknownTraveler;
    }
    if (Traveler->bDefeated)
    {
        return ETravelResult::Defeated;
    }
    if (Traveler->bCasting)
    {
        return ETravelResult::Rooted;
    }
    // The road bonus counts when the step starts or ends on the road.
    const bool bRoad = Map.IsOnRoad(Traveler->Zone, Traveler->PositionCm) || Map.IsOnRoad(Traveler->Zone, PositionCm);
    const double Seconds = FMath::Min<int64>(NowMs - Traveler->LastMoveMs, Rules.MaxStepMs) / 1000.0;
    const double Allowed = static_cast<double>(BaseSpeedCmPerSecond) * (bRoad ? Rules.RoadSpeedPercent : 100) / 100.0
        * (100 + Rules.MoveTolerancePercent) / 100.0 * Seconds;
    const double Distance = HorizontalDistance(Traveler->PositionCm, PositionCm);
    if (Distance > Allowed || PositionCm.Z - Traveler->PositionCm.Z > Rules.MaxClimbCmPerSecond * Seconds)
    {
        return ETravelResult::TooFast;
    }
    Traveler->LastMoveMs = NowMs;
    // Every sample along the step must be walkable, so a step cannot cross a gap.
    bool bPathOnGround = Map.IsValidGround(Traveler->Zone, PositionCm);
    // Over the full 3D length and rounded up, so no two checks lie farther apart than the sample spacing,
    // also when a step drops between stacked ground.
    const double PathLength = FVector(PositionCm - Traveler->PositionCm).Size();
    const int32 Samples = FMath::Max(1, FMath::CeilToInt32(PathLength / FMath::Max(1, Rules.PathSampleCm)));
    for (int32 Index = 1; bPathOnGround && Index < Samples; ++Index)
    {
        const double T = static_cast<double>(Index) / Samples;
        const FIntVector From = Traveler->PositionCm;
        bPathOnGround = Map.IsValidGround(Traveler->Zone, FIntVector(
            From.X + FMath::RoundToInt32((PositionCm.X - From.X) * T), From.Y + FMath::RoundToInt32((PositionCm.Y - From.Y) * T),
            From.Z + FMath::RoundToInt32((PositionCm.Z - From.Z) * T)));
    }
    if (!bPathOnGround)
    {
        // Through the map or off the walkable ground: back to the last valid ground, no gain, combat unchanged.
        Traveler->PositionCm = Traveler->SafePositionCm;
        Traveler->Zone = Traveler->SafeZone;
        return ETravelResult::Rescued;
    }
    Place(*Traveler, Traveler->Zone, PositionCm);
    return ETravelResult::Accepted;
}

ETravelResult FRegionTravel::ChangeZone(const int32 PlayerId, const FName PortalId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FTraveler* Player = FindMutable(PlayerId);
    if (!Player || Player->Kind != ETravelerKind::Player)
    {
        return ETravelResult::UnknownTraveler;
    }
    if (Player->bDefeated)
    {
        return ETravelResult::Defeated;
    }
    if (Player->bCasting)
    {
        return ETravelResult::Rooted;
    }
    const FZonePortal* Portal = Map.FindPortal(PortalId);
    if (!Portal)
    {
        return ETravelResult::UnknownPortal;
    }
    if (Player->Zone != Portal->FromZone)
    {
        return ETravelResult::WrongZone;
    }
    // The exit area is a sphere: a player above or below it has not reached it.
    if (FVector(Player->PositionCm - Portal->ExitCm).Size() > Portal->ExitRadiusCm)
    {
        return ETravelResult::NotAtExit;
    }
    if (InCombat(*Player))
    {
        return ETravelResult::InCombat;
    }
    FTraveler* Caravan = FindMutable(Player->CaravanId);
    const bool bCaravanNear = Caravan && Caravan->Zone == Player->Zone
        && FVector(Caravan->PositionCm - Player->PositionCm).Size() <= Rules.CaravanReachCm;
    if (Caravan && !bCaravanNear)
    {
        // A loaded caravan must come along; an empty one left behind (after a return scroll) stays where it is.
        if (Caravan->bLoaded)
        {
            return ETravelResult::CaravanTooFar;
        }
        Caravan = nullptr;
    }
    if (Caravan && (InCombat(*Caravan) || Caravan->bDefeated))
    {
        return ETravelResult::InCombat;
    }
    // Owner and caravan arrive together at the defined entry point.
    Place(*Player, Portal->ToZone, Portal->EntryCm);
    Player->LastMoveMs = NowMs;
    if (Caravan)
    {
        Place(*Caravan, Portal->ToZone, Portal->EntryCm);
        Caravan->LastMoveMs = NowMs;
    }
    return ETravelResult::Accepted;
}

ETravelResult FRegionTravel::StartReturnScroll(const int32 PlayerId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FTraveler* Player = FindMutable(PlayerId);
    if (!Player || Player->Kind != ETravelerKind::Player)
    {
        return ETravelResult::UnknownTraveler;
    }
    if (Player->bDefeated)
    {
        return ETravelResult::Defeated;
    }
    if (Player->bCasting)
    {
        return ETravelResult::AlreadyCasting;
    }
    if (Player->ReturnScrolls <= 0)
    {
        return ETravelResult::NoScroll;
    }
    if (!Map.FindTown(Player->RecallTown))
    {
        return ETravelResult::UnknownTown;
    }
    if (InCombat(*Player))
    {
        return ETravelResult::InCombat;
    }
    const FTraveler* Caravan = Find(Player->CaravanId);
    if (Caravan && Caravan->bLoaded)
    {
        // A return with cargo would carry it ahead.
        return ETravelResult::CaravanLoaded;
    }
    --Player->ReturnScrolls;
    Player->bCasting = true;
    Player->CastEndsMs = NowMs + Rules.ReturnScrollCastMs;
    return ETravelResult::Accepted;
}

ETravelResult FRegionTravel::CancelReturnScroll(const int32 PlayerId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FTraveler* Player = FindMutable(PlayerId);
    if (!Player || Player->Kind != ETravelerKind::Player)
    {
        return ETravelResult::UnknownTraveler;
    }
    if (!Player->bCasting)
    {
        return ETravelResult::NotCasting;
    }
    // As in Silkroad Online the scroll is spent.
    Player->bCasting = false;
    return ETravelResult::Accepted;
}

int32 GetCaravanSpeedPercent(const ECaravanBuild Build, const int32 LoadPermille, const int32 Tier,
    const FCaravanSpeedRules& Rules)
{
    const int64 Base = Build == ECaravanBuild::Fast ? Rules.FastPercent : Rules.HeavyPercent;
    const int64 TierFactor = 100 + int64{Rules.TierBonusPercent} * (FMath::Max(Tier, 1) - 1);
    const int64 LoadFactor = 1000 - int64{Rules.FullLoadSlowdownPercent} * 10 * FMath::Clamp(LoadPermille, 0, 1000) / 1000;
    return static_cast<int32>(FMath::Min<int64>(100, Base * TierFactor * LoadFactor / (100 * 1000)));
}

FRouteMeasure MeasureRoute(const FTravelMap& Map, const FName Zone, const TArray<FIntVector>& Points,
    const int32 BaseSpeedCmPerSecond, const FTravelRules& Rules)
{
    FRouteMeasure Result;
    double TravelMs = 0.0;
    for (int32 Index = 1; Index < Points.Num(); ++Index)
    {
        const double Length = HorizontalDistance(Points[Index - 1], Points[Index]);
        // The same rule as a move: the bonus counts when the segment starts or ends on the road.
        const bool bRoad = Map.IsOnRoad(Zone, Points[Index - 1]) || Map.IsOnRoad(Zone, Points[Index]);
        Result.LengthCm += FMath::RoundToInt64(Length);
        TravelMs += Length * 1000.0 * 100.0 / (static_cast<double>(BaseSpeedCmPerSecond) * (bRoad ? Rules.RoadSpeedPercent : 100));
    }
    Result.TravelMs = FMath::RoundToInt64(TravelMs);
    return Result;
}
}
