#include "ArenaOthers.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "CombatArena.h"
#include "Misc/AutomationTest.h"

namespace RoadsOfJade::ArenaOthersTests
{
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaOthersTest, "RoadsOfJade.CombatArena.OtherPlayers",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FArenaOthersTest::RunTest(const FString& Parameters)
{
    FCharacterProfile Character = FCharacterProfile::Create(FName(TEXT("China"))).GetValue();
    verify(Character.TryEquipWeapon(FName(TEXT("Hengdao"))));
    Character.Progress.Level = 12;
    verify(Character.TrySetChinaMasteries({ { FName(TEXT("Hengdao")), 1 } }, { { FName(TEXT("Fire")), 1 } }));

    // The same scripted fight against the Ershu, alone and among nine others.
    struct FResult
    {
        TArray<FCombatEvent> Own;
        int32 Kills = 0;
        int32 Orbs = 0;
    };
    const auto Run = [&](const int32 Count, FArenaOthers& Others, FCombatEncounter& Fight)
    {
        const int32 Player = Fight.AddPlayer(Character, FIntPoint::ZeroValue);
        const int32 Foe = SpawnArenaOpponent(Fight, Player, 0);
        Others.Join(Fight, Character, Count, 0);
        Fight.SetAutoAttack(Player, true, 0);
        Fight.StartAttack(Player, 0);
        for (int64 NowMs = 0; NowMs <= 30000; NowMs += 50)
        {
            Others.Play(Fight, NowMs);
            Fight.AdvanceTo(NowMs);
        }
        FResult Result;
        for (const FCombatEvent& Event : Fight.GetEvents())
        {
            if (Event.SourceId == Player || Event.SourceId == Foe || Event.TargetId == Player || Event.TargetId == Foe)
            {
                Result.Own.Add(Event);
            }
        }
        Result.Kills = Fight.GetKills().Num();
        Result.Orbs = Fight.Find(Player)->Orbs;
        return Result;
    };
    FArenaOthers None;
    FArenaOthers Nine;
    FCombatEncounter Alone(GetBaseCombatRules(), GetChinaEncounterContent(), 1);
    FCombatEncounter Crowd(GetBaseCombatRules(), GetChinaEncounterContent(), 1);
    const FResult Before = Run(0, None, Alone);
    const FResult After = Run(20, Nine, Crowd);
    TestEqual(TEXT("None is none"), None.Get().Num(), 0);
    TestEqual(TEXT("Never more than nine"), Nine.Get().Num(), FArenaOthers::Most);
    TestTrue(TEXT("The own fight has something to compare"), Before.Own.Num() > 10);
    TestTrue(TEXT("The own fight is the same among them"), After.Own == Before.Own && After.Kills == Before.Kills && After.Orbs == Before.Orbs);
    for (const FArenaOthers::FOther& Other : Nine.Get())
    {
        int32 Hits = 0;
        int32 Unleashings = 0;
        TSet<FName> Struck;
        for (const FCombatEvent& Event : Crowd.GetEvents())
        {
            if (Event.SourceId == Other.PlayerId)
            {
                Hits += Event.Type == ECombatEventType::Hit;
                Unleashings += Event.Type == ECombatEventType::Unleashed;
                if (Event.Type == ECombatEventType::Hit)
                {
                    Struck.Add(Event.AbilityId);
                }
            }
        }
        TestTrue(TEXT("Each one strikes in several ways and unleashes"), Hits > 10 && Struck.Num() >= 3 && Unleashings == 1);
        TestTrue(TEXT("Its target stands and never strikes back"), !Crowd.Find(Other.TargetId)->IsDefeated()
            && Crowd.Find(Other.PlayerId)->Health == Crowd.Find(Other.PlayerId)->MaxHealth);
        TestTrue(TEXT("It gains nothing"), Crowd.Find(Other.PlayerId)->Orbs == 0);
    }
    return true;
}
}

#endif
