#include "CombatRules.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::CombatSignalTests
{
namespace
{
const FName China(TEXT("China"));
const FName Bow(TEXT("Bow"));
const FName Hengdao(TEXT("Hengdao"));
const FName BowShot(TEXT("BowShot"));
const FName HengdaoCut(TEXT("HengdaoCut"));
const FName HengdaoGuard(TEXT("HengdaoGuard"));
const FName FireBolt(TEXT("FireBolt"));
const FName RoadBandit(TEXT("RoadBandit"));
const FName RoadBanditSlash(TEXT("RoadBanditSlash"));
const FName RoadBanditCleave(TEXT("RoadBanditCleave"));
const FName Ershu(TEXT("Ershu"));
const FName ErshuGlideStrike(TEXT("ErshuGlideStrike"));
const FName Target(TEXT("Target"));

constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

FCharacterProfile NewCharacter(const FName Weapon, const int32 Level = 12)
{
    FCharacterProfile Character = FCharacterProfile::Create(China).GetValue();
    verify(Character.TryEquipWeapon(Weapon));
    Character.Progress.Level = Level;
    verify(Character.TrySetChinaMasteries({ { Weapon, 1 } }, { { FName(TEXT("Fire")), 1 } }));
    return Character;
}

FSpawnZone Zone(const FName Family, const int32 Level, const bool bUnique = false)
{
    FSpawnZone Result;
    Result.Family = Family;
    Result.Level = Level;
    Result.bUnique = bUnique;
    Result.Candidates = { { 200, 0 } };
    return Result;
}

// China content whose ordinary spawns all have one plain tier, plus a harmless training target.
FEncounterContent ContentWith(const int32 ChampionPermille, const int32 GiantPermille = 0, const int32 TargetHealth = 1)
{
    FEncounterContent Content = GetChinaEncounterContent();
    Content.Families.Add({ Target, TargetHealth, 0, 250, 2000, 0, 0, 10 });
    Content.Rates = { ChampionPermille, GiantPermille, 0, 0 };
    return Content;
}

// This share of the family's attacks is its heavy one.
FEncounterContent WithHeavyShare(FEncounterContent Content, const FName FamilyId, const int32 Permille, const int32 Health = 0)
{
    FEnemyFamily& Family = *Content.Families.FindByPredicate([FamilyId](const FEnemyFamily& Entry) { return Entry.Id == FamilyId; });
    Family.Attacks[0].Weight = 1000 - Permille;
    Family.Attacks[1].Weight = Permille;
    Family.Health = Health > 0 ? Health : Family.Health;
    return Content;
}

// Bandits of one plain tier, so sturdy that no fight ends them.
FEncounterContent SturdyBandits(const int32 HeavyPermille)
{
    return WithHeavyShare(ContentWith(1000), RoadBandit, HeavyPermille, 1000000);
}

// Every participant's roll succeeds.
FCombatRules CertainOrbs()
{
    FCombatRules Rules = GetBaseCombatRules();
    Rules.Unleash.OrbChance = 10000;
    Rules.Unleash.ChancePerLevel = 0;
    return Rules;
}

TArray<FCombatEvent> EventsOf(const FCombatEncounter& Fight, const ECombatEventType Type, const int32 SourceId)
{
    return Fight.GetEvents().FilterByPredicate(
        [Type, SourceId](const FCombatEvent& Event) { return Event.Type == Type && Event.SourceId == SourceId; });
}

void Same(FAutomationTestBase& Test, const TCHAR* What, const ECombatResult Actual, const ECombatResult Expected)
{
    Test.TestEqual(What, static_cast<int32>(Actual), static_cast<int32>(Expected));
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWindUpTest, "RoadsOfJade.CombatSignal.WindUp", TestFlags)

bool FWindUpTest::RunTest(const FString& Parameters)
{
    for (const FEnemyFamily& Family : GetChinaEncounterContent().Families)
    {
        const FString Name = Family.Id.ToString();
        const FEnemyAttack& Light = Family.Attacks[0];
        TestTrue(Name + TEXT(" has a light attack that strikes inside the interval"),
            !Light.bHeavy && Light.StrikeMs > 0 && Light.StrikeMs <= Family.AttackIntervalMs && Light.DamagePercent == 100);
        // Fast and weak or slow and strong: the basic damage per second stays in one band.
        const int32 DamagePerSecondTenths = Family.Damage * 10000 / Family.AttackIntervalMs;
        TestTrue(Name + TEXT(" keeps the damage per second band"), DamagePerSecondTenths >= 40 && DamagePerSecondTenths <= 50);
        TestEqual(Name + TEXT(" has its number of attacks"), Family.Attacks.Num(), Family.Id == FName(TEXT("FieldRat")) ? 1 : 2);
        for (int32 Index = 1; Index < Family.Attacks.Num(); ++Index)
        {
            const FEnemyAttack& Heavy = Family.Attacks[Index];
            TestTrue(Name + TEXT(" has a heavy attack with an area"), Heavy.bHeavy && Heavy.Area != EAttackArea::Target);
            // #188: the way out on foot plus half a second, at least one second; 1.5 to 2 times the light damage; 3 s apart.
            const int32 WayCm = Heavy.Area == EAttackArea::Lane ? Heavy.HalfWidthCm : Heavy.LengthCm;
            TestTrue(Name + TEXT(" leaves time to walk out"),
                Heavy.StrikeMs >= FMath::Max(1000, WayCm * 1000 / GetBaseCombatRules().WalkCmPerSecond + 500));
            TestTrue(Name + TEXT(" keeps the heavy damage band"), Heavy.DamagePercent >= 150 && Heavy.DamagePercent <= 200);
            TestTrue(Name + TEXT(" keeps heavy impacts three seconds apart"),
                Heavy.StrikeMs + Family.AttackIntervalMs - Light.StrikeMs >= 3000);
            TestTrue(Name + TEXT(" covers its reach"), Heavy.LengthCm >= Family.AttackRangeCm);
        }
    }

    {
        // A light strike is announced and hits although the target walks away during the wind-up.
        const FEncounterContent Content = WithHeavyShare(ContentWith(0), RoadBandit, 0);
        FCombatEncounter Fight(GetBaseCombatRules(), Content, 1);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        const int32 Bandit = Fight.AddSpawnZone(Zone(RoadBandit, 12))[0];
        Fight.SelectTarget(Player, Bandit, 0);
        Same(*this, TEXT("The cut pulls the bandit"), Fight.StartAbility(Player, HengdaoCut, 0), ECombatResult::Accepted);
        Fight.MoveCombatant(Player, { -1000, 0 }, 1600);
        TestEqual(TEXT("No damage before the strike"), Fight.Find(Player)->Health, 320);
        Fight.AdvanceTo(2000);
        TestTrue(TEXT("The wind-up names the target and the time to the strike"),
            EventsOf(Fight, ECombatEventType::AttackWindUp, Bandit) == TArray<FCombatEvent>{
                { 1500, ECombatEventType::AttackWindUp, Bandit, Player, RoadBanditSlash, 500, ECombatResult::Accepted } });
        TestTrue(TEXT("Walking away does not avoid the strike"),
            EventsOf(Fight, ECombatEventType::Hit, Bandit) == TArray<FCombatEvent>{
                { 2000, ECombatEventType::Hit, Bandit, Player, RoadBanditSlash, 9, ECombatResult::Accepted } });
        TestTrue(TEXT("A light strike has no area"), EventsOf(Fight, ECombatEventType::AreaStruck, Bandit).IsEmpty());
    }
    {
        // Who stays in the area is hit; a guard raised during the wind-up softens the blow.
        const FEncounterContent Content = SturdyBandits(1000);
        FCombatEncounter Fight(GetBaseCombatRules(), Content, 1);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        const int32 Champion = Fight.AddSpawnZone(Zone(RoadBandit, 12))[0];
        Fight.SelectTarget(Player, Champion, 0);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Fight.AdvanceTo(1500);
        TestEqual(TEXT("The heavy attack is announced"), Fight.GetEvents().Last(),
            FCombatEvent{ 1500, ECombatEventType::AttackWindUp, Champion, Player, RoadBanditCleave, 1500, ECombatResult::Accepted });
        Same(*this, TEXT("The wind-up leaves time for a guard"), Fight.StartAbility(Player, HengdaoGuard, 2500), ECombatResult::Accepted);
        Fight.AdvanceTo(9000);
        TArray<TPair<int64, int32>> Hits;
        for (const FCombatEvent& Event : EventsOf(Fight, ECombatEventType::Hit, Champion))
        {
            Hits.Emplace(Event.TimeMs, Event.Amount);
        }
        // The guard covers 2.5 to 8.5 s and takes 30% off.
        const TArray<TPair<int64, int32>> Expected = { { 3000, 12 }, { 6000, 12 }, { 9000, 18 } };
        TestTrue(TEXT("Strike times and damage of three heavy attacks in a row"), Hits == Expected);
        TestTrue(TEXT("The log keeps the intended double damage apart from the guarded damage"),
            Fight.GetContributions().ContainsByPredicate([](const FContribution& Entry)
                { return Entry.Kind == EContributionKind::ThreatTaken && Entry.Intended == 18 && Entry.Actual == 12; }));
    }

    // Ways an announced strike ends without a hit. Each case acts at 1600, inside the first wind-up.
    const FEncounterContent Light = WithHeavyShare(ContentWith(0), RoadBandit, 0);
    const FEncounterContent Heavy = WithHeavyShare(ContentWith(0), RoadBandit, 1000);
    const auto EndOfWindUp = [this, &Light](const FEncounterContent& Content, const TCHAR* What, const ECombatResult Reason,
        TFunctionRef<void(FCombatEncounter&, int32, int32)> Act)
    {
        FCombatEncounter Fight(GetBaseCombatRules(), Content, 1);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        const int32 Bandit = Fight.AddSpawnZone(Zone(RoadBandit, 12))[0];
        Fight.SelectTarget(Player, Bandit, 0);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Fight.AdvanceTo(1600);
        Act(Fight, Player, Bandit);
        Fight.AdvanceTo(&Content == &Light ? 2000 : 3000);
        TestTrue(FString(What) + TEXT(": no hit"), EventsOf(Fight, ECombatEventType::Hit, Bandit).IsEmpty()
            && EventsOf(Fight, ECombatEventType::AreaStruck, Bandit).IsEmpty());
        const TArray<FCombatEvent> Ends = EventsOf(Fight, ECombatEventType::CastInterrupted, Bandit);
        TestTrue(FString(What) + TEXT(": the signal ends with its reason"), Ends.Num() == 1 && Ends[0].Reason == Reason
            && Ends[0].TargetId == Player);
    };
    EndOfWindUp(Light, TEXT("Target gone"), ECombatResult::TargetGone,
        [](FCombatEncounter& Fight, const int32 Player, int32) { Fight.RemoveFromZone(Player, 1600); });
    EndOfWindUp(Light, TEXT("Target hidden"), ECombatResult::TargetHidden,
        [](FCombatEncounter& Fight, const int32 Player, int32) { Fight.SetHidden(Player, true, 1600); });
    EndOfWindUp(Light, TEXT("Target defeated"), ECombatResult::TargetDefeated,
        [](FCombatEncounter& Fight, const int32 Player, int32)
        {
            // Strikes at 1900, between the wind-up and the impact of the bandit.
            const int32 Brute = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 0, -100 }, 1000, 100000, 250, 300 });
            Fight.SelectTarget(Player, Brute, 1600);
            Fight.StartAbility(Player, HengdaoCut, 1600);
        });
    for (const FEncounterContent* Content : { &Light, &Heavy })
    {
        EndOfWindUp(*Content, TEXT("Enemy removed"), ECombatResult::CastCancelled,
            [](FCombatEncounter& Fight, int32, const int32 Bandit) { Fight.RemoveFromZone(Bandit, 1600); });
        EndOfWindUp(*Content, TEXT("Enemy defeated"), ECombatResult::CasterDefeated,
            [](FCombatEncounter& Fight, int32, const int32 Bandit)
            {
                for (int32 Index = 0; Index < 6; ++Index)
                {
                    const int32 Helper = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 10 });
                    Fight.SelectTarget(Helper, Bandit, 1600);
                    Fight.StartAbility(Helper, HengdaoCut, 1600);
                }
            });
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSkillDrawTest, "RoadsOfJade.CombatSignal.SkillDraw", TestFlags)

bool FSkillDrawTest::RunTest(const FString& Parameters)
{
    constexpr int32 AttacksPerFight = 20;
    // Which of the first attacks on a level 60 character that never leaves the area were heavy. A busy client sends commands all the time.
    const auto Draw = [this](const FEncounterContent& Content, const int32 Seed, const bool bBusy = false)
    {
        FCombatEncounter Fight(GetBaseCombatRules(), Content, Seed);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao, 60), FIntPoint::ZeroValue);
        const int32 Champion = Fight.AddSpawnZone(Zone(RoadBandit, 12))[0];
        Fight.SelectTarget(Player, Champion, 0);
        Fight.StartAbility(Player, HengdaoCut, 0);
        for (int64 NowMs = 100; NowMs <= 65000; NowMs += 100)
        {
            if (bBusy)
            {
                Fight.SelectNextEnemy(Player, NowMs);
                Fight.StartAbility(Player, NowMs % 300 == 0 ? FireBolt : HengdaoCut, NowMs);
                Fight.StartAbility(Player, RoadBanditCleave, NowMs);
                Fight.Unleash(Player, NowMs);
                Fight.CancelCast(Player, NowMs);
            }
            Fight.AdvanceTo(NowMs);
        }
        TArray<bool> Skills;
        int64 LastHitMs = 0;
        for (const FCombatEvent& Hit : EventsOf(Fight, ECombatEventType::Hit, Champion))
        {
            const bool bSkill = Hit.AbilityId == RoadBanditCleave;
            if (Hit.TimeMs - LastHitMs != (bSkill ? 3000 : 2000))
            {
                AddError(FString::Printf(TEXT("Strike at %lld breaks the cadence"), Hit.TimeMs));
            }
            LastHitMs = Hit.TimeMs;
            Skills.Add(bSkill);
        }
        TestTrue(TEXT("The fight is long enough"), Skills.Num() >= AttacksPerFight);
        Skills.SetNum(FMath::Min(Skills.Num(), AttacksPerFight));
        return Skills;
    };

    TestFalse(TEXT("Weight 0 is never drawn"), Draw(SturdyBandits(0), 1).Contains(true));
    TestFalse(TEXT("The only weight is always drawn"), Draw(SturdyBandits(1000), 1).Contains(false));

    // The weights as they ship.
    FEncounterContent Content = ContentWith(1000);
    const auto MakeSturdy = [](FEncounterContent& Bandits)
    {
        Bandits.Families.FindByPredicate([](const FEnemyFamily& Entry) { return Entry.Id == RoadBandit; })->Health = 1000000;
    };
    MakeSturdy(Content);
    int32 Drawn = 0;
    int32 InARow = 0;
    TSet<FString> Patterns;
    for (int32 Seed = 1; Seed <= 100; ++Seed)
    {
        const TArray<bool> Skills = Draw(Content, Seed);
        FString Pattern;
        for (int32 Index = 0; Index < Skills.Num(); ++Index)
        {
            Drawn += Skills[Index];
            InARow += Index > 0 && Skills[Index] && Skills[Index - 1];
            Pattern += Skills[Index] ? TEXT('S') : TEXT('-');
        }
        Patterns.Add(Pattern);
    }
    AddInfo(FString::Printf(TEXT("%d skills, %d right after another, %d patterns"), Drawn, InARow, Patterns.Num()));
    // Expected 500 of 2,000 attacks, and 119 of the 1,900 pairs.
    TestTrue(FString::Printf(TEXT("%d of 2,000 attacks were the skill"), Drawn), Drawn >= 400 && Drawn <= 600);
    TestTrue(FString::Printf(TEXT("%d skills came right after another"), InARow), InARow >= 60 && InARow <= 180);
    TestTrue(TEXT("Fights differ"), Patterns.Num() > 90);

    TestTrue(TEXT("The same seed draws the same skills"), Draw(Content, 7) == Draw(Content, 7));
    for (int32 Seed = 1; Seed <= 10; ++Seed)
    {
        TestTrue(TEXT("Nothing a client sends changes the draw"), Draw(Content, Seed) == Draw(Content, Seed, true));
        // Owner decision 87: the species alone decides, so Normal, Giant and Party fight like a Champion.
        for (const FSpawnRates& Rates : { FSpawnRates{ 0, 0, 0, 0 }, FSpawnRates{ 0, 1000, 0, 0 }, FSpawnRates{ 0, 0, 1000, 1000 } })
        {
            FEncounterContent Other = Content;
            Other.Rates = Rates;
            TestTrue(TEXT("The tier changes no attack"), Draw(Content, Seed) == Draw(Other, Seed));
        }
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHeavyAreaTest, "RoadsOfJade.CombatSignal.HeavyArea", TestFlags)

bool FHeavyAreaTest::RunTest(const FString& Parameters)
{
    // The enemy stands at 200, 0 and the player at 0, 0. The first wind-up runs from 1500 to 3000.
    struct FDuel
    {
        FDuel(const FEncounterContent& Content, const FName Family, const int32 Level = 12)
            : Fight(GetBaseCombatRules(), Content, 1)
        {
            Player = Fight.AddPlayer(NewCharacter(Hengdao, Level), FIntPoint::ZeroValue);
            Enemy = Fight.AddSpawnZone(Zone(Family, 12, Family == Ershu))[0];
            Fight.SelectTarget(Player, Enemy, 0);
            Fight.StartAbility(Player, HengdaoCut, 0);
        }
        // Targets of the hits at the impact at 3000; a hit at any other time counts as 0.
        TArray<int32> Hits()
        {
            Fight.AdvanceTo(3000);
            TArray<int32> Ids;
            for (const FCombatEvent& Event : EventsOf(Fight, ECombatEventType::Hit, Enemy))
            {
                Ids.Add(Event.TimeMs == 3000 ? Event.TargetId : 0);
            }
            return Ids;
        }
        FCombatEncounter Fight;
        int32 Player = 0;
        int32 Enemy = 0;
    };
    const FEncounterContent Cleaves = WithHeavyShare(ContentWith(0), RoadBandit, 1000);
    const FEncounterContent Glides = WithHeavyShare(ContentWith(0), Ershu, 1000);

    // The edge of both areas, reached in the last moment before the impact.
    const struct { const FEncounterContent& Content; FName Family; FIntPoint To; bool bHit; } Edges[] = {
        { Cleaves, RoadBandit, { -100, 0 }, true }, { Cleaves, RoadBandit, { -101, 0 }, false },
        { Cleaves, RoadBandit, { 200, 300 }, true }, { Cleaves, RoadBandit, { 200, -301 }, false },
        // Within 3 m along both axes, but not of the circle.
        { Cleaves, RoadBandit, { -50, 250 }, false },
        // The lane runs from the enemy through the player's place, 6 m long and 1 m to each side.
        { Glides, Ershu, { 0, 100 }, true }, { Glides, Ershu, { 0, 101 }, false }, { Glides, Ershu, { 0, -101 }, false },
        { Glides, Ershu, { -400, 0 }, true }, { Glides, Ershu, { -401, 0 }, false },
        { Glides, Ershu, { 200, 0 }, true }, { Glides, Ershu, { 201, 0 }, false },
    };
    for (const auto& Edge : Edges)
    {
        FDuel Duel(Edge.Content, Edge.Family);
        Duel.Fight.MoveCombatant(Duel.Player, Edge.To, 2999);
        TestEqual(FString::Printf(TEXT("%s at %s"), *Edge.Family.ToString(), *Edge.To.ToString()), Duel.Hits().Num(), Edge.bHit ? 1 : 0);
        const TArray<FCombatEvent> Impacts = EventsOf(Duel.Fight, ECombatEventType::AreaStruck, Duel.Enemy);
        TestTrue(TEXT("The impact is logged either way"), Impacts == TArray<FCombatEvent>{ { 3000, ECombatEventType::AreaStruck, Duel.Enemy,
            Duel.Player, Edge.Family == Ershu ? ErshuGlideStrike : RoadBanditCleave, Edge.bHit ? 1 : 0, ECombatResult::Accepted } });
        TestTrue(TEXT("Evading is no interruption"), EventsOf(Duel.Fight, ECombatEventType::CastInterrupted, Duel.Enemy).IsEmpty());
    }

    {
        FDuel Duel(Cleaves, RoadBandit);
        Duel.Fight.MoveCombatant(Duel.Player, { -1000, 0 }, 3000);
        TestEqual(TEXT("A step at the impact is too late"), Duel.Hits().Num(), 1);
    }

    // The lane points at the target's place when the wind-up starts, in any direction.
    const struct { FIntPoint To; bool bHit; } Across[] = { { { 200, 200 }, true }, { { 300, 500 }, true }, { { 301, 500 }, false } };
    for (const auto& Edge : Across)
    {
        FDuel Duel(Glides, Ershu);
        Duel.Fight.MoveCombatant(Duel.Player, { 200, 200 }, 1400);
        Duel.Fight.MoveCombatant(Duel.Player, Edge.To, 2999);
        TestEqual(FString::Printf(TEXT("A lane along Y at %s"), *Edge.To.ToString()), Duel.Hits().Num(), Edge.bHit ? 1 : 0);
    }
    {
        // The Ershu first runs after its target; the lane starts where it stops.
        FDuel Duel(Glides, Ershu);
        Duel.Fight.MoveCombatant(Duel.Player, { -600, 0 }, 1400);
        TestEqual(TEXT("The glide after a chase hits who stands still"), Duel.Hits().Num(), 1);
        TestEqual(TEXT("From where the Ershu stopped"), Duel.Fight.Find(Duel.Enemy)->AreaFromCm, FIntPoint(-352, 0));
    }
    {
        FDuel Duel(Cleaves, RoadBandit);
        Duel.Fight.MoveCombatant(Duel.Enemy, { 2000, 0 }, 1600);
        TestEqual(TEXT("The area does not follow a moved enemy"), Duel.Hits().Num(), 1);
    }

    // The area stays where it was locked, for everyone: the target leaves, another player walks in.
    for (const FName Family : { RoadBandit, Ershu })
    {
        FDuel Duel(Family == Ershu ? Glides : Cleaves, Family);
        const int32 Late = Duel.Fight.AddPlayer(NewCharacter(Bow), { 0, 2000 });
        Duel.Fight.MoveCombatant(Duel.Player, { 200, 700 }, 1600);
        Duel.Fight.MoveCombatant(Late, { 0, 0 }, 2999);
        TestTrue(TEXT("Only who walked in is hit"), Duel.Hits() == TArray<int32>{ Late });
        TestEqual(TEXT("With double damage"), Duel.Fight.GetEvents().Last().Amount, Family == Ershu ? 20 : 18);
    }

    // A lost target does not stop the blow for the others in the area.
    const auto LosesTarget = [&](const TCHAR* What, TFunctionRef<void(FDuel&)> Lose)
    {
        FDuel Duel(Cleaves, RoadBandit);
        const int32 Other = Duel.Fight.AddPlayer(NewCharacter(Bow), { 0, 50 });
        Lose(Duel);
        TestTrue(FString(What) + TEXT(": only the other is hit"), Duel.Hits() == TArray<int32>{ Other });
        TestEqual(FString(What) + TEXT(": one impact"), EventsOf(Duel.Fight, ECombatEventType::AreaStruck, Duel.Enemy).Num(), 1);
    };
    LosesTarget(TEXT("Target gone"), [](FDuel& Duel) { Duel.Fight.RemoveFromZone(Duel.Player, 1600); });
    LosesTarget(TEXT("Target hidden"), [](FDuel& Duel) { Duel.Fight.SetHidden(Duel.Player, true, 1600); });
    LosesTarget(TEXT("Target defeated"), [this](FDuel& Duel)
    {
        const int32 Brute = Duel.Fight.AddNonPlayer({ ECombatantKind::Enemy, { 0, -100 }, 1000, 100000, 250, 1000 });
        Duel.Fight.SelectTarget(Duel.Player, Brute, 1000);
        Duel.Fight.StartAbility(Duel.Player, HengdaoCut, 1000);
        Duel.Fight.AdvanceTo(2500);
        TestTrue(TEXT("The target fell before the impact"), Duel.Fight.Find(Duel.Player)->IsDefeated());
    });

    // Two areas over each other: both players stand in both and are hit by both.
    {
        FDuel Duel(Cleaves, RoadBandit);
        FSpawnZone Second = Zone(RoadBandit, 12);
        Second.Candidates = { { 0, 200 } };
        const int32 Other = Duel.Fight.AddPlayer(NewCharacter(Hengdao), { 0, 10 });
        const int32 Bandit = Duel.Fight.AddSpawnZone(Second)[0];
        Duel.Fight.SelectTarget(Other, Bandit, 0);
        Duel.Fight.StartAbility(Other, HengdaoCut, 0);
        Duel.Fight.AdvanceTo(3000);
        TestEqual(TEXT("Both blows count for the first"), Duel.Fight.Find(Duel.Player)->Health, 320 - 36);
        TestEqual(TEXT("and for the second"), Duel.Fight.Find(Other)->Health, 320 - 36);
    }

    // A lane also has a direction when the target stands on the enemy's own spot.
    {
        FDuel Duel(Glides, Ershu);
        Duel.Fight.MoveCombatant(Duel.Player, { 200, 0 }, 1400);
        TestEqual(TEXT("It hits on the spot"), Duel.Hits().Num(), 1);
        TestEqual(TEXT("and points along X"), Duel.Fight.Find(Duel.Enemy)->AreaToCm, FIntPoint(800, 0));
    }

    // Without a heavy attack of its species not even a Giant has one.
    {
        const FEncounterContent Giants = ContentWith(0, 1000);
        FCombatEncounter Fight(GetBaseCombatRules(), Giants, 1);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao, 60), FIntPoint::ZeroValue);
        const int32 Giant = Fight.AddSpawnZone(Zone(FName(TEXT("FieldRat")), 12))[0];
        Fight.SelectTarget(Player, Giant, 0);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Fight.AdvanceTo(60000);
        TestTrue(TEXT("Only light bites"), Fight.Find(Giant)->Tier == EEncounterTier::Giant && EventsOf(Fight, ECombatEventType::Hit, Giant).Num() > 30
            && EventsOf(Fight, ECombatEventType::AreaStruck, Giant).IsEmpty());
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FUnleashOrbsTest, "RoadsOfJade.CombatSignal.Orbs", TestFlags)

bool FUnleashOrbsTest::RunTest(const FString& Parameters)
{
    // The measured chance over 2,000 kills of level 1 enemies: 8%, 3% at 25 levels above, the 0.25% minimum at 79.
    const struct { int32 Level; int32 Min; int32 Max; } Cases[] = { { 1, 120, 200 }, { 6, 120, 200 }, { 26, 35, 90 }, { 80, 1, 15 } };
    for (const auto& Case : Cases)
    {
        FCombatRules Rules = GetBaseCombatRules();
        Rules.GlobalCooldownMs = 0;
        Rules.MaxFocus = MAX_int32;
        FCombatEncounter Fight(Rules, GetChinaEncounterContent(), 5);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao, Case.Level), FIntPoint::ZeroValue);
        int32 Gained = 0;
        for (int32 Kill = 0; Kill < 2000; ++Kill)
        {
            Fight.SetOrbs(Player, 0);
            Fight.SelectTarget(Player, Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 1 }), 0);
            Fight.StartAbility(Player, HengdaoCut, 0);
            Gained += Fight.Find(Player)->Orbs;
        }
        TestTrue(FString::Printf(TEXT("Level %d gained %d orbs from 2,000 kills"), Case.Level, Gained),
            Gained >= Case.Min && Gained <= Case.Max);
    }
    {
        // 20% times five is certain for a Giant.
        FCombatRules Rules = GetBaseCombatRules();
        Rules.Unleash.OrbChance = 2000;
        const FEncounterContent Content = ContentWith(0, 1000);
        for (int32 Seed = 1; Seed <= 10; ++Seed)
        {
            FCombatEncounter Fight(Rules, Content, Seed);
            const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
            const int32 Giant = Fight.AddSpawnZone(Zone(Target, 12))[0];
            Fight.SelectTarget(Player, Giant, 0);
            Fight.StartAbility(Player, HengdaoCut, 0);
            Fight.StartAbility(Player, HengdaoCut, 1000);
            TestTrue(TEXT("The Giant falls"), Fight.Find(Giant)->IsDefeated());
            TestEqual(TEXT("A Giant's chance is five times as high"), Fight.Find(Player)->Orbs, 1);
            TestEqual(TEXT("The orb flies from the enemy to the player"), EventsOf(Fight, ECombatEventType::OrbGained, Giant).Num(), 1);
            Fight.GrantKillRewards(Giant, 1);
            TestEqual(TEXT("A repeated kill report adds no orb"), Fight.Find(Player)->Orbs, 1);
        }
    }
    {
        // Two fighters above 10% of the hate roll for themselves whoever lands the last hit; a single cut of twelve is
        // too little.
        const FCombatRules Rules = CertainOrbs();
        const FEncounterContent Content = ContentWith(0, 0, 168);
        FCombatEncounter Fight(Rules, Content, 1);
        const int32 A = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
        const int32 B = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 50 });
        const int32 Grazer = Fight.AddPlayer(NewCharacter(Hengdao), { 0, -50 });
        const int32 Full = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 20 });
        const int32 Enemy = Fight.AddSpawnZone(Zone(Target, 12))[0];
        TestTrue(TEXT("The bar of one fighter is full, that of another partly"), Fight.SetOrbs(Full, 5) && Fight.SetOrbs(B, 3));
        for (const int32 Member : { A, B, Grazer, Full })
        {
            Fight.SelectTarget(Member, Enemy, 0);
        }
        Fight.StartAbility(Grazer, HengdaoCut, 0);
        int64 AtMs = 0;
        for (; AtMs < 30000 && !Fight.Find(Enemy)->IsDefeated(); AtMs += 1000)
        {
            Fight.StartAbility(A, HengdaoCut, AtMs);
            Fight.StartAbility(B, HengdaoCut, AtMs);
            Fight.StartAbility(Full, HengdaoCut, AtMs);
        }
        TestEqual(TEXT("The enemy falls"), Fight.GetKills().Num(), 1);
        TestEqual(TEXT("The first fighter gets an orb"), Fight.Find(A)->Orbs, 1);
        TestEqual(TEXT("The second fighter gets one more"), Fight.Find(B)->Orbs, 4);
        TestEqual(TEXT("Below 10% of the hate there is none"), Fight.Find(Grazer)->Orbs, 0);
        TestEqual(TEXT("A full bar stays full"), Fight.Find(Full)->Orbs, 5);
    }
    {
        // Half of the hate each, but one fighter falls or leaves before the kill.
        const FCombatRules Rules = CertainOrbs();
        for (const bool bFalls : { true, false })
        {
            FCombatEncounter Fight(Rules, GetChinaEncounterContent(), 1);
            const int32 Absent = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
            const int32 Stays = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 50 });
            const int32 Enemy = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 200, 0 }, 24, bFalls ? 100000 : 0, 250, 1000 });
            Fight.SelectTarget(Absent, Enemy, 0);
            Fight.SelectTarget(Stays, Enemy, 0);
            Fight.StartAbility(Absent, HengdaoCut, 0);
            Fight.AdvanceTo(1500);
            if (!bFalls)
            {
                Fight.RemoveFromZone(Absent, 1500);
            }
            TestTrue(TEXT("One fighter is out"), Fight.Find(Absent)->IsDefeated() == bFalls && Fight.Find(Absent)->bGone != bFalls);
            Fight.StartAbility(Stays, HengdaoCut, 1500);
            TestTrue(TEXT("The enemy falls to the other"), Fight.Find(Enemy)->IsDefeated());
            TestEqual(TEXT("No orb for a defeated or absent fighter"), Fight.Find(Absent)->Orbs, 0);
            TestEqual(TEXT("An orb for the one who stays"), Fight.Find(Stays)->Orbs, 1);
        }
    }
    {
        // A Unique fills the bar of everyone with at least 1% of its health in damage or support.
        const FCombatRules Rules = GetBaseCombatRules();
        FEncounterContent Content = ContentWith(0);
        Content.Families.FindByPredicate([](const FEnemyFamily& Family) { return Family.Id == Ershu; })->Health = 400;
        FCombatEncounter Fight(Rules, Content, 1);
        const int32 Fighter = Fight.AddPlayer(NewCharacter(Hengdao, 40), { 0, 0 });
        const int32 Healer = Fight.AddPlayer(NewCharacter(Bow), { -500, 0 });
        const int32 Visitor = Fight.AddPlayer(NewCharacter(Bow), { -500, 50 });
        const int32 Protector = Fight.AddPlayer(NewCharacter(Bow), { -500, 100 });
        Fight.SetOrbs(Protector, 2);
        const int32 Unique = Fight.AddSpawnZone(Zone(Ershu, 1, true))[0];
        Fight.SelectTarget(Fighter, Unique, 0);
        for (int64 AtMs = 0; AtMs < 120000 && !Fight.Find(Unique)->IsDefeated(); AtMs += 1000)
        {
            Fight.StartAbility(Fighter, HengdaoCut, AtMs);
            if (AtMs == 3000)
            {
                Same(*this, TEXT("Four points of healing"), Fight.RecordSupport({ TEXT("fixture-heal"),
                    EContributionKind::Healing, Healer, Fighter, Unique, 4 }, AtMs), ECombatResult::Accepted);
                Same(*this, TEXT("Four points of protection"), Fight.RecordSupport({ TEXT("fixture-shield"),
                    EContributionKind::ShieldConsumed, Protector, Fighter, Unique, 4 }, AtMs), ECombatResult::Accepted);
                Same(*this, TEXT("Three points of healing"), Fight.RecordSupport({ TEXT("fixture-visit"),
                    EContributionKind::Healing, Visitor, Fighter, Unique, 3 }, AtMs), ECombatResult::Accepted);
            }
        }
        TestEqual(TEXT("The Unique falls"), Fight.GetKills().Num(), 1);
        TestEqual(TEXT("The fighter's bar is full"), Fight.Find(Fighter)->Orbs, 5);
        TestEqual(TEXT("Exactly 1% is enough"), Fight.Find(Healer)->Orbs, 5);
        TestEqual(TEXT("Protection counts as healing does, and fills a partly full bar"), Fight.Find(Protector)->Orbs, 5);
        TestEqual(TEXT("Less than 1% gives nothing"), Fight.Find(Visitor)->Orbs, 0);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FUnleashTest, "RoadsOfJade.CombatSignal.Unleash", TestFlags)

bool FUnleashTest::RunTest(const FString& Parameters)
{
    {
        const FCombatRules Rules = CertainOrbs();
        FCombatEncounter Fight(Rules, GetChinaEncounterContent(), 1);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        // A light hit every second, without a wind-up.
        const int32 Enemy = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 200, 0 }, 100000, 5, 250, 1000 });
        Fight.SelectTarget(Player, Enemy, 0);

        // Commands the server refuses.
        TestFalse(TEXT("More orbs than the bar holds are refused"), Fight.SetOrbs(Player, 6));
        TestFalse(TEXT("A negative count is refused"), Fight.SetOrbs(Player, -1));
        TestFalse(TEXT("Enemies have no orbs"), Fight.SetOrbs(Enemy, 5));
        TestTrue(TEXT("The server loads four orbs"), Fight.SetOrbs(Player, 4));
        Same(*this, TEXT("Four orbs are not enough"), Fight.Unleash(Player, 0), ECombatResult::NotEnoughOrbs);
        TestTrue(TEXT("The server loads five orbs"), Fight.SetOrbs(Player, 5));
        Same(*this, TEXT("An enemy cannot unleash"), Fight.Unleash(Enemy, 0), ECombatResult::UnknownCaster);
        Same(*this, TEXT("An unknown character cannot unleash"), Fight.Unleash(99, 0), ECombatResult::UnknownCaster);
        Same(*this, TEXT("The player sits down"), Fight.Sit(Player, 0), ECombatResult::Accepted);
        Same(*this, TEXT("No unleashing while seated"), Fight.Unleash(Player, 1500), ECombatResult::Seated);
        Fight.Stand(Player, 1500);
        Same(*this, TEXT("No unleashing while standing up"), Fight.Unleash(Player, 2999), ECombatResult::Seated);

        // The channel survives hits and movement, blocks abilities and spends nothing yet.
        Same(*this, TEXT("The cut pulls the enemy"), Fight.StartAbility(Player, HengdaoCut, 9000), ECombatResult::Accepted);
        TestEqual(TEXT("A normal cut"), Fight.GetEvents().Last().Amount, 12);
        Same(*this, TEXT("Tab starts the channel"), Fight.Unleash(Player, 10000), ECombatResult::Accepted);
        Same(*this, TEXT("A second press is refused"), Fight.Unleash(Player, 10100), ECombatResult::AlreadyUnleashed);
        Same(*this, TEXT("An ability waits for the end of the channel"), Fight.StartAbility(Player, HengdaoCut, 10200), ECombatResult::Accepted);
        TestEqual(TEXT("Queued"), Fight.Find(Player)->QueuedAbility, HengdaoCut);
        Fight.CancelCast(Player, 10200);
        Same(*this, TEXT("No sitting during the channel"), Fight.Sit(Player, 10200), ECombatResult::AlreadyCasting);
        Same(*this, TEXT("The channel is no cast to cancel"), Fight.CancelCast(Player, 10200), ECombatResult::NotCasting);
        Fight.MoveCombatant(Player, { 50, 0 }, 10500);
        Fight.AdvanceTo(11499);
        TestTrue(TEXT("The enemy hit during the channel"), EventsOf(Fight, ECombatEventType::Hit, Enemy).Num() >= 2);
        TestEqual(TEXT("The orbs are still there"), Fight.Find(Player)->Orbs, 5);
        TestEqual(TEXT("Normal speed during the channel"), Fight.GetMoveSpeedPercent(Player), 100);

        // Transformed for 60 s: double damage and speed, no new orbs, no second activation.
        Fight.AdvanceTo(11500);
        TestTrue(TEXT("The transformation is announced once"), EventsOf(Fight, ECombatEventType::Unleashed, Player) == TArray<FCombatEvent>{
            { 11500, ECombatEventType::Unleashed, Player, Player, NAME_None, 60000, ECombatResult::Accepted } });
        TestEqual(TEXT("The orbs are spent"), Fight.Find(Player)->Orbs, 0);
        TestEqual(TEXT("Double speed"), Fight.GetMoveSpeedPercent(Player), 200);
        Same(*this, TEXT("A cut while unleashed"), Fight.StartAbility(Player, HengdaoCut, 12000), ECombatResult::Accepted);
        TestEqual(TEXT("Double weapon damage"), Fight.GetEvents().Last().Amount, 24);
        Same(*this, TEXT("No second activation"), Fight.Unleash(Player, 12000), ECombatResult::AlreadyUnleashed);
        Fight.StartAbility(Player, FireBolt, 13000);
        Fight.AdvanceTo(14000);
        TestTrue(TEXT("Double spell damage"), Fight.GetEvents().ContainsByPredicate([](const FCombatEvent& Event)
            { return Event.Type == ECombatEventType::Hit && Event.AbilityId == FireBolt && Event.Amount == 48; }));
        const int32 Weak = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 1 });
        Fight.SelectTarget(Player, Weak, 15000);
        Fight.StartAbility(Player, HengdaoCut, 15000);
        TestTrue(TEXT("A kill while unleashed"), Fight.Find(Weak)->IsDefeated());
        TestEqual(TEXT("It gives no orb"), Fight.Find(Player)->Orbs, 0);
        Fight.RemoveFromZone(Enemy, 16000);

        Fight.AdvanceTo(71499);
        TestEqual(TEXT("Still unleashed just before the end"), Fight.GetMoveSpeedPercent(Player), 200);
        Fight.AdvanceTo(71500);
        TestEqual(TEXT("The end is announced"), Fight.GetEvents().Last().Type, ECombatEventType::UnleashEnded);
        TestEqual(TEXT("Normal speed again"), Fight.GetMoveSpeedPercent(Player), 100);
        const int32 Next = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 12 });
        Fight.SelectTarget(Player, Next, 72000);
        Fight.StartAbility(Player, HengdaoCut, 72000);
        TestTrue(TEXT("Normal damage again"), Fight.GetEvents().ContainsByPredicate([Next](const FCombatEvent& Event)
            { return Event.Type == ECombatEventType::Hit && Event.TargetId == Next && Event.Amount == 12; }));
        TestEqual(TEXT("Kills fill the bar again"), Fight.Find(Player)->Orbs, 1);
    }
    {
        // A running cast comes first.
        FCombatEncounter Fight;
        const int32 Player = Fight.AddPlayer(NewCharacter(Bow), FIntPoint::ZeroValue);
        Fight.SelectTarget(Player, Fight.AddNonPlayer({ ECombatantKind::Enemy, { 500, 0 }, 1000 }), 0);
        Fight.SetOrbs(Player, 5);
        Fight.StartAbility(Player, BowShot, 0);
        Same(*this, TEXT("No unleashing during a cast"), Fight.Unleash(Player, 500), ECombatResult::AlreadyCasting);
        // Leaving the zone breaks the channel and keeps the orbs.
        Same(*this, TEXT("After the cast"), Fight.Unleash(Player, 1500), ECombatResult::Accepted);
        Fight.RemoveFromZone(Player, 2000);
        Fight.AdvanceTo(5000);
        TestTrue(TEXT("No transformation after leaving"), EventsOf(Fight, ECombatEventType::Unleashed, Player).IsEmpty());
        TestEqual(TEXT("Leaving keeps the orbs"), Fight.Find(Player)->Orbs, 5);
        Same(*this, TEXT("An absent character cannot unleash"), Fight.Unleash(Player, 5000), ECombatResult::UnknownCaster);
    }
    {
        // Death during the channel: no transformation, the orbs stay. Death while unleashed ends it.
        for (const int64 KillMs : { int64{ 1400 }, int64{ 3000 } })
        {
            FCombatEncounter Fight;
            const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
            const int32 Enemy = Fight.AddNonPlayer(
                { ECombatantKind::Enemy, { 200, 0 }, 100000, 100000, 250, static_cast<int32>(KillMs) });
            Fight.SetOrbs(Player, 5);
            Fight.SelectTarget(Player, Enemy, 0);
            Fight.StartAbility(Player, HengdaoCut, 0);
            Same(*this, TEXT("The channel starts"), Fight.Unleash(Player, 0), ECombatResult::Accepted);
            Fight.AdvanceTo(5000);
            const bool bDuringChannel = KillMs < 1500;
            TestTrue(TEXT("The player falls"), Fight.Find(Player)->IsDefeated());
            TestEqual(TEXT("Transformations"), EventsOf(Fight, ECombatEventType::Unleashed, Player).Num(), bDuringChannel ? 0 : 1);
            TestEqual(TEXT("Orbs after death"), Fight.Find(Player)->Orbs, bDuringChannel ? 5 : 0);
            const TArray<FCombatEvent> Ends = EventsOf(Fight, ECombatEventType::UnleashEnded, Player);
            TestTrue(TEXT("Death ends it once"), Ends.Num() == 1 && Ends[0].TimeMs == KillMs && Ends[0].Reason == ECombatResult::CasterDefeated);
            TestEqual(TEXT("No speed for the dead"), Fight.GetMoveSpeedPercent(Player), 100);
            Same(*this, TEXT("The dead cannot unleash"), Fight.Unleash(Player, 5000), ECombatResult::CasterDefeated);
        }
    }
    return true;
}
}

#endif
