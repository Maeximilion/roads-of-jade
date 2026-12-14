#include "RegionTravel.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::RegionTravelTests
{
namespace
{
const FName Huayin(TEXT("Huayin"));
const FName Huazhou(TEXT("Huazhou"));
const FName West(TEXT("HuayinWest"));
const FName East(TEXT("HuazhouEast"));

constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

// Two synthetic zones joined by a portal pair, a road along Huayin's x axis and a recall point in Huayin.
FTravelMap TestMap()
{
    FTravelMap Map;
    Map.Zones = {
        { Huayin, { { { -10000, -10000 }, { 10000, 10000 }, 0, 1000 } }, { { { { -10000, 0 }, { 10000, 0 } }, 400 } } },
        { Huazhou, { { { -10000, -10000 }, { 10000, 10000 }, 0, 1000 } }, {} },
    };
    Map.Portals = {
        { West, Huayin, { -9500, 0, 100 }, 500, Huazhou, { 9000, 0, 100 } },
        { East, Huazhou, { 9500, 0, 100 }, 500, Huayin, { -9000, 0, 100 } },
    };
    Map.Towns = { { Huayin, Huayin, { 0, 2000, 100 } } };
    return Map;
}

void Same(FAutomationTestBase& Test, const TCHAR* What, const ETravelResult Actual, const ETravelResult Expected)
{
    Test.TestEqual(What, static_cast<int32>(Actual), static_cast<int32>(Expected));
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRegionRoadSpeedTest, "RoadsOfJade.Region.RoadSpeed", TestFlags)

bool FRegionRoadSpeedTest::RunTest(const FString& Parameters)
{
    const FTravelMap Map = TestMap();
    FRegionTravel Travel(Map);
    const int32 OnRoad = Travel.AddPlayer(Huayin, { 0, 0, 100 }, 0);
    const int32 OffRoad = Travel.AddPlayer(Huayin, { 0, 5000, 100 }, 0);
    TestEqual(TEXT("10% faster on the marked road"), Travel.GetSpeedPercent(OnRoad), 110);
    TestEqual(TEXT("Normal speed off the road"), Travel.GetSpeedPercent(OffRoad), 100);

    // 500 cm/s for one second: 550 on the road, 500 off it, each with 5% allowance for latency.
    Same(*this, TEXT("A road step within 110%"), Travel.Move(OnRoad, { 570, 0, 100 }, 500, 1000), ETravelResult::Accepted);
    Same(*this, TEXT("The same step off the road is too fast"), Travel.Move(OffRoad, { 570, 5000, 100 }, 500, 1000),
        ETravelResult::TooFast);
    TestEqual(TEXT("A refused step does not move"), Travel.Find(OffRoad)->PositionCm, FIntVector(0, 5000, 100));
    Same(*this, TEXT("A normal step off the road"), Travel.Move(OffRoad, { 520, 5000, 100 }, 500, 1000), ETravelResult::Accepted);
    Same(*this, TEXT("Twice the speed is refused on the road too"), Travel.Move(OnRoad, { 1800, 0, 100 }, 500, 2000),
        ETravelResult::TooFast);

    // Idle time is not banked: after ten quiet seconds a step still counts as one second.
    Same(*this, TEXT("No jump after waiting"), Travel.Move(OffRoad, { 520, 9000, 100 }, 500, 11000), ETravelResult::TooFast);
    // Climbing is limited to 4 m per second; falling is free.
    Same(*this, TEXT("No instant climb"), Travel.Move(OffRoad, { 520, 5000, 900 }, 500, 12000), ETravelResult::TooFast);
    Same(*this, TEXT("A slope within the climb rate"), Travel.Move(OffRoad, { 520, 5100, 400 }, 500, 13000), ETravelResult::Accepted);

    // Route measurement for the scale test: the road leg is shorter in time by the bonus.
    const FRouteMeasure Road = MeasureRoute(Map, Huayin, { { -5000, 0, 100 }, { 5000, 0, 100 } }, 500);
    const FRouteMeasure Detour = MeasureRoute(Map, Huayin, { { -5000, 5000, 100 }, { 5000, 5000, 100 } }, 500);
    TestEqual(TEXT("Route length"), Road.LengthCm, int64{10000});
    TestEqual(TEXT("Road time 10000 / 550 cm per second"), Road.TravelMs, int64{18182});
    TestEqual(TEXT("Off-road time 10000 / 500 cm per second"), Detour.TravelMs, int64{20000});
    // Pack animal speed in percent of a running character.
    TestEqual(TEXT("Fast and empty"), GetCaravanSpeedPercent(ECaravanBuild::Fast, 0, 1), 96);
    TestEqual(TEXT("Fast and fully loaded: 20% slower"), GetCaravanSpeedPercent(ECaravanBuild::Fast, 1000, 1), 76);
    TestEqual(TEXT("Heavy and empty"), GetCaravanSpeedPercent(ECaravanBuild::Heavy, 0, 1), 72);
    TestEqual(TEXT("Heavy, half loaded"), GetCaravanSpeedPercent(ECaravanBuild::Heavy, 500, 1), 64);
    TestEqual(TEXT("Heavy, fully loaded, tier 3"), GetCaravanSpeedPercent(ECaravanBuild::Heavy, 1000, 3), 62);
    TestEqual(TEXT("Never faster than running"), GetCaravanSpeedPercent(ECaravanBuild::Fast, 0, 5), 100);
    TestEqual(TEXT("Load beyond capacity counts as full"), GetCaravanSpeedPercent(ECaravanBuild::Fast, 5000, 1), 76);
    const FRouteMeasure OntoRoad = MeasureRoute(Map, Huayin, { { 0, 0, 100 }, { 0, 500, 100 } }, 500);
    TestEqual(TEXT("A segment leaving the road gets the bonus, as a move does"), OntoRoad.TravelMs, int64{909});
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRegionZoneChangeTest, "RoadsOfJade.Region.ZoneChange", TestFlags)

bool FRegionZoneChangeTest::RunTest(const FString& Parameters)
{
    const FTravelMap Map = TestMap();
    FRegionTravel Travel(Map);
    const int32 Trader = Travel.AddPlayer(Huayin, { -9500, 100, 100 }, 0);
    const int32 Caravan = Travel.AddCaravan(Trader, { -9500, 5000, 100 }, true, 0);
    TestTrue(TEXT("The caravan belongs to its trader"), Caravan != 0 && Travel.Find(Trader)->CaravanId == Caravan);
    TestEqual(TEXT("A second caravan is refused"), Travel.AddCaravan(Trader, { -9500, 0, 100 }, false, 0), 0);
    TestEqual(TEXT("A caravan off the ground is refused"), Travel.AddCaravan(Travel.AddPlayer(Huayin, { 0, 0, 100 }, 0),
        { 0, 0, -500 }, false, 0), 0);

    Same(*this, TEXT("An unknown portal"), Travel.ChangeZone(Trader, FName(TEXT("FixtureGate")), 0), ETravelResult::UnknownPortal);
    Same(*this, TEXT("A portal of another zone"), Travel.ChangeZone(Trader, East, 0), ETravelResult::WrongZone);
    Same(*this, TEXT("Only a caravan can be refused, never a missing player"), Travel.ChangeZone(Caravan, West, 0),
        ETravelResult::UnknownTraveler);
    Same(*this, TEXT("The caravan is too far behind"), Travel.ChangeZone(Trader, West, 0), ETravelResult::CaravanTooFar);
    for (int32 Step = 1; Step <= 5; ++Step)
    {
        Travel.Move(Caravan, { -9500, 5000 - Step * 500, 100 }, 1000, Step * 1000);
    }
    Travel.MarkCombat(Trader, 6000);
    Same(*this, TEXT("No zone change within 15 s of combat"), Travel.ChangeZone(Trader, West, 20999), ETravelResult::InCombat);
    Travel.MarkCombat(Caravan, 21000);
    Same(*this, TEXT("Nor while the caravan itself is in combat"), Travel.ChangeZone(Trader, West, 35999), ETravelResult::InCombat);
    Same(*this, TEXT("Trader and caravan change zone together, 15 s after the caravan's fight"),
        Travel.ChangeZone(Trader, West, 36000), ETravelResult::Accepted);
    for (const int32 Id : { Trader, Caravan })
    {
        TestEqual(TEXT("Arrival in the next zone"), Travel.Find(Id)->Zone, Huazhou);
        TestEqual(TEXT("Arrival at the defined entry point"), Travel.Find(Id)->PositionCm, FIntVector(9000, 0, 100));
    }
    TestTrue(TEXT("The entry point is valid ground"), Map.IsValidGround(Huazhou, { 9000, 0, 100 }));
    TestTrue(TEXT("The cargo is still loaded"), Travel.Find(Caravan)->bLoaded);
    TestEqual(TEXT("The owner is unchanged"), Travel.Find(Caravan)->OwnerId, Trader);
    TestEqual(TEXT("The owner still leads the caravan"), Travel.Find(Trader)->CaravanId, Caravan);
    Travel.SetDefeated(Trader, true, 37000);
    Same(*this, TEXT("A defeated player cannot move"), Travel.Move(Trader, { 9100, 0, 100 }, 500, 38000), ETravelResult::Defeated);
    Same(*this, TEXT("A defeated player cannot change zone"), Travel.ChangeZone(Trader, East, 38000), ETravelResult::Defeated);

    // Away from the exit, and a loaded caravan in another zone.
    FRegionTravel Other(Map);
    const int32 Hauler = Other.AddPlayer(Huayin, { -8000, 0, 100 }, 0);
    Same(*this, TEXT("Away from the exit area"), Other.ChangeZone(Hauler, West, 0), ETravelResult::NotAtExit);
    const int32 Above = Other.AddPlayer(Huayin, { -9500, 0, 1000 }, 0);
    Same(*this, TEXT("Above the exit is not at the exit"), Other.ChangeZone(Above, West, 0), ETravelResult::NotAtExit);
    FRegionTravel High(Map);
    const int32 Low = High.AddPlayer(Huayin, { -9500, 0, 100 }, 0);
    High.AddCaravan(Low, { -9500, 2999, 1000 }, true, 0);
    Same(*this, TEXT("A loaded caravan 30 m away on the level and 9 m higher is too far"), High.ChangeZone(Low, West, 0),
        ETravelResult::CaravanTooFar);
    for (int32 Step = 1; Step <= 3; ++Step)
    {
        Other.Move(Hauler, { -8000 - Step * 500, 100, 100 }, 500, Step * 1000);
    }
    const int32 Loaded = Other.AddCaravan(Hauler, { -9500, 300, 100 }, true, 3000);
    Other.Login(Loaded, Huazhou, { -9500, 300, 100 }, 3000);
    Same(*this, TEXT("A loaded caravan in another zone blocks"), Other.ChangeZone(Hauler, West, 3000), ETravelResult::CaravanTooFar);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRegionRescueTest, "RoadsOfJade.Region.GroundRescue", TestFlags)

bool FRegionRescueTest::RunTest(const FString& Parameters)
{
    const FTravelMap Map = TestMap();
    FRegionTravel Travel(Map);
    TestEqual(TEXT("A start off the ground is refused"), Travel.AddPlayer(Huayin, { 0, 0, -50 }, 0), 0);
    const int32 Player = Travel.AddPlayer(Huayin, { 0, 0, 100 }, 0);
    Same(*this, TEXT("A step on the ground"), Travel.Move(Player, { 400, 0, 120 }, 500, 1000), ETravelResult::Accepted);
    Travel.MarkCombat(Player, 1000);
    const int64 CombatMs = Travel.Find(Player)->LastCombatMs;
    Same(*this, TEXT("Falling through the map is rescued"), Travel.Move(Player, { 800, 0, -2000 }, 500, 2000), ETravelResult::Rescued);
    TestEqual(TEXT("Back at the last valid ground, no distance gained"), Travel.Find(Player)->PositionCm, FIntVector(400, 0, 120));
    TestEqual(TEXT("The rescue does not end combat"), Travel.Find(Player)->LastCombatMs, CombatMs);
    Same(*this, TEXT("Leaving the walkable ground is rescued"), Travel.Move(Player, { 400, 10400, 120 }, 20000, 3000),
        ETravelResult::Rescued);
    TestEqual(TEXT("Back again"), Travel.Find(Player)->PositionCm, FIntVector(400, 0, 120));

    Same(*this, TEXT("A login at an invalid position is rescued"), Travel.Login(Player, Huayin, { 0, 0, -9000 }, 4000),
        ETravelResult::Rescued);
    TestEqual(TEXT("At the stored safe position"), Travel.Find(Player)->PositionCm, FIntVector(400, 0, 120));
    Same(*this, TEXT("A login at a valid position"), Travel.Login(Player, Huayin, { 1000, 1000, 100 }, 5000), ETravelResult::Accepted);
    Same(*this, TEXT("A login in an unknown zone is rescued"), Travel.Login(Player, FName(TEXT("FixtureNowhere")), { 0, 0, 0 }, 6000),
        ETravelResult::Rescued);
    TestEqual(TEXT("At the last valid position of the known zone"), Travel.Find(Player)->Zone, Huayin);

    // A step whose end lies on ground but whose path crosses a gap is rescued, not accepted.
    FTravelMap Gap = Map;
    Gap.Zones[0].Ground = { { { -10000, -10000 }, { -100, 10000 }, 0, 1000 }, { { 100, -10000 }, { 10000, 10000 }, 0, 1000 } };
    FRegionTravel Over(Gap);
    const int32 Jumper = Over.AddPlayer(Huayin, { -100, 0, 100 }, 0);
    Same(*this, TEXT("No step across a gap"), Over.Move(Jumper, { 100, 0, 100 }, 500, 1000), ETravelResult::Rescued);
    TestEqual(TEXT("Still on the near side"), Over.Find(Jumper)->PositionCm, FIntVector(-100, 0, 100));
    FTravelMap Narrow = Map;
    Narrow.Zones[0].Ground = { { { -10000, -10000 }, { -75, 10000 }, 0, 1000 }, { { 75, -10000 }, { 10000, 10000 }, 0, 1000 } };
    FRegionTravel Short(Narrow);
    const int32 Hopper = Short.AddPlayer(Huayin, { -75, 0, 100 }, 0);
    Same(*this, TEXT("A step of 150 cm checks its middle too"), Short.Move(Hopper, { 75, 0, 100 }, 500, 1000), ETravelResult::Rescued);
    FTravelMap Stacked = Map;
    Stacked.Zones[0].Ground = { { { -1000, -1000 }, { 1000, 1000 }, 0, 100 }, { { -1000, -1000 }, { 1000, 1000 }, 900, 1000 } };
    FRegionTravel Drop(Stacked);
    const int32 Faller = Drop.AddPlayer(Huayin, { 0, 0, 900 }, 0);
    Same(*this, TEXT("A drop between stacked ground checks the air in between"), Drop.Move(Faller, { 0, 0, 100 }, 500, 1000),
        ETravelResult::Rescued);
    TestEqual(TEXT("Still on the upper level"), Drop.Find(Faller)->PositionCm, FIntVector(0, 0, 900));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRegionReturnScrollTest, "RoadsOfJade.Region.ReturnScroll", TestFlags)

bool FRegionReturnScrollTest::RunTest(const FString& Parameters)
{
    const FTravelMap Map = TestMap();
    FRegionTravel Travel(Map);
    const int32 Player = Travel.AddPlayer(Huazhou, { 0, 0, 100 }, 0);
    Same(*this, TEXT("No scroll"), Travel.StartReturnScroll(Player, 0), ETravelResult::NoScroll);
    TestFalse(TEXT("A negative count is refused"), Travel.SetReturnScrolls(Player, -1));
    TestTrue(TEXT("The server grants three scrolls"), Travel.SetReturnScrolls(Player, 3));
    Same(*this, TEXT("No recall town yet"), Travel.StartReturnScroll(Player, 0), ETravelResult::UnknownTown);
    TestFalse(TEXT("An unknown town is refused"), Travel.SetRecallTown(Player, FName(TEXT("FixtureTown"))));
    TestTrue(TEXT("Huayin is the recall town"), Travel.SetRecallTown(Player, Huayin));
    Travel.MarkCombat(Player, 1000);
    Same(*this, TEXT("Not within 15 s of combat"), Travel.StartReturnScroll(Player, 15999), ETravelResult::InCombat);
    const int32 Caravan = Travel.AddCaravan(Player, { 0, 500, 100 }, true, 16000);
    Same(*this, TEXT("Not with a loaded caravan"), Travel.StartReturnScroll(Player, 16000), ETravelResult::CaravanLoaded);
    TestEqual(TEXT("Refusals spend no scroll"), Travel.Find(Player)->ReturnScrolls, 3);

    FRegionTravel Free(Map);
    const int32 Walker = Free.AddPlayer(Huazhou, { 0, 0, 100 }, 0);
    const int32 Empty = Free.AddCaravan(Walker, { 0, 500, 100 }, false, 0);
    Free.SetReturnScrolls(Walker, 3);
    Free.SetRecallTown(Walker, Huayin);
    Same(*this, TEXT("The cast starts with an empty caravan"), Free.StartReturnScroll(Walker, 1000), ETravelResult::Accepted);
    TestEqual(TEXT("The scroll is spent at the start"), Free.Find(Walker)->ReturnScrolls, 2);
    Same(*this, TEXT("Only one cast at a time"), Free.StartReturnScroll(Walker, 1000), ETravelResult::AlreadyCasting);
    Same(*this, TEXT("The player stands still while casting"), Free.Move(Walker, { 100, 0, 100 }, 500, 2000), ETravelResult::Rooted);
    Same(*this, TEXT("No zone change while casting"), Free.ChangeZone(Walker, East, 2000), ETravelResult::Rooted);
    Free.MarkCombat(Walker, 5000);
    Free.AdvanceTo(30999);
    TestEqual(TEXT("Damage does not stop the cast; still in Huazhou"), Free.Find(Walker)->Zone, Huazhou);
    Free.AdvanceTo(31000);
    TestEqual(TEXT("After 30 s in the recall town's zone"), Free.Find(Walker)->Zone, Huayin);
    TestEqual(TEXT("At the recall point"), Free.Find(Walker)->PositionCm, FIntVector(0, 2000, 100));
    TestEqual(TEXT("The empty caravan stays where it was"), Free.Find(Empty)->Zone, Huazhou);

    Same(*this, TEXT("Nothing to cancel"), Free.CancelReturnScroll(Walker, 40000), ETravelResult::NotCasting);
    Free.StartReturnScroll(Walker, 40000);
    Same(*this, TEXT("The player cancels"), Free.CancelReturnScroll(Walker, 41000), ETravelResult::Accepted);
    TestEqual(TEXT("A cancelled scroll is spent"), Free.Find(Walker)->ReturnScrolls, 1);
    Same(*this, TEXT("A walk after the cancel"), Free.Move(Walker, { 500, 2000, 100 }, 500, 41500), ETravelResult::Accepted);
    Free.StartReturnScroll(Walker, 42000);
    Free.SetDefeated(Walker, true, 43000);
    Free.AdvanceTo(80000);
    TestFalse(TEXT("Death ends the cast"), Free.Find(Walker)->bCasting);
    TestEqual(TEXT("A defeated player does not arrive"), Free.Find(Walker)->PositionCm, FIntVector(500, 2000, 100));
    Same(*this, TEXT("A defeated player cannot read a scroll"), Free.StartReturnScroll(Walker, 80000), ETravelResult::Defeated);

    // An empty caravan left behind by the scroll does not lock its owner in the recall zone.
    FRegionTravel Lock(Map);
    const int32 Owner = Lock.AddPlayer(Huazhou, { 0, 0, 100 }, 0);
    Lock.AddCaravan(Owner, { 0, 500, 100 }, false, 0);
    Lock.SetReturnScrolls(Owner, 1);
    Lock.SetRecallTown(Owner, Huayin);
    Lock.StartReturnScroll(Owner, 0);
    TestEqual(TEXT("No caravan can be added while the scroll works"), Lock.AddCaravan(Owner, { 0, 600, 100 }, true, 1000), 0);
    Lock.AdvanceTo(30000);
    for (int32 Step = 1; Step <= 24; ++Step)
    {
        Lock.Move(Owner, { -Step * 400, FMath::Max(0, 2000 - Step * 200), 100 }, 500, 30000 + Step * 1000);
    }
    Same(*this, TEXT("The owner passes the portal without the empty caravan"), Lock.ChangeZone(Owner, West, 54000),
        ETravelResult::Accepted);
    TestEqual(TEXT("The owner arrives in Huazhou"), Lock.Find(Owner)->Zone, Huazhou);
    return true;
}
}

#endif
