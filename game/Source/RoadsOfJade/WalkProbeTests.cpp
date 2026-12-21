#include "WalkProbe.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "CombatRules.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"
#include "RegionTravel.h"
#include "Tests/AutomationCommon.h"

namespace RoadsOfJade::WalkProbeTests
{
namespace
{
constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

// A synthetic kink: a 6 m wide arm along X, a second arm leaving it to the east and rising by RiseCm. The second
// arm starts at GapCm from the first and StepCm above it, so 0 and 0 join them at a seam whose corner lies on the
// first arm's edge. Each arm lists one triangle in each winding.
FString KinkJson(const int32 GapCm, const TCHAR* Routes, const int32 StepCm = 0, const int32 RiseCm = 200)
{
    return FString::Printf(TEXT(R"({"vertices":[[0,-300,0],[2300,-300,0],[2300,300,0],[0,300,0],[1700,%d,%d],[2300,%d,%d],[2300,2000,%d],[1700,2000,%d]],)"
        R"("triangles":[[0,1,2],[0,3,2],[4,5,6],[4,7,6]],"routes":[%s]})"), 300 + GapCm, StepCm, 300 + GapCm, StepCm, StepCm + RiseCm, StepCm + RiseCm, Routes);
}

const TCHAR* const BothWays = TEXT(R"({"id":"A-B","points":[[200,0],[2000,0],[2000,1800]]},{"id":"B-A","points":[[2000,1800],[2000,0],[200,0]]})");

// Walks one route of a plan in a world of its own, at 60 steps per second.
FWalkResult Walk(FAutomationTestBase& Test, const FString& Json, const int32 RouteIndex)
{
    FWalkPlan Plan;
    FString Error;
    FWalkResult Result;
    Result.End = EWalkEnd::TimedOut;
    FTestWorldWrapper World;
    if (!Test.TestTrue(TEXT("The plan is read"), ParseWalkPlan(Json, Plan, Error)) || !World.CreateTestWorld(EWorldType::Game)
        || !World.BeginPlayInTestWorld())
    {
        World.ForwardErrorMessages(&Test);
        return Result;
    }
    SpawnWalkGround(*World.GetTestWorld(), Plan);
    AWalkProbeWalker* Walker = World.GetTestWorld()->SpawnActor<AWalkProbeWalker>();
    Walker->StartRoute(Plan.Routes[RouteIndex].Points);
    for (int32 Step = 0; Step < 60 * 60 && Walker->IsWalking(); ++Step)
    {
        World.TickTestWorld(1.0f / 60.0f);
    }
    Test.TestFalse(TEXT("The walk ends"), Walker->IsWalking());
    return Walker->GetResult();
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWalkProbePlanTest, "RoadsOfJade.WalkProbe.Plan", TestFlags)

bool FWalkProbePlanTest::RunTest(const FString& Parameters)
{
    FWalkPlan Plan;
    FString Error;
    TestTrue(TEXT("A plan is read"), ParseWalkPlan(KinkJson(0, BothWays), Plan, Error));
    TestEqual(TEXT("with its corners"), Plan.Vertices.Num(), 8);
    TestEqual(TEXT("its ground"), Plan.Triangles.Num(), 4);
    TestEqual(TEXT("and both routes"), Plan.Routes.Num(), 2);
    TestEqual(TEXT("The rise is kept"), Plan.Vertices[6].Z, 200.0);
    TestEqual(TEXT("Routes keep their order"), Plan.Routes[1].Id, FString(TEXT("B-A")));

    const auto Refused = [this](const TCHAR* What, const TCHAR* Json)
    {
        FWalkPlan Bad;
        FString Reason;
        TestFalse(What, ParseWalkPlan(Json, Bad, Reason));
        TestFalse(*FString::Printf(TEXT("%s names a reason"), What), Reason.IsEmpty());
    };
    Refused(TEXT("Text that is no plan"), TEXT("ground"));
    Refused(TEXT("A plan without routes"), TEXT(R"({"vertices":[[0,0,0],[1,0,0],[0,1,0]],"triangles":[[0,1,2]]})"));
    Refused(TEXT("A plan without ground"), TEXT(R"({"vertices":[[0,0,0]],"triangles":[],"routes":[]})"));
    Refused(TEXT("A corner without height"), TEXT(R"({"vertices":[[0,0],[1,0,0],[0,1,0]],"triangles":[[0,1,2]],"routes":[]})"));
    Refused(TEXT("A triangle beyond the corners"), TEXT(R"({"vertices":[[0,0,0],[1,0,0],[0,1,0]],"triangles":[[0,1,3]],"routes":[]})"));
    Refused(TEXT("A triangle far beyond the corners"), TEXT(R"({"vertices":[[0,0,0],[1,0,0],[0,1,0]],"triangles":[[0,1,1e12]],"routes":[]})"));
    Refused(TEXT("A triangle with half a corner"), TEXT(R"({"vertices":[[0,0,0],[1,0,0],[0,1,0]],"triangles":[[0,1,1.5]],"routes":[]})"));
    Refused(TEXT("A triangle that is a line"), TEXT(R"({"vertices":[[0,0,0],[1,0,0],[0,1,0]],"triangles":[[0,1,1]],"routes":[]})"));
    Refused(TEXT("A route of one point"),
        TEXT(R"({"vertices":[[0,0,0],[1,0,0],[0,1,0]],"triangles":[[0,1,2]],"routes":[{"id":"A","points":[[0,0]]}]})"));
    Refused(TEXT("A route without a name"),
        TEXT(R"({"vertices":[[0,0,0],[1,0,0],[0,1,0]],"triangles":[[0,1,2]],"routes":[{"points":[[0,0],[1,1]]}]})"));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWalkProbeKinkTest, "RoadsOfJade.WalkProbe.Kink", TestFlags)

bool FWalkProbeKinkTest::RunTest(const FString& Parameters)
{
    const int32 Speed = GetBaseCombatRules().WalkCmPerSecond;
    // The measuring tool of the region rules on the same points, without a road bonus.
    const FRouteMeasure Planned = MeasureRoute(FTravelMap(), NAME_None, { { 200, 0, 0 }, { 2000, 0, 0 }, { 2000, 1800, 0 } }, Speed);
    for (int32 Route = 0; Route < 2; ++Route)
    {
        const FWalkResult Result = Walk(*this, KinkJson(0, BothWays), Route);
        const TCHAR* Way = Route == 0 ? TEXT("up") : TEXT("down");
        TestEqual(*FString::Printf(TEXT("The way %s arrives over the seam"), Way), ToString(Result.End), ToString(EWalkEnd::Arrived));
        TestEqual(*FString::Printf(TEXT("The way %s is as long as planned"), Way), Result.RouteCm, static_cast<double>(Planned.LengthCm), 1.0);
        // The figure rounds the corner and needs a moment to reach its speed.
        TestEqual(*FString::Printf(TEXT("The way %s is walked as measured"), Way), Result.WalkedCm, Result.RouteCm, 0.05 * Result.RouteCm);
        TestEqual(*FString::Printf(TEXT("The way %s takes the measured time"), Way), Result.Seconds, Planned.TravelMs / 1000.0, 0.1 * Planned.TravelMs / 1000.0);
        TestEqual(*FString::Printf(TEXT("The way %s ends at the right height"), Way), Result.StoppedCm.Z, Route == 0 ? 176.5 : 0.0, 5.0);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWalkProbeGapTest, "RoadsOfJade.WalkProbe.Gap", TestFlags)

bool FWalkProbeGapTest::RunTest(const FString& Parameters)
{
    // Two metres of ground are missing between the arms.
    const FWalkResult Fall = Walk(*this, KinkJson(200, BothWays), 0);
    TestEqual(TEXT("A gap on the way is found"), ToString(Fall.End), ToString(EWalkEnd::LeftGround));
    TestEqual(TEXT("at the edge of the first arm, across"), Fall.StoppedCm.X, 2000.0, 60.0);
    TestTrue(TEXT("and along"), Fall.StoppedCm.Y > 200.0 && Fall.StoppedCm.Y < 400.0);
    TestEqual(TEXT("at the height of the ground"), Fall.StoppedCm.Z, 0.0, 5.0);

    const FWalkResult Nowhere = Walk(*this, KinkJson(0, TEXT(R"({"id":"Off","points":[[-500,0],[200,0]]})")), 0);
    TestEqual(TEXT("A start beside the ground is refused"), ToString(Nowhere.End), ToString(EWalkEnd::LeftGround));
    TestEqual(TEXT("without a step"), Nowhere.WalkedCm, 0.0);
    TestEqual(TEXT("and names the start"), Nowhere.StoppedCm.X, -500.0);

    const FWalkResult Edge = Walk(*this, KinkJson(0, TEXT(R"({"id":"Out","points":[[200,0],[200,900]]})")), 0);
    TestEqual(TEXT("A route over the edge is found"), ToString(Edge.End), ToString(EWalkEnd::LeftGround));
    TestTrue(TEXT("near the edge"), Edge.StoppedCm.Y > 250.0 && Edge.StoppedCm.Y < 400.0);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWalkProbeStepTest, "RoadsOfJade.WalkProbe.Step", TestFlags)

bool FWalkProbeStepTest::RunTest(const FString& Parameters)
{
    // The second arm lies lower or higher than the first, with nothing between them.
    TestEqual(TEXT("A step of 30 cm down is walked"), ToString(Walk(*this, KinkJson(0, BothWays, -30), 0).End), ToString(EWalkEnd::Arrived));
    TestEqual(TEXT("and up again"), ToString(Walk(*this, KinkJson(0, BothWays, -30), 1).End), ToString(EWalkEnd::Arrived));
    // 48 cm is the height the plans of two road posts differ by at one end.
    const FWalkResult Drop = Walk(*this, KinkJson(0, BothWays, -48), 0);
    TestEqual(TEXT("A drop of 48 cm leaves the ground, though the engine's character would slide down it"), ToString(Drop.End), ToString(EWalkEnd::LeftGround));
    TestEqual(TEXT("at the height of the upper arm"), Drop.StoppedCm.Z, 0.0, 5.0);
    TestTrue(TEXT("and at its edge"), Drop.StoppedCm.Y > 250.0 && Drop.StoppedCm.Y <= 300.0);
    TestEqual(TEXT("A drop of 44 cm is a step"), ToString(Walk(*this, KinkJson(0, BothWays, -44), 0).End), ToString(EWalkEnd::Arrived));
    // The second arm falls away at 63 degrees: no step is higher than 17 cm, but nobody walks down that.
    const FWalkResult Slide = Walk(*this, KinkJson(0, BothWays, 0, -3400), 0);
    TestEqual(TEXT("A slope too steep to walk leaves the ground"), ToString(Slide.End), ToString(EWalkEnd::LeftGround));
    TestTrue(TEXT("at its top"), Slide.StoppedCm.Y > 250.0 && Slide.StoppedCm.Y < 450.0 && Slide.StoppedCm.Z > -300.0);
    const FWalkResult Short = Walk(*this, KinkJson(0, TEXT(R"({"id":"Short","points":[[2000,0],[2000,420]]})"), 0, -3400), 0);
    TestEqual(TEXT("A route that ends just down that slope is not reached in the air"), ToString(Short.End), ToString(EWalkEnd::LeftGround));
    const FWalkResult Wall = Walk(*this, KinkJson(0, BothWays, 60), 0);
    TestEqual(TEXT("An edge of 60 cm stops the figure"), ToString(Wall.End), ToString(EWalkEnd::TimedOut));
    TestTrue(TEXT("in front of it"), Wall.StoppedCm.Y < 300.0 && Wall.StoppedCm.Z < 5.0);
    return true;
}
}

#endif
