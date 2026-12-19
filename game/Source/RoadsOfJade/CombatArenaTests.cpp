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
    TestTrue(TEXT("The Ershu is a Unique"), Fight.Find(Second)->Tier == EEncounterTier::Unique);
    const int32 Bandit = SpawnArenaOpponent(Fight, Player, 3000, TEXT("RoadBandit"));
    TestTrue(TEXT("Another family is an ordinary enemy"), Bandit > 0 && Fight.Find(Bandit)->Family == FName(TEXT("RoadBandit")) && Fight.Find(Bandit)->Tier != EEncounterTier::Unique);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaCameraTest, "RoadsOfJade.CombatArena.CameraDistance",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FArenaCameraTest::RunTest(const FString& Parameters)
{
    ACombatArenaPawn* Pawn = NewObject<ACombatArenaPawn>();
    const float Start = Pawn->GetCameraCm();
    Pawn->Zoom(1);
    TestTrue(TEXT("Wheel up comes closer"), Pawn->GetCameraCm() < Start);
    Pawn->Zoom(-1);
    TestEqual(TEXT("Wheel down goes back"), Pawn->GetCameraCm(), Start, 0.1f);
    Pawn->Zoom(1000);
    TestEqual(TEXT("It stops at the nearest distance"), Pawn->GetCameraCm(), 300.0f);
    Pawn->Zoom(-1000);
    TestEqual(TEXT("and at the farthest"), Pawn->GetCameraCm(), 1600.0f);
    return true;
}

#endif
