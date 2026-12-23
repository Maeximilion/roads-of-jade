#include "ReadabilityLog.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::ReadabilityLogTests
{
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FReadabilityLogTest, "RoadsOfJade.Readability.Counts",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FReadabilityLogTest::RunTest(const FString& Parameters)
{
    const FName Bandit(TEXT("RoadBandit"));
    const FName Cut(TEXT("HengdaoCut"));
    FEncounterContent Content = GetChinaEncounterContent();
    Content.Rates = { 0, 0, 0, 0 };
    FEnemyFamily& Family = *Content.Families.FindByPredicate([Bandit](const FEnemyFamily& Entry) { return Entry.Id == Bandit; });
    Family.Health = 100000;
    const auto NewPlayer = [](FCombatEncounter& Fight, const FIntPoint At)
    {
        FCharacterProfile Character = FCharacterProfile::Create(FName(TEXT("China"))).GetValue();
        verify(Character.TryEquipWeapon(FName(TEXT("Hengdao"))));
        Character.Progress.Level = 12;
        return Fight.AddPlayer(Character, At);
    };
    // One heavy attack from 1500 to 3000 on a player 2 m away; Act runs inside its wind-up.
    FReadabilityLog Log;
    // They stay alive, as a new fight in the arena never takes the place of the one before in memory.
    TArray<TUniquePtr<FCombatEncounter>> Fights;
    const auto Heavy = [&](TFunctionRef<void(FCombatEncounter&, int32)> Act, const int32 LightWeight = 0)
    {
        Family.Attacks[0].Weight = LightWeight;
        Family.Attacks[1].Weight = LightWeight > 0 ? 0 : 1;
        FCombatEncounter& Fight = *Fights.Add_GetRef(MakeUnique<FCombatEncounter>(GetBaseCombatRules(), Content, 1));
        const int32 Player = NewPlayer(Fight, FIntPoint::ZeroValue);
        FSpawnZone Zone;
        Zone.Family = Bandit;
        Zone.Level = 12;
        Zone.Candidates = { { 200, 0 } };
        Fight.SelectTarget(Player, Fight.AddSpawnZone(Zone)[0], 0);
        Fight.StartAbility(Player, Cut, 0);
        Fight.AdvanceTo(1600);
        Act(Fight, Player);
        Fight.AdvanceTo(3000);
        // Every event is read once, however often the arena asks.
        Log.Read(Fight, Player);
        Log.Read(Fight, Player);
    };
    const auto Counts = [&](const TCHAR* What, const int32 Evaded, const int32 Hit)
    {
        TestTrue(FString::Printf(TEXT("%s: %d and %d"), What, Log.GetEvaded(), Log.GetHit()), Log.GetEvaded() == Evaded && Log.GetHit() == Hit);
    };
    Heavy([](FCombatEncounter&, int32) {});
    Counts(TEXT("Stayed"), 0, 1);
    TestEqual(TEXT("Its row"), Log.TakeRows(), TEXT("3000;heavy;RoadBanditCleave;hit;1500;;\n"));
    TestEqual(TEXT("Rows are taken once"), Log.TakeRows(), TEXT(""));
    Heavy([](FCombatEncounter& Fight, const int32 Player) { Fight.MoveCombatant(Player, { -1000, 0 }, 2000); });
    Counts(TEXT("Walked out, in another fight"), 1, 1);
    TestEqual(TEXT("Its row"), Log.TakeRows(), TEXT("3000;heavy;RoadBanditCleave;evaded;1500;;\n"));
    Heavy([&NewPlayer](FCombatEncounter& Fight, const int32 Player)
    {
        NewPlayer(Fight, { 0, 50 });
        Fight.MoveCombatant(Player, { -1000, 0 }, 2000);
    });
    Counts(TEXT("Another player's hit is not mine"), 2, 1);
    Log.TakeRows();
    // Read while it winds up, a row tells when the player set off and when it was out: back inside starts that anew.
    FReadabilityLog Timed;
    Swap(Log, Timed);
    Heavy([&Log](FCombatEncounter& Fight, const int32 Player)
    {
        Log.Read(Fight, Player);
        for (const TPair<int64, int32>& Step : { TPair<int64, int32>(1900, 10), TPair<int64, int32>(2000, -500), TPair<int64, int32>(2100, 0), TPair<int64, int32>(2300, -1000), TPair<int64, int32>(2500, -1100) })
        {
            Fight.MoveCombatant(Player, { Step.Value, 0 }, Step.Key);
            Log.Read(Fight, Player);
        }
    });
    TestEqual(TEXT("Sign, first step, out for good"), Log.TakeRows(), TEXT("3000;heavy;RoadBanditCleave;evaded;1500;400;800\n"));
    Heavy([&Log](FCombatEncounter& Fight, const int32 Player)
    {
        Log.Read(Fight, Player);
        Fight.MoveCombatant(Player, { -1000, 0 }, 2999);
    });
    TestEqual(TEXT("Out between the last read and the impact"), Log.TakeRows(), TEXT("3000;heavy;RoadBanditCleave;evaded;1500;1500;1500\n"));
    Heavy([&Log](FCombatEncounter& Fight, const int32 Player)
    {
        Log.Read(Fight, Player);
        Fight.MoveCombatant(Player, { -500, 0 }, 2000);
        Log.Read(Fight, Player);
        Fight.MoveCombatant(Player, { 0, 0 }, 2500);
        Log.Read(Fight, Player);
    });
    TestEqual(TEXT("Out and in again"), Log.TakeRows(), TEXT("3000;heavy;RoadBanditCleave;hit;1500;500;500\n"));
    Swap(Log, Timed);
    Heavy([](FCombatEncounter& Fight, const int32 Player) { Fight.SetHidden(Player, true, 2000); });
    Heavy([](FCombatEncounter& Fight, const int32 Player) { Fight.RemoveFromZone(Player, 2000); });
    Counts(TEXT("Hidden or gone is not walking out"), 2, 1);
    Heavy([](FCombatEncounter& Fight, const int32 Player)
    {
        Fight.MoveCombatant(Player, { -1000, 0 }, 2000);
        Fight.SetHidden(Player, true, 3000);
    });
    Counts(TEXT("Hidden only after the impact, read later"), 3, 1);
    Heavy([](FCombatEncounter&, int32) {}, 1);
    Counts(TEXT("A light attack does not count"), 3, 1);

    TestEqual(TEXT("No response yet"), Log.GetResponse(0.5), 0.0);
    for (int32 Value = 20; Value >= 1; --Value)
    {
        Log.AddResponse(Value);
    }
    TestEqual(TEXT("Median"), Log.GetResponse(0.5), 10.0);
    TestEqual(TEXT("95% within"), Log.GetResponse(0.95), 19.0);
    TestEqual(TEXT("Summary"), Log.GetSummary(),
        TEXT("heavy attacks: 3 of 4 walked out of; key to picture: 20 presses, median 10.0 ms, 95% within 19.0 ms"));

    // A trial: one attack of practice, then ten that count. Eight are enough, seven are not.
    const auto Stay = [](FCombatEncounter&, int32) {};
    const auto Leave = [](FCombatEncounter& Fight, const int32 Player) { Fight.MoveCombatant(Player, { -1000, 0 }, 2000); };
    for (const int32 Left : { 8, 7 })
    {
        Log = FReadabilityLog();
        Log.StartTrial(1, 10);
        Log.AddResponse(500.0);
        Heavy(Stay);
        Counts(TEXT("Practice does not count"), 0, 0);
        TestEqual(TEXT("but leaves its row"), Log.TakeRows(), TEXT("3000;practice;RoadBanditCleave;hit;1500;;\n"));
        Log.AddResponse(20.0);
        for (int32 Attack = 0; Attack < 10; ++Attack)
        {
            TestTrue(TEXT("Not finished"), !Log.IsTrialOver() && Log.GetSummary().EndsWith(TEXT("; trial not finished")));
            Attack < Left ? Heavy(Leave) : Heavy(Stay);
        }
        TestTrue(TEXT("Over"), Log.IsTrialOver());
        Heavy(Stay);
        Log.AddResponse(500.0);
        Counts(TEXT("Nothing counts after the end"), Left, 10 - Left);
        TestTrue(TEXT("Its result"), Log.GetSummary().EndsWith(Left == 8 ? TEXT("; trial passed") : TEXT("; trial not passed")));
        TestTrue(TEXT("Only the counted part is timed"), Log.GetSummary().Contains(TEXT(" 1 presses, median 20.0 ms")));
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOwnHitQuestionTest, "RoadsOfJade.Readability.OwnHits",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FOwnHitQuestionTest::RunTest(const FString& Parameters)
{
    const FName Cut(TEXT("HengdaoCut"));
    FCharacterProfile Character = FCharacterProfile::Create(FName(TEXT("China"))).GetValue();
    verify(Character.TryEquipWeapon(FName(TEXT("Hengdao"))));
    // Plays until all questions are asked; Answer gets whether the hit was the player's own and says yes, no or nothing.
    const auto Play = [&](TFunctionRef<TOptional<bool>(bool)> Answer, FReadabilityLog& Log)
    {
        FCombatEncounter Fight;
        const int32 Self = Fight.AddPlayer(Character, { 0, 0 });
        const int32 Other = Fight.AddPlayer(Character, { 500, 0 });
        Fight.SelectTarget(Self, Fight.AddNonPlayer({ ECombatantKind::Enemy, { 0, 100 }, 1000000 }), 0);
        Fight.SelectTarget(Other, Fight.AddNonPlayer({ ECombatantKind::Enemy, { 500, 100 }, 1000000 }), 0);
        int32 Asked = 0;
        int64 LastMs = -10000;
        for (int64 Now = 20; Now < 400000; Now += 20)
        {
            Fight.AdvanceTo(Now);
            // The other one strikes 0.3 s and 2 s after the player.
            Now % 5000 == 1000 ? Fight.StartAbility(Self, Cut, Now) : ECombatResult::Accepted;
            Now % 5000 == 3000 || Now % 10000 == 1300 ? Fight.StartAbility(Other, Cut, Now) : ECombatResult::Accepted;
            const bool bWas = Log.IsAsking();
            Log.Read(Fight, Self);
            if (!bWas && Log.IsAsking())
            {
                ++Asked;
                TestTrue(TEXT("At the moment of the hit it is about"), Log.IsAskedOwn() ? Now % 5000 == 1000 : Now % 5000 == 3000);
                TestTrue(TEXT("Not one after the other"), Now - LastMs >= 6000);
                LastMs = Now;
                if (const TOptional<bool> Said = Answer(Log.IsAskedOwn()))
                {
                    Log.AnswerOwnHit(*Said);
                }
            }
        }
        return Asked;
    };
    FReadabilityLog Right;
    Right.StartOwnHits(10, 7);
    TestEqual(TEXT("Ten questions"), Play([](const bool bOwn) { return TOptional<bool>(bOwn); }, Right), 10);
    TestEqual(TEXT("All right"), Right.GetToldApart(), 10);
    TArray<FString> Rows;
    Right.TakeRows().ParseIntoArrayLines(Rows);
    TestEqual(TEXT("Half of them the player's own"), Rows.FilterByPredicate([](const FString& Row) { return Row.Contains(TEXT(";ownhit;own;right;0")); }).Num(), 5);
    TestTrue(TEXT("The summary"), Right.GetSummary().Contains(TEXT("own hits told apart: 10 of 10")));

    // Whoever always says yes gets half of them right, and silence counts as not recognised.
    FReadabilityLog Yes;
    Yes.StartOwnHits(10, 7);
    Play([](bool) { return TOptional<bool>(true); }, Yes);
    TestEqual(TEXT("Always yes"), Yes.GetToldApart(), 5);
    FReadabilityLog Silent;
    Silent.StartOwnHits(4, 7);
    Play([](bool) { return TOptional<bool>(); }, Silent);
    TestTrue(TEXT("Silence"), Silent.GetToldApart() == 0 && Silent.TakeRows().Contains(TEXT(";none;4000")) && !Silent.IsAsking());
    // The clock of the next fight starts at zero, so a question late in the one before must not hold back the next.
    FReadabilityLog Again;
    Again.StartOwnHits(200, 7);
    const int32 First = Play([](const bool bOwn) { return TOptional<bool>(bOwn); }, Again);
    const FCombatEncounter Between;
    Again.Read(Between, 1);
    const int32 Second = Play([](const bool bOwn) { return TOptional<bool>(bOwn); }, Again);
    TestTrue(TEXT("Asked in the next fight as in the first"), First >= 10 && Second >= First / 2);
    // Two hits in one picture, that of the other one first: a question about it would have two right answers.
    FReadabilityLog Both;
    Both.StartOwnHits(10, 7);
    FCombatEncounter Close;
    const int32 Self = Close.AddPlayer(Character, { 0, 0 });
    const int32 Other = Close.AddPlayer(Character, { 500, 0 });
    Close.SelectTarget(Self, Close.AddNonPlayer({ ECombatantKind::Enemy, { 0, 100 }, 1000000 }), 0);
    Close.SelectTarget(Other, Close.AddNonPlayer({ ECombatantKind::Enemy, { 500, 100 }, 1000000 }), 0);
    bool bAskedOther = false;
    for (int64 Now = 10000; Now < 200000; Now += 10000)
    {
        Close.AdvanceTo(Now);
        TestTrue(TEXT("Both strike"), Close.StartAbility(Other, Cut, Now) == ECombatResult::Accepted && Close.StartAbility(Self, Cut, Now) == ECombatResult::Accepted);
        Both.Read(Close, Self);
        bAskedOther |= Both.IsAsking() && !Both.IsAskedOwn();
        Both.AnswerOwnHit(true);
    }
    TestFalse(TEXT("Not asked about the other one's hit beside an own one"), bAskedOther);
    // A trial with practice left asks nothing.
    FReadabilityLog Practice;
    Practice.StartTrial(1, 1);
    Practice.StartOwnHits(2, 7);
    TestEqual(TEXT("Nothing during the practice"), Play([](const bool bOwn) { return TOptional<bool>(bOwn); }, Practice), 0);
    TestFalse(TEXT("and the trial waits for the questions"), Practice.IsTrialOver());
    return true;
}
}

#endif
