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
        for (int64 NowMs = 0; NowMs <= 75000; NowMs += 50)
        {
            Others.Play(Fight, NowMs);
            Fight.AdvanceTo(NowMs);
            for (const FKillRecord& Kill : Fight.GetKills())
            {
                if (!Kill.bRewardsDecided)
                {
                    Fight.GrantKillRewards(Kill.EnemyId, Kill.Life);
                }
            }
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
    TestTrue(TEXT("Nobody else gains from it"), !Alone.GetExperienceGrants().IsEmpty()
        && Crowd.GetExperienceGrants().Num() == Alone.GetExperienceGrants().Num() && Crowd.GetDrops().Num() == Alone.GetDrops().Num());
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
        TestTrue(TEXT("Each one strikes in several ways and unleashes again"), Hits > 10 && Struck.Num() >= 3 && Unleashings == 2);
        TestTrue(TEXT("Its target stands and never strikes back"), !Crowd.Find(Other.TargetId)->IsDefeated()
            && Crowd.Find(Other.PlayerId)->Health == Crowd.Find(Other.PlayerId)->MaxHealth);
    }

    // A single one gets its next command while it still channels; that must not cost it the unleashing.
    FArenaOthers Single;
    FCombatEncounter Duo(GetBaseCombatRules(), GetChinaEncounterContent(), 1);
    Run(1, Single, Duo);
    TestEqual(TEXT("One alone unleashes twice as well"), Duo.GetEvents().FilterByPredicate([&](const FCombatEvent& Event)
        { return Event.Type == ECombatEventType::Unleashed && Event.SourceId == Single.Get()[0].PlayerId; }).Num(), 2);

    // A heavy attack that crosses their row passes them by.
    FEncounterContent Heavy = GetChinaEncounterContent();
    Heavy.Families.FindByPredicate([](const FEnemyFamily& Family) { return Family.Id == TEXT("Ershu"); })->Attacks[0].Weight = 0;
    FCombatEncounter Row(GetBaseCombatRules(), Heavy, 1);
    const int32 Player = Row.AddPlayer(Character, FIntPoint::ZeroValue);
    SpawnArenaOpponent(Row, Player, 0);
    FArenaOthers One;
    One.Join(Row, Character, 1, 0);
    const int32 Other = One.Get()[0].PlayerId;
    Row.MoveCombatant(Player, Row.Find(Other)->PositionCm, 0);
    Row.SetAutoAttack(Player, true, 0);
    Row.StartAttack(Player, 0);
    Row.AdvanceTo(20000);
    TestTrue(TEXT("The player beside it is hit, the stand-in is not"), Row.Find(Player)->Health < Row.Find(Player)->MaxHealth
        && Row.Find(Other)->Health == Row.Find(Other)->MaxHealth);
    return true;
}
}

#endif
