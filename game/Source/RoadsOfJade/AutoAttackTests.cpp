#include "CombatRules.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::AutoAttackTests
{
namespace
{
const FName Bow(TEXT("Bow"));
const FName Hengdao(TEXT("Hengdao"));
const FName Cut(TEXT("HengdaoCut"));
const FName Slash(TEXT("RisingSlash"));
const FName Guard(TEXT("HengdaoGuard"));
const FName FireBolt(TEXT("FireBolt"));
const FName Basic(TEXT("HengdaoBasic"));

constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

// A level 12 fighter within reach of one harmless, sturdy enemy that is already selected.
struct FDuel
{
    explicit FDuel(const bool bAutoAttack = true, const FName Weapon = Hengdao, const int32 EnemyHealth = 10000, const FIntPoint EnemyCm = { 200, 0 })
    {
        FCharacterProfile Character = FCharacterProfile::Create(FName(TEXT("China"))).GetValue();
        verify(Character.TryEquipWeapon(Weapon));
        Character.Progress.Level = 12;
        verify(Character.TrySetChinaMasteries({ { Weapon, 1 } }, { { FName(TEXT("Fire")), 1 } }));
        Player = Fight.AddPlayer(Character, FIntPoint::ZeroValue);
        Enemy = Fight.AddNonPlayer({ ECombatantKind::Enemy, EnemyCm, EnemyHealth });
        Fight.SelectTarget(Player, Enemy, 0);
        Fight.SetAutoAttack(Player, bAutoAttack, 0);
    }

    // Times of the player's hits with one ability.
    TArray<int64> Hits(const FName AbilityId) const
    {
        TArray<int64> Times;
        for (const FCombatEvent& Event : Fight.GetEvents())
        {
            if (Event.Type == ECombatEventType::Hit && Event.SourceId == Player && Event.AbilityId == AbilityId)
            {
                Times.Add(Event.TimeMs);
            }
        }
        return Times;
    }

    bool IsAttacking() const { return Fight.Find(Player)->AttackTargetId != 0; }

    // The reason of the last end, if the attack is over.
    TOptional<ECombatResult> End() const
    {
        const int32 Last = Fight.GetEvents().FindLastByPredicate([](const FCombatEvent& Event) { return Event.Type == ECombatEventType::AttackEnded; });
        return IsAttacking() || Last == INDEX_NONE ? TOptional<ECombatResult>() : Fight.GetEvents()[Last].Reason;
    }

    FCombatEncounter Fight;
    int32 Player = 0;
    int32 Enemy = 0;
};

void Same(FAutomationTestBase& Test, const TCHAR* What, const ECombatResult Actual, const ECombatResult Expected)
{
    Test.TestEqual(What, static_cast<int32>(Actual), static_cast<int32>(Expected));
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAttackCadenceTest, "RoadsOfJade.AutoAttack.Cadence", TestFlags)

bool FAttackCadenceTest::RunTest(const FString& Parameters)
{
    {
        FDuel Duel;
        Same(*this, TEXT("Start"), Duel.Fight.StartAttack(Duel.Player, 100), ECombatResult::Accepted);
        Duel.Fight.AdvanceTo(5000);
        TestTrue(TEXT("The first swing at once, then one per interval"), Duel.Hits(Basic) == TArray<int64>{ 100, 1300, 2500, 3700, 4900 });
        TestEqual(TEXT("Each swing takes the basic damage"), Duel.Fight.Find(Duel.Enemy)->Health, 10000 - 5 * 8);
        TestEqual(TEXT("Swings cost no focus"), Duel.Fight.Find(Duel.Player)->Focus, 100);

        // Stopping and starting again never swings faster.
        for (int64 NowMs = 5000; NowMs < 7600; NowMs += 100)
        {
            Duel.Fight.CancelCast(Duel.Player, NowMs);
            Duel.Fight.StartAttack(Duel.Player, NowMs);
        }
        Duel.Fight.AdvanceTo(7600);
        TestTrue(TEXT("Restarts keep the interval"), Duel.Hits(Basic) == TArray<int64>{ 100, 1300, 2500, 3700, 4900, 6100, 7300 });
    }
    {
        FDuel Duel(true, Bow, 10000, { 2500, 0 });
        Duel.Fight.StartAttack(Duel.Player, 0);
        Duel.Fight.AdvanceTo(4000);
        TestEqual(TEXT("The bow reaches far at its own pace"), Duel.Hits(FName(TEXT("BowBasic"))).Num(), 3);
    }
    {
        // A hidden target gives no direction away: the attack waits and goes on.
        FDuel Duel;
        Duel.Fight.StartAttack(Duel.Player, 0);
        Duel.Fight.MoveCombatant(Duel.Enemy, { 2000, 0 }, 1000);
        Duel.Fight.SetHidden(Duel.Enemy, true, 1000);
        Duel.Fight.AdvanceTo(6000);
        TestEqual(TEXT("No step towards a hidden target"), Duel.Fight.Find(Duel.Player)->PositionCm, FIntPoint::ZeroValue);
        TestTrue(TEXT("Waits out of reach"), Duel.IsAttacking() && Duel.Hits(Basic) == TArray<int64>{ 0 });
        Duel.Fight.MoveCombatant(Duel.Enemy, { 200, 0 }, 6050);
        Duel.Fight.SetHidden(Duel.Enemy, false, 6050);
        Duel.Fight.AdvanceTo(6200);
        TestTrue(TEXT("Swings once the target is back"), Duel.Hits(Basic).Num() == 2 && Duel.Hits(Basic)[1] <= 6150);
    }
    {
        // Buffs and the unleashing count for swings as for weapon abilities.
        FDuel Duel;
        Duel.Fight.SetOrbs(Duel.Player, 5);
        Duel.Fight.Unleash(Duel.Player, 0);
        Same(*this, TEXT("No start during the channel"), Duel.Fight.StartAttack(Duel.Player, 1000), ECombatResult::AlreadyCasting);
        Duel.Fight.StartAttack(Duel.Player, 1500);
        TestEqual(TEXT("Unleashed swings hit twice as hard"), Duel.Fight.Find(Duel.Enemy)->Health, 10000 - 16);
    }
    {
        FDuel Duel;
        Duel.Fight.SetOrbs(Duel.Player, 5);
        Duel.Fight.StartAttack(Duel.Player, 0);
        Duel.Fight.Unleash(Duel.Player, 1000);
        Duel.Fight.AdvanceTo(2600);
        TestTrue(TEXT("The channel holds a running attack back until its end"), Duel.Hits(Basic) == TArray<int64>{ 0, 2500 });
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAttackFollowTest, "RoadsOfJade.AutoAttack.Follows", TestFlags)

bool FAttackFollowTest::RunTest(const FString& Parameters)
{
    // The target runs 20 m off one second into the attack; the next swing is due at 1.2 s.
    const auto Chase = [](FDuel& Duel)
    {
        Duel.Fight.StartAttack(Duel.Player, 0);
        Duel.Fight.MoveCombatant(Duel.Enemy, { 2000, 0 }, 1000);
    };
    const auto X = [](const FDuel& Duel) { return Duel.Fight.Find(Duel.Player)->PositionCm.X; };
    {
        FDuel Duel;
        Chase(Duel);
        Duel.Fight.AdvanceTo(2450);
        TestEqual(TEXT("Walks at 5 m/s in steps of 0.1 s"), X(Duel), 650);
        // Asking again and again changes neither the pace nor the attack.
        for (int64 NowMs = 2450; NowMs < 4800; NowMs += 10)
        {
            Same(*this, TEXT("A second start is refused on the way"), Duel.Fight.StartAttack(Duel.Player, NowMs), ECombatResult::AlreadyAttacking);
        }
        Duel.Fight.AdvanceTo(6000);
        TestTrue(TEXT("Strikes as soon as it is in reach"), Duel.Hits(Basic) == TArray<int64>{ 0, 4600, 5800 });
        TestEqual(TEXT("and stops there"), X(Duel), 1700);
    }
    {
        FDuel Duel;
        Chase(Duel);
        for (int64 NowMs = 1200; NowMs < 2450; NowMs += 10)
        {
            Duel.Fight.CancelCast(Duel.Player, NowMs);
            Duel.Fight.StartAttack(Duel.Player, NowMs);
        }
        TestEqual(TEXT("Stopping and starting again walks no faster"), X(Duel), 650);
    }
    {
        FDuel Duel;
        Duel.Fight.SetOrbs(Duel.Player, 5);
        Duel.Fight.Unleash(Duel.Player, 0);
        Duel.Fight.StartAttack(Duel.Player, 1500);
        Duel.Fight.MoveCombatant(Duel.Enemy, { 2000, 0 }, 2000);
        Duel.Fight.AdvanceTo(6000);
        TestTrue(TEXT("Twice as fast while unleashed"), Duel.Hits(Basic) == TArray<int64>{ 1500, 4400, 5600 });
    }
    const auto StopsBy = [&](const TCHAR* What, TFunctionRef<void(FDuel&)> Act)
    {
        FDuel Duel;
        Chase(Duel);
        Duel.Fight.AdvanceTo(2450);
        Act(Duel);
        const int32 Stopped = X(Duel);
        Duel.Fight.AdvanceTo(10000);
        TestTrue(FString(What) + TEXT(" stops the walk"), X(Duel) == Stopped && !Duel.IsAttacking() && Duel.Hits(Basic).Num() == 1);
    };
    StopsBy(TEXT("A step of the player"), [](FDuel& Duel) { Duel.Fight.MoveCombatant(Duel.Player, { 400, 0 }, 2500); });
    StopsBy(TEXT("Sitting"), [](FDuel& Duel) { Duel.Fight.Sit(Duel.Player, 2500); });
    StopsBy(TEXT("Cancelling"), [](FDuel& Duel) { Duel.Fight.CancelCast(Duel.Player, 2500); });
    StopsBy(TEXT("A buff"), [](FDuel& Duel) { Duel.Fight.StartAbility(Duel.Player, Guard, 2500); });
    StopsBy(TEXT("Switching the option off"), [](FDuel& Duel) { Duel.Fight.SetAutoAttack(Duel.Player, false, 2500); });
    StopsBy(TEXT("The target leaving"), [](FDuel& Duel) { Duel.Fight.RemoveFromZone(Duel.Enemy, 2450); });
    {
        // Struck down on the way by a second enemy that a first swing angered.
        FDuel Duel;
        const int32 Killer = Duel.Fight.AddNonPlayer({ ECombatantKind::Enemy, { 0, 100 }, 10000, 100000, 5000, 2000 });
        Duel.Fight.SelectTarget(Duel.Player, Killer, 0);
        Duel.Fight.StartAttack(Duel.Player, 0);
        Duel.Fight.SelectTarget(Duel.Player, Duel.Enemy, 100);
        Duel.Fight.StartAttack(Duel.Player, 100);
        Duel.Fight.MoveCombatant(Duel.Enemy, { 2000, 0 }, 1000);
        Duel.Fight.AdvanceTo(2000);
        const int32 Fell = X(Duel);
        Duel.Fight.AdvanceTo(10000);
        TestTrue(TEXT("The own death stops the walk"), Duel.Fight.Find(Duel.Player)->IsDefeated() && Fell > 0 && X(Duel) == Fell && !Duel.IsAttacking());
    }
    {
        FDuel Duel(false);
        Duel.Fight.StartAttack(Duel.Player, 0);
        Duel.Fight.StartAttack(Duel.Player, 500);
        Duel.Fight.MoveCombatant(Duel.Enemy, { 2000, 0 }, 1000);
        Duel.Fight.AdvanceTo(6000);
        TestEqual(TEXT("Without auto attack nobody walks by itself"), X(Duel), 0);
    }
    {
        FDuel Duel(true, Hengdao, 10000, { 900, 0 });
        Same(*this, TEXT("A start out of reach"), Duel.Fight.StartAttack(Duel.Player, 0), ECombatResult::Accepted);
        Duel.Fight.AdvanceTo(2000);
        TestTrue(TEXT("walks there first and then strikes"), X(Duel) == 600 && Duel.Hits(Basic) == TArray<int64>{ 1200 });
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAttackEndTest, "RoadsOfJade.AutoAttack.Ends", TestFlags)

bool FAttackEndTest::RunTest(const FString& Parameters)
{
    const auto EndsBy = [this](const TCHAR* What, const ECombatResult Reason, TFunctionRef<void(FDuel&)> Act)
    {
        FDuel Duel;
        Duel.Fight.StartAttack(Duel.Player, 0);
        Act(Duel);
        TestTrue(FString(What) + TEXT(" ends the attack with its reason"), Duel.End() == Reason);
        const int32 Swings = Duel.Hits(Basic).Num();
        Duel.Fight.AdvanceTo(10000);
        TestEqual(FString(What) + TEXT(": no swing follows"), Duel.Hits(Basic).Num(), Swings);
    };
    EndsBy(TEXT("A step"), ECombatResult::CasterMoved, [](FDuel& Duel) { Duel.Fight.MoveCombatant(Duel.Player, { 10, 0 }, 500); });
    EndsBy(TEXT("Sitting"), ECombatResult::Seated, [](FDuel& Duel) { Duel.Fight.Sit(Duel.Player, 500); });
    EndsBy(TEXT("Cancelling"), ECombatResult::CastCancelled, [](FDuel& Duel) { Duel.Fight.CancelCast(Duel.Player, 500); });
    EndsBy(TEXT("Leaving"), ECombatResult::CastCancelled, [](FDuel& Duel) { Duel.Fight.RemoveFromZone(Duel.Player, 500); });
    EndsBy(TEXT("The target leaving"), ECombatResult::TargetGone, [](FDuel& Duel)
    {
        Duel.Fight.RemoveFromZone(Duel.Enemy, 500);
        Duel.Fight.AdvanceTo(1500);
    });
    EndsBy(TEXT("Switching the option off"), ECombatResult::CastCancelled, [](FDuel& Duel) { Duel.Fight.SetAutoAttack(Duel.Player, false, 500); });
    EndsBy(TEXT("A buff"), ECombatResult::Replaced, [](FDuel& Duel) { Duel.Fight.StartAbility(Duel.Player, Guard, 500); });

    {
        FDuel Duel(true, Hengdao, 20);
        Duel.Fight.StartAttack(Duel.Player, 0);
        Duel.Fight.AdvanceTo(10000);
        TestTrue(TEXT("The target's death ends it"), Duel.Fight.Find(Duel.Enemy)->IsDefeated() && Duel.End() == ECombatResult::TargetDefeated);
        TestTrue(TEXT("Three swings kill it"), Duel.Hits(Basic) == TArray<int64>{ 0, 1200, 2400 });
    }
    {
        // The attacker falls.
        FDuel Duel;
        const int32 Killer = Duel.Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 10000, 100000, 300, 1000 });
        Duel.Fight.SelectTarget(Duel.Player, Killer, 0);
        Duel.Fight.StartAttack(Duel.Player, 0);
        Duel.Fight.AdvanceTo(10000);
        TestTrue(TEXT("The own death ends it"), Duel.Fight.Find(Duel.Player)->IsDefeated() && Duel.End() == ECombatResult::CasterDefeated);
    }
    {
        // Selecting something else changes nothing; attacking it does.
        FDuel Duel;
        const int32 Other = Duel.Fight.AddNonPlayer({ ECombatantKind::Enemy, { 0, 200 }, 10000 });
        Duel.Fight.StartAttack(Duel.Player, 0);
        Duel.Fight.SelectTarget(Duel.Player, Other, 500);
        Duel.Fight.AdvanceTo(1500);
        TestEqual(TEXT("The attack keeps its target"), Duel.Fight.Find(Duel.Enemy)->Health, 10000 - 16);
        Same(*this, TEXT("Attack the other one"), Duel.Fight.StartAttack(Duel.Player, 2000), ECombatResult::Accepted);
        Duel.Fight.AdvanceTo(3000);
        TestTrue(TEXT("It goes on there without an extra swing"), Duel.Fight.Find(Other)->Health == 10000 - 8 && Duel.Fight.Find(Duel.Enemy)->Health == 10000 - 16);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAttackHandOverTest, "RoadsOfJade.AutoAttack.HandOver", TestFlags)

bool FAttackHandOverTest::RunTest(const FString& Parameters)
{
    {
        // An ability takes the place of the running attack and hands back when its shared cooldown ends.
        FDuel Duel;
        Duel.Fight.StartAttack(Duel.Player, 0);
        Same(*this, TEXT("A swing does not lock abilities"), Duel.Fight.StartAbility(Duel.Player, Cut, 600), ECombatResult::Accepted);
        Duel.Fight.AdvanceTo(3200);
        TestTrue(TEXT("The cut lands at once"), Duel.Hits(Cut) == TArray<int64>{ 600 });
        TestTrue(TEXT("The swings go on after it"), Duel.Hits(Basic) == TArray<int64>{ 0, 1600, 2800 });
    }
    {
        FDuel Duel;
        Duel.Fight.StartAbility(Duel.Player, Slash, 0);
        TestFalse(TEXT("No swing during the cast"), Duel.IsAttacking());
        Same(*this, TEXT("No start during the cast"), Duel.Fight.StartAttack(Duel.Player, 200), ECombatResult::AlreadyCasting);
        Duel.Fight.AdvanceTo(1000);
        TestTrue(TEXT("A cast weapon ability hands over too"), Duel.Hits(Slash) == TArray<int64>{ 500 } && Duel.Hits(Basic) == TArray<int64>{ 1000 });
    }
    {
        FDuel Duel;
        Duel.Fight.StartAbility(Duel.Player, Slash, 0);
        Duel.Fight.MoveCombatant(Duel.Player, { 10, 0 }, 200);
        Duel.Fight.AdvanceTo(5000);
        TestTrue(TEXT("An interrupted ability hands nothing over"), Duel.Hits(Basic).IsEmpty());
    }
    {
        FDuel Duel;
        Duel.Fight.StartAbility(Duel.Player, FireBolt, 0);
        Duel.Fight.AdvanceTo(5000);
        TestTrue(TEXT("A bolt does not hand over"), Duel.Hits(FireBolt).Num() == 1 && Duel.Hits(Basic).IsEmpty());
    }
    {
        FDuel Duel(true, Bow, 10000, { 2500, 0 });
        Duel.Fight.StartAbility(Duel.Player, FName(TEXT("PinningArrow")), 0);
        Duel.Fight.AdvanceTo(5000);
        TestFalse(TEXT("An arrow does not hand over"), Duel.IsAttacking());
    }
    {
        FDuel Duel(true, Hengdao, 12);
        Duel.Fight.StartAbility(Duel.Player, Cut, 0);
        Duel.Fight.AdvanceTo(5000);
        TestTrue(TEXT("Nothing is left to attack after a killing blow"), Duel.Hits(Basic).IsEmpty() && !Duel.IsAttacking());
    }
    {
        // Auto attack off: one swing per command, no hand-over.
        FDuel Duel(false);
        Duel.Fight.StartAbility(Duel.Player, Cut, 0);
        Duel.Fight.AdvanceTo(5000);
        TestTrue(TEXT("Off: an ability hands nothing over"), Duel.Hits(Basic).IsEmpty());
        Same(*this, TEXT("Off: attack"), Duel.Fight.StartAttack(Duel.Player, 5000), ECombatResult::Accepted);
        TestTrue(TEXT("Off: the order is done with its swing"), Duel.End() == ECombatResult::Accepted);
        Duel.Fight.StartAttack(Duel.Player, 5500);
        Duel.Fight.AdvanceTo(12000);
        TestTrue(TEXT("Off: one swing per command, at the interval"), Duel.Hits(Basic) == TArray<int64>{ 5000, 6200 });
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAttackRefusedTest, "RoadsOfJade.AutoAttack.RejectedCommands", TestFlags)

bool FAttackRefusedTest::RunTest(const FString& Parameters)
{
    const auto Refused = [this](const TCHAR* What, const ECombatResult Reason, TFunctionRef<void(FDuel&)> Prepare)
    {
        FDuel Duel;
        Prepare(Duel);
        const int32 Events = Duel.Fight.GetEvents().Num();
        Same(*this, What, Duel.Fight.StartAttack(Duel.Player, 2000), Reason);
        TestTrue(FString(What) + TEXT(" changes nothing"), Duel.Fight.GetEvents().Num() == Events && !Duel.IsAttacking());
    };
    Refused(TEXT("No target"), ECombatResult::NoTarget, [](FDuel& Duel) { Duel.Fight.ClearTarget(Duel.Player, 0); });
    Refused(TEXT("Target gone"), ECombatResult::TargetGone, [](FDuel& Duel) { Duel.Fight.RemoveFromZone(Duel.Enemy, 0); });
    Refused(TEXT("Target hidden"), ECombatResult::TargetHidden, [](FDuel& Duel) { Duel.Fight.SetHidden(Duel.Enemy, true, 0); });
    Refused(TEXT("Target out of reach without auto attack"), ECombatResult::TargetOutOfRange, [](FDuel& Duel)
    {
        Duel.Fight.SetAutoAttack(Duel.Player, false, 0);
        Duel.Fight.MoveCombatant(Duel.Enemy, { 400, 0 }, 0);
    });
    Refused(TEXT("Another player"), ECombatResult::TargetNotHostile, [](FDuel& Duel)
    {
        const int32 Other = Duel.Fight.AddPlayer(FCharacterProfile::Create(FName(TEXT("China"))).GetValue(), { 100, 0 });
        Duel.Fight.SelectTarget(Duel.Player, Other, 0);
    });
    Refused(TEXT("Seated"), ECombatResult::Seated, [](FDuel& Duel) { Duel.Fight.Sit(Duel.Player, 0); });
    Refused(TEXT("Away"), ECombatResult::UnknownCaster, [](FDuel& Duel) { Duel.Fight.RemoveFromZone(Duel.Player, 0); });
    Refused(TEXT("Dead target"), ECombatResult::TargetDefeated, [](FDuel& Duel)
    {
        const int32 Weak = Duel.Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 1 });
        Duel.Fight.SelectTarget(Duel.Player, Weak, 0);
        Duel.Fight.StartAbility(Duel.Player, Cut, 0);
    });

    FDuel Duel;
    Same(*this, TEXT("An enemy is no caster"), Duel.Fight.StartAttack(Duel.Enemy, 0), ECombatResult::UnknownCaster);
    Same(*this, TEXT("An enemy has no preference"), Duel.Fight.SetAutoAttack(Duel.Enemy, true, 0), ECombatResult::UnknownCaster);
    Duel.Fight.StartAttack(Duel.Player, 0);
    for (int64 NowMs = 0; NowMs < 3000; NowMs += 50)
    {
        Same(*this, TEXT("A second start is refused"), Duel.Fight.StartAttack(Duel.Player, NowMs), ECombatResult::AlreadyAttacking);
    }
    TestTrue(TEXT("and swings no faster"), Duel.Hits(Basic) == TArray<int64>{ 0, 1200, 2400 });
    Same(*this, TEXT("A refused ability"), Duel.Fight.StartAbility(Duel.Player, FName(TEXT("GoldenSword")), 3000), ECombatResult::UnknownAbility);
    TestTrue(TEXT("leaves the attack running"), Duel.IsAttacking());

    FCombatEncounter Unarmed;
    const int32 Nobody = Unarmed.AddPlayer(FCharacterProfile::Create(FName(TEXT("China"))).GetValue(), FIntPoint::ZeroValue);
    Unarmed.SelectTarget(Nobody, Unarmed.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 10 }), 0);
    Same(*this, TEXT("Without a weapon"), Unarmed.StartAttack(Nobody, 0), ECombatResult::AbilityNotEquipped);
    return true;
}
}

#endif
