#include "CombatArena.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaOpponentTest, "RoadsOfJade.CombatArena.OpponentSelected",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FArenaOpponentTest::RunTest(const FString& Parameters)
{
    using namespace RoadsOfJade;
    FCombatEncounter Fight;
    const int32 Player = Fight.AddPlayer(FCharacterProfile::Create(FName(TEXT("China"))).GetValue(), FIntPoint::ZeroValue);
    const int32 First = SpawnArenaOpponent(Fight, Player, 0);
    TestTrue(TEXT("The first opponent is the target"), First > 0 && Fight.Find(Player)->TargetId == First);

    // The player walked far beyond the 40 m of the target cycle before the replacement appears.
    Fight.MoveCombatant(Player, { -10000, 0 }, 1000);
    const int32 Second = SpawnArenaOpponent(Fight, Player, 2000);
    TestNotEqual(TEXT("A replacement is a new enemy"), Second, First);
    TestTrue(TEXT("The cycle does not reach it"), Fight.SelectNextEnemy(Player, 2000) == ECombatResult::NoTarget);
    TestTrue(TEXT("The replacement is the target all the same"), Fight.Find(Player)->TargetId == Second);
    return true;
}

#endif
