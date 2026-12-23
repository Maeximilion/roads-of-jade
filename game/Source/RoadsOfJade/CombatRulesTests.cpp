#include "CombatRules.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade
{
namespace
{
const FName China(TEXT("China"));
const FName Bow(TEXT("Bow"));
const FName Hengdao(TEXT("Hengdao"));
const FName BowShot(TEXT("BowShot"));
const FName PinningArrow(TEXT("PinningArrow"));
const FName HengdaoCut(TEXT("HengdaoCut"));
const FName RisingSlash(TEXT("RisingSlash"));

template <typename EnumType>
bool Same(FAutomationTestBase& Test, const FString& What, const EnumType Actual, const EnumType Expected)
{
    return Test.TestEqual(What, static_cast<int32>(Actual), static_cast<int32>(Expected));
}

FCharacterProfile NewCharacter(const FName Weapon)
{
    // A fresh level 1 character with a weapon from its origin pool.
    FCharacterProfile Character = FCharacterProfile::Create(China).GetValue();
    verify(Character.TryEquipWeapon(Weapon));
    return Character;
}

FNonPlayerSetup Enemy(const FIntPoint Position, const int32 Health, const int32 Damage = 0,
    const int32 RangeCm = 0, const int32 IntervalMs = 0)
{
    return { ECombatantKind::Enemy, Position, Health, Damage, RangeCm, IntervalMs };
}

FNonPlayerSetup Neutral(const ECombatantKind Kind, const FIntPoint Position)
{
    return { Kind, Position, 50 };
}

int32 CountEvents(const FCombatEncounter& Fight, const ECombatEventType Type)
{
    return Fight.GetEvents().FilterByPredicate([Type](const FCombatEvent& Event) { return Event.Type == Type; }).Num();
}

// Presses the strongest ready ability once per second until the enemy falls or time runs out.
void RunScriptedFight(FCombatEncounter& Fight, const int32 Player, const int32 Opponent, const FName Opener,
    const FName Filler)
{
    Fight.SelectNextEnemy(Player, 0);
    for (int64 Now = 0; Now <= 60000 && !Fight.Find(Opponent)->IsDefeated(); Now += 1000)
    {
        if (Fight.StartAbility(Player, Opener, Now) != ECombatResult::Accepted)
        {
            Fight.StartAbility(Player, Filler, Now);
        }
    }
    Fight.AdvanceTo(Fight.GetNowMs() + 2000);
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatBaseFightTest, "RoadsOfJade.Combat.BaseFight",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCombatBaseFightTest::RunTest(const FString& Parameters)
{
    for (const FName Weapon : GetLaunchCharacterRules().FindOrigin(China)->Weapons)
    {
        FCombatEncounter Fight;
        const int32 Player = Fight.AddPlayer(NewCharacter(Weapon), FIntPoint::ZeroValue);
        TestTrue(FString::Printf(TEXT("A level 1 %s user has a playable kit"), *Weapon.ToString()),
            Fight.GetAvailableAbilities(Player).Num() >= 2);
    }

    FCombatEncounter Unarmed;
    const int32 NoWeapon = Unarmed.AddPlayer(FCharacterProfile::Create(China).GetValue(), FIntPoint::ZeroValue);
    TestEqual(TEXT("Without a weapon no ability is available"), Unarmed.GetAvailableAbilities(NoWeapon).Num(), 0);

    // Melee: the enemy fights back, the new character still wins.
    const auto MeleeFight = [](FCombatEncounter& Fight, int32& Player, int32& Opponent)
    {
        Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        Opponent = Fight.AddNonPlayer(Enemy({ 200, 0 }, 60, 8, 250, 2000));
        RunScriptedFight(Fight, Player, Opponent, RisingSlash, HengdaoCut);
    };
    FCombatEncounter First;
    FCombatEncounter Second;
    int32 Player = 0;
    int32 Opponent = 0;
    MeleeFight(First, Player, Opponent);
    MeleeFight(Second, Player, Opponent);

    TestTrue(TEXT("The melee enemy is defeated"), First.Find(Opponent)->IsDefeated());
    TestFalse(TEXT("The new character survives"), First.Find(Player)->IsDefeated());
    TestTrue(TEXT("The enemy fought back"), First.Find(Player)->Health < GetBaseCombatRules().PlayerMaxHealth);
    TestEqual(TEXT("Exactly one defeat is recorded"), CountEvents(First, ECombatEventType::Defeated), 1);
    TestTrue(TEXT("The same commands produce the same combat log"), First.GetEvents() == Second.GetEvents());
    TestEqual(TEXT("Expected melee sequence length"), First.GetEvents().Num(), 7);
    TestEqual(TEXT("Final player health"), First.Find(Player)->Health, 92);

    // Ranged: the character keeps distance and wins without being reached.
    FCombatEncounter Ranged;
    const int32 Archer = Ranged.AddPlayer(NewCharacter(Bow), FIntPoint::ZeroValue);
    const int32 Brawler = Ranged.AddNonPlayer(Enemy({ 2000, 0 }, 60, 8, 250, 2000));
    RunScriptedFight(Ranged, Archer, Brawler, PinningArrow, BowShot);
    TestTrue(TEXT("The ranged enemy is defeated"), Ranged.Find(Brawler)->IsDefeated());
    TestEqual(TEXT("The archer is never reached"), Ranged.Find(Archer)->Health, GetBaseCombatRules().PlayerMaxHealth);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatRejectedCommandsTest, "RoadsOfJade.Combat.RejectedCommands",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCombatRejectedCommandsTest::RunTest(const FString& Parameters)
{
    FCombatEncounter Fight;
    const int32 Player = Fight.AddPlayer(NewCharacter(Bow), FIntPoint::ZeroValue);
    const int32 Target = Fight.AddNonPlayer(Enemy({ 1000, 0 }, 100));
    const int32 Trader = Fight.AddNonPlayer(Neutral(ECombatantKind::Trader, { 500, 0 }));
    const int32 Crate = Fight.AddNonPlayer(Neutral(ECombatantKind::Object, { 400, 0 }));
    const int32 Hidden = Fight.AddNonPlayer(Enemy({ 800, 0 }, 100));
    const int32 Fallen = Fight.AddNonPlayer(Enemy({ 600, 0 }, 1));
    const int32 Leaving = Fight.AddNonPlayer(Enemy({ 700, 0 }, 100));
    const int32 Helper = Fight.AddPlayer(NewCharacter(Hengdao), { 600, 100 });
    Fight.SetHidden(Hidden, true, 0);

    // Every rejection leaves focus, cooldowns, the cast and all health values as they were.
    const auto Snapshot = [&Fight]()
    {
        FString State;
        for (int32 Id = 1; Fight.Find(Id); ++Id)
        {
            const FCombatant& C = *Fight.Find(Id);
            State += FString::Printf(TEXT("%d:%d/%d/%lld/%d/%s;"), Id, C.Health, C.Focus, C.GlobalReadyMs, C.bCasting,
                *C.QueuedAbility.ToString());
        }
        return State + FString::FromInt(Fight.GetEvents().Num());
    };
    const auto Rejects = [this, &Fight, &Snapshot, Player](const TCHAR* Case, const int32 Caster, const FName Ability,
        const ECombatResult Expected)
    {
        const FString Before = Snapshot();
        Same(*this, FString::Printf(TEXT("%s result"), Case), Fight.StartAbility(Caster, Ability, Fight.GetNowMs()),
            Expected);
        TestEqual(FString::Printf(TEXT("%s leaves the state unchanged"), Case), Snapshot(), Before);
    };

    Rejects(TEXT("No selection"), Player, BowShot, ECombatResult::NoTarget);
    Same(*this, TEXT("Unknown target ID"), Fight.SelectTarget(Player, 99, 0), ECombatResult::UnknownTarget);
    Rejects(TEXT("Unknown caster"), 99, BowShot, ECombatResult::UnknownCaster);
    Rejects(TEXT("Negative caster ID"), -1, BowShot, ECombatResult::UnknownCaster);
    Rejects(TEXT("Lowest caster ID"), MIN_int32, BowShot, ECombatResult::UnknownCaster);
    Same(*this, TEXT("Negative target ID"), Fight.SelectTarget(Player, -1, 0), ECombatResult::UnknownTarget);
    Same(*this, TEXT("Lowest target ID"), Fight.SelectTarget(Player, MIN_int32, 0), ECombatResult::UnknownTarget);
    Rejects(TEXT("A client cannot command an enemy"), Target, BowShot, ECombatResult::UnknownCaster);

    Fight.SelectTarget(Player, Trader, 0);
    Rejects(TEXT("Trader"), Player, BowShot, ECombatResult::TargetNotHostile);
    Fight.SelectTarget(Player, Crate, 0);
    Rejects(TEXT("Object"), Player, BowShot, ECombatResult::TargetNotHostile);
    Fight.SelectTarget(Player, Player, 0);
    Rejects(TEXT("Own character"), Player, BowShot, ECombatResult::TargetNotHostile);
    Fight.SelectTarget(Player, Hidden, 0);
    Rejects(TEXT("Hidden"), Player, BowShot, ECombatResult::TargetHidden);

    Fight.SelectTarget(Helper, Fallen, 0);
    Same(*this, TEXT("The helper defeats a weak enemy"), Fight.StartAbility(Helper, HengdaoCut, 0), ECombatResult::Accepted);
    Fight.SelectTarget(Player, Fallen, 0);
    Rejects(TEXT("Defeated target"), Player, BowShot, ECombatResult::TargetDefeated);
    Fight.SelectTarget(Player, Leaving, 0);
    Fight.RemoveFromZone(Leaving, 0);
    Rejects(TEXT("Target left the zone"), Player, BowShot, ECombatResult::TargetGone);
    Same(*this, TEXT("A departed target cannot be selected"), Fight.SelectTarget(Player, Leaving, 0),
        ECombatResult::TargetGone);

    Fight.SelectTarget(Player, Target, 0);
    Rejects(TEXT("Unknown ability"), Player, FName(TEXT("FixtureUnknownAbility")), ECombatResult::UnknownAbility);
    Rejects(TEXT("Ability of another weapon"), Player, HengdaoCut, ECombatResult::AbilityNotEquipped);

    Same(*this, TEXT("Valid cast"), Fight.StartAbility(Player, BowShot, 0), ECombatResult::Accepted);
    Fight.AdvanceTo(100);
    Rejects(TEXT("Another weapon's ability while casting"), Player, HengdaoCut, ECombatResult::AbilityNotEquipped);
    Fight.AdvanceTo(1500);
    TestEqual(TEXT("One press lands one hit"), Fight.Find(Target)->Health, 86);

    Same(*this, TEXT("Instant ability"), Fight.StartAbility(Player, PinningArrow, 1500), ECombatResult::Accepted);
    Fight.AdvanceTo(1600);
    Rejects(TEXT("An own cooldown longer than the shared one"), Player, PinningArrow, ECombatResult::AbilityCooldown);
    Fight.AdvanceTo(2500);
    Rejects(TEXT("Ability cooldown"), Player, PinningArrow, ECombatResult::AbilityCooldown);
    TestEqual(TEXT("Two hits in total"), Fight.Find(Target)->Health, 76);

    // Defeated caster: a strong enemy answers the first hit.
    FCombatEncounter Lost;
    const int32 Victim = Lost.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
    const int32 Brute = Lost.AddNonPlayer(Enemy({ 100, 0 }, 500, 200, 250, 1000));
    Lost.SelectTarget(Victim, Brute, 0);
    Lost.StartAbility(Victim, HengdaoCut, 0);
    Lost.AdvanceTo(1000);
    TestTrue(TEXT("The brute defeats the character"), Lost.Find(Victim)->IsDefeated());
    Same(*this, TEXT("A defeated character cannot act"), Lost.StartAbility(Victim, HengdaoCut, 5000),
        ECombatResult::CasterDefeated);
    Lost.AdvanceTo(10000);
    TestEqual(TEXT("The brute stops attacking a defeated character"), CountEvents(Lost, ECombatEventType::Hit), 2);

    // Not enough focus, with regeneration switched off.
    FCombatRules Scarce = GetBaseCombatRules();
    Scarce.MaxFocus = 15;
    Scarce.FocusRegenIntervalMs = 1000000;
    FCombatEncounter Tired(Scarce);
    const int32 Archer = Tired.AddPlayer(NewCharacter(Bow), FIntPoint::ZeroValue);
    Tired.AddNonPlayer(Enemy({ 1000, 0 }, 100));
    Tired.SelectNextEnemy(Archer, 0);
    Same(*this, TEXT("First shot"), Tired.StartAbility(Archer, BowShot, 0), ECombatResult::Accepted);
    Tired.AdvanceTo(2000);
    TestEqual(TEXT("Focus after one shot"), Tired.Find(Archer)->Focus, 5);
    Same(*this, TEXT("Not enough focus"), Tired.StartAbility(Archer, BowShot, 2000), ECombatResult::NotEnoughFocus);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatCastTest, "RoadsOfJade.Combat.CastAndInterruption",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCombatCastTest::RunTest(const FString& Parameters)
{
    FCombatEncounter Fight;
    const int32 Player = Fight.AddPlayer(NewCharacter(Bow), FIntPoint::ZeroValue);
    const int32 First = Fight.AddNonPlayer(Enemy({ 1000, 0 }, 100));
    const int32 Second = Fight.AddNonPlayer(Enemy({ 1200, 0 }, 100));
    const auto LastEvent = [&Fight]() { return Fight.GetEvents().Last(); };

    // Moving cancels a cast without cost or ability cooldown; the global cooldown still runs.
    Fight.SelectTarget(Player, First, 0);
    Fight.StartAbility(Player, BowShot, 0);
    Fight.MoveCombatant(Player, FIntPoint::ZeroValue, 200);
    TestTrue(TEXT("Standing still keeps the cast"), Fight.Find(Player)->bCasting);
    Fight.MoveCombatant(Player, { 50, 0 }, 500);
    Same(*this, TEXT("Moving interrupts"), LastEvent().Reason, ECombatResult::CasterMoved);
    Fight.AdvanceTo(900);
    TestTrue(TEXT("The global cooldown still runs"), Fight.Find(Player)->GlobalReadyMs == 1000);
    Same(*this, TEXT("Recast after the global cooldown"), Fight.StartAbility(Player, BowShot, 1000),
        ECombatResult::Accepted);
    TestEqual(TEXT("No hit after the interruption"), Fight.Find(First)->Health, 100);
    TestEqual(TEXT("No focus spent"), Fight.Find(Player)->Focus, 100);

    // Explicit cancel.
    Same(*this, TEXT("Cancel"), Fight.CancelCast(Player, 1500), ECombatResult::Accepted);
    Same(*this, TEXT("Cancel reason"), LastEvent().Reason, ECombatResult::CastCancelled);
    Same(*this, TEXT("Second cancel"), Fight.CancelCast(Player, 1500), ECombatResult::NotCasting);
    Fight.AdvanceTo(2500);
    TestEqual(TEXT("A cancelled cast never lands"), Fight.Find(First)->Health, 100);

    // Switching the selection during a cast does not retarget it.
    Same(*this, TEXT("Cast on the first enemy"), Fight.StartAbility(Player, BowShot, 2500), ECombatResult::Accepted);
    Fight.SelectTarget(Player, Second, 3000);
    Fight.AdvanceTo(4000);
    TestEqual(TEXT("The locked target is hit"), Fight.Find(First)->Health, 86);
    TestEqual(TEXT("The new selection is untouched"), Fight.Find(Second)->Health, 100);
    TestEqual(TEXT("Focus is spent when the cast lands"), Fight.Find(Player)->Focus, 90);
    Fight.AdvanceTo(4250);
    TestEqual(TEXT("One focus point per 100 ms"), Fight.Find(Player)->Focus, 92);

    // The locked target becomes invalid before the cast lands.
    const auto CastThen = [&](const int64 Start, TFunctionRef<void()> Change, const ECombatResult Expected,
        const TCHAR* Case)
    {
        Fight.SelectTarget(Player, Second, Start);
        Same(*this, FString::Printf(TEXT("%s cast accepted"), Case), Fight.StartAbility(Player, BowShot, Start),
            ECombatResult::Accepted);
        Change();
        const int32 FocusBefore = Fight.Find(Player)->Focus;
        Fight.AdvanceTo(Start + 1500);
        Same(*this, FString::Printf(TEXT("%s interrupts"), Case), LastEvent().Reason, Expected);
        TestEqual(FString::Printf(TEXT("%s costs no focus"), Case), Fight.Find(Player)->Focus,
            FMath::Min(100, FocusBefore + 15));
        TestEqual(FString::Printf(TEXT("%s deals no damage"), Case), Fight.Find(Second)->Health, 100);
    };
    CastThen(10000, [&] { Fight.SetHidden(Second, true, 10500); }, ECombatResult::TargetHidden, TEXT("Hidden"));
    Fight.SetHidden(Second, false, 12000);
    CastThen(13000, [&] { Fight.MoveCombatant(Second, { 4000, 0 }, 13500); }, ECombatResult::TargetOutOfRange,
        TEXT("Out of range"));
    Fight.MoveCombatant(Second, { 1200, 0 }, 15000);

    // Two players on one enemy: the other player's kill interrupts this cast.
    const int32 Helper = Fight.AddPlayer(NewCharacter(Hengdao), { 1100, 0 });
    const int32 Weak = Fight.AddNonPlayer(Enemy({ 1150, 0 }, 10));
    Fight.SelectTarget(Player, Weak, 16000);
    Fight.SelectTarget(Helper, Weak, 16000);
    Fight.StartAbility(Player, BowShot, 16000);
    Fight.StartAbility(Helper, HengdaoCut, 16500);
    Fight.AdvanceTo(17500);
    Same(*this, TEXT("The kill interrupts the other cast"), LastEvent().Reason, ECombatResult::TargetDefeated);
    TestEqual(TEXT("The kill is credited to the helper"),
        Fight.GetEvents().FindByPredicate([](const FCombatEvent& E) { return E.Type == ECombatEventType::Defeated; })
            ->SourceId, Helper);

    CastThen(20000, [&] { Fight.RemoveFromZone(Second, 20500); }, ECombatResult::TargetGone, TEXT("Left the zone"));

    // The server clock never runs backwards.
    Fight.AdvanceTo(30000);
    Fight.SelectNextEnemy(Player, 25000);
    TestEqual(TEXT("A late command does not rewind time"), Fight.GetNowMs(), int64{30000});
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatQueueTest, "RoadsOfJade.Combat.QueuedAbility",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCombatQueueTest::RunTest(const FString& Parameters)
{
    const auto HitTimes = [](const FCombatEncounter& Fight, const FName Ability)
    {
        TArray<int64> Times;
        for (const FCombatEvent& Event : Fight.GetEvents())
        {
            if (Event.Type == ECombatEventType::Hit && Event.AbilityId == Ability)
            {
                Times.Add(Event.TimeMs);
            }
        }
        return Times;
    };
    struct FDuel
    {
        explicit FDuel(const FName Weapon, const FCombatRules& Rules = GetBaseCombatRules()) : Fight(Rules)
        {
            Player = Fight.AddPlayer(NewCharacter(Weapon), FIntPoint::ZeroValue);
            Opponent = Fight.AddNonPlayer(Enemy({ 200, 0 }, 1000));
            Fight.SelectTarget(Player, Opponent, 0);
        }
        FName Queued() const { return Fight.Find(Player)->QueuedAbility; }
        FCombatEncounter Fight;
        int32 Player = 0;
        int32 Opponent = 0;
    };

    // During the shared cooldown and during a cast that outlasts it; exactly one start, at the first free moment.
    {
        FDuel Duel(Bow);
        Duel.Fight.StartAbility(Duel.Player, BowShot, 0);
        Same(*this, TEXT("Queued during the cast"), Duel.Fight.StartAbility(Duel.Player, BowShot, 1200), ECombatResult::Accepted);
        Same(*this, TEXT("A new one replaces it"), Duel.Fight.StartAbility(Duel.Player, PinningArrow, 1300), ECombatResult::Accepted);
        TestEqual(TEXT("Only the last one waits"), Duel.Queued(), PinningArrow);
        Duel.Fight.AdvanceTo(1499);
        TestTrue(TEXT("Not before the cast ends"), HitTimes(Duel.Fight, PinningArrow).IsEmpty());
        // One long step of the clock gives the same times as many short ones.
        Same(*this, TEXT("Queued during the shared cooldown"), Duel.Fight.StartAbility(Duel.Player, BowShot, 1600), ECombatResult::Accepted);
        Duel.Fight.AdvanceTo(20000);
        TestTrue(TEXT("The instant one lands when the cast ends"), HitTimes(Duel.Fight, PinningArrow) == TArray<int64>{ 1500 });
        TestTrue(TEXT("The next cast starts with the end of the shared cooldown"), HitTimes(Duel.Fight, BowShot) == TArray<int64>{ 1500, 4000 });
        TestTrue(TEXT("Nothing stays queued"), Duel.Queued().IsNone());
    }

    // The queued ability goes before the next swing, and the attack resumes after it.
    {
        FDuel Duel(Hengdao);
        Duel.Fight.SetAutoAttack(Duel.Player, true, 0);
        Duel.Fight.StartAbility(Duel.Player, HengdaoCut, 0);
        TestNotEqual(TEXT("The cut hands over"), Duel.Fight.Find(Duel.Player)->AttackTargetId, 0);
        Duel.Fight.StartAbility(Duel.Player, HengdaoCut, 500);
        Duel.Fight.AdvanceTo(2000);
        TestTrue(TEXT("Two cuts one shared cooldown apart"), HitTimes(Duel.Fight, HengdaoCut) == TArray<int64>{ 0, 1000 });
        TestTrue(TEXT("The swing waits for the second cut"), HitTimes(Duel.Fight, FName(TEXT("HengdaoBasic"))) == TArray<int64>{ 2000 });
    }

    // Movement, cancelling, sitting, leaving and defeat drop it.
    const auto Drops = [this, &HitTimes](const TCHAR* Case, TFunctionRef<void(FDuel&)> Change)
    {
        FDuel Duel(Hengdao);
        Duel.Fight.StartAbility(Duel.Player, HengdaoCut, 0);
        Duel.Fight.StartAbility(Duel.Player, HengdaoCut, 300);
        TestEqual(FString::Printf(TEXT("%s: queued before"), Case), Duel.Queued(), HengdaoCut);
        Change(Duel);
        TestTrue(FString::Printf(TEXT("%s drops it"), Case), Duel.Queued().IsNone());
        Duel.Fight.AdvanceTo(5000);
        TestEqual(FString::Printf(TEXT("%s: it never lands"), Case), HitTimes(Duel.Fight, HengdaoCut).Num(), 1);
        TestEqual(FString::Printf(TEXT("%s is no refusal"), Case), CountEvents(Duel.Fight, ECombatEventType::QueueRefused), 0);
    };
    Drops(TEXT("Moving"), [](FDuel& Duel) { Duel.Fight.MoveCombatant(Duel.Player, { 10, 0 }, 400); });
    Drops(TEXT("Cancelling"), [this](FDuel& Duel)
    {
        Same(*this, TEXT("Cancel without a cast"), Duel.Fight.CancelCast(Duel.Player, 400), ECombatResult::Accepted);
        Same(*this, TEXT("Nothing left to cancel"), Duel.Fight.CancelCast(Duel.Player, 400), ECombatResult::NotCasting);
    });
    Drops(TEXT("Sitting"), [](FDuel& Duel) { Duel.Fight.Sit(Duel.Player, 400); });
    Drops(TEXT("Leaving"), [](FDuel& Duel) { Duel.Fight.RemoveFromZone(Duel.Player, 400); });
    {
        FCombatEncounter Lost;
        const int32 Victim = Lost.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        Lost.SelectTarget(Victim, Lost.AddNonPlayer(Enemy({ 100, 0 }, 500, 200, 250, 500)), 0);
        Lost.StartAbility(Victim, HengdaoCut, 0);
        Lost.StartAbility(Victim, HengdaoCut, 300);
        Lost.AdvanceTo(5000);
        TestTrue(TEXT("Defeat drops it"), Lost.Find(Victim)->IsDefeated() && Lost.Find(Victim)->QueuedAbility.IsNone());
        TestEqual(TEXT("The defeated never strike"), HitTimes(Lost, HengdaoCut).Num(), 1);
    }
    {
        FDuel Duel(Bow);
        Duel.Fight.StartAbility(Duel.Player, BowShot, 0);
        Duel.Fight.StartAbility(Duel.Player, BowShot, 300);
        Duel.Fight.CancelCast(Duel.Player, 400);
        Duel.Fight.AdvanceTo(5000);
        TestTrue(TEXT("Cancelling a cast drops both"), HitTimes(Duel.Fight, BowShot).IsEmpty());
    }
    {
        // The cast ends without a hit because its locked target is lost; the new selection must not be hit instead.
        FDuel Duel(Bow);
        const int32 Other = Duel.Fight.AddNonPlayer(Enemy({ 300, 0 }, 1000));
        Duel.Fight.StartAbility(Duel.Player, BowShot, 0);
        Duel.Fight.StartAbility(Duel.Player, PinningArrow, 1100);
        Duel.Fight.SelectTarget(Duel.Player, Other, 1200);
        Duel.Fight.SetHidden(Duel.Opponent, true, 1300);
        Duel.Fight.AdvanceTo(5000);
        TestTrue(TEXT("A cast that loses its target drops the queued ability"), Duel.Queued().IsNone() && HitTimes(Duel.Fight, PinningArrow).IsEmpty());
        TestEqual(TEXT("No focus spent"), Duel.Fight.Find(Duel.Player)->Focus, 100);
    }

    // Everything is checked again at the start; a refusal costs nothing and tells its reason.
    const auto Refuses = [this, &HitTimes](const TCHAR* Case, FCombatRules Rules, TFunctionRef<void(FDuel&)> Change, const ECombatResult Reason)
    {
        FDuel Duel(Hengdao, Rules);
        Duel.Fight.StartAbility(Duel.Player, HengdaoCut, 0);
        Same(*this, FString::Printf(TEXT("%s: queued"), Case), Duel.Fight.StartAbility(Duel.Player, HengdaoCut, 300), ECombatResult::Accepted);
        Change(Duel);
        Duel.Fight.AdvanceTo(1000);
        const FCombatEvent& Last = Duel.Fight.GetEvents().Last();
        Same(*this, FString::Printf(TEXT("%s: refused at the start"), Case), Last.Type, ECombatEventType::QueueRefused);
        Same(*this, FString::Printf(TEXT("%s: reason"), Case), Last.Reason, Reason);
        TestEqual(FString::Printf(TEXT("%s: time"), Case), Last.TimeMs, int64{1000});
        TestEqual(FString::Printf(TEXT("%s: no second hit"), Case), HitTimes(Duel.Fight, HengdaoCut).Num(), 1);
        TestEqual(FString::Printf(TEXT("%s: no new shared cooldown"), Case), Duel.Fight.Find(Duel.Player)->GlobalReadyMs, int64{1000});
    };
    const FCombatRules& Base = GetBaseCombatRules();
    Refuses(TEXT("Hidden"), Base, [](FDuel& Duel) { Duel.Fight.SetHidden(Duel.Opponent, true, 400); }, ECombatResult::TargetHidden);
    Refuses(TEXT("No selection"), Base, [](FDuel& Duel) { Duel.Fight.ClearTarget(Duel.Player, 400); }, ECombatResult::NoTarget);
    Refuses(TEXT("Another weapon"), Base, [](FDuel& Duel) { Duel.Fight.UpdatePlayerProfile(Duel.Player, NewCharacter(Bow), 400); },
        ECombatResult::AbilityNotEquipped);
    FCombatRules Scarce = Base;
    Scarce.MaxFocus = 10;
    Scarce.FocusRegenIntervalMs = 1000000;
    Refuses(TEXT("No focus"), Scarce, [](FDuel&) {}, ECombatResult::NotEnoughFocus);

    // A refused client command leaves the queued ability alone.
    {
        FDuel Duel(Hengdao);
        Duel.Fight.StartAbility(Duel.Player, RisingSlash, 0);
        Duel.Fight.StartAbility(Duel.Player, HengdaoCut, 600);
        Same(*this, TEXT("Unknown ability"), Duel.Fight.StartAbility(Duel.Player, FName(TEXT("FixtureUnknownAbility")), 600), ECombatResult::UnknownAbility);
        Same(*this, TEXT("Ability of another weapon"), Duel.Fight.StartAbility(Duel.Player, BowShot, 600), ECombatResult::AbilityNotEquipped);
        Same(*this, TEXT("Own cooldown beyond the start"), Duel.Fight.StartAbility(Duel.Player, RisingSlash, 600), ECombatResult::AbilityCooldown);
        Same(*this, TEXT("An enemy as caster"), Duel.Fight.StartAbility(Duel.Opponent, HengdaoCut, 600), ECombatResult::UnknownCaster);
        TestEqual(TEXT("Still queued"), Duel.Queued(), HengdaoCut);
        // A flood of presses gives no extra hit.
        for (int64 Now = 601; Now < 1000; ++Now)
        {
            Duel.Fight.StartAbility(Duel.Player, HengdaoCut, Now);
        }
        Duel.Fight.AdvanceTo(1900);
        TestTrue(TEXT("One press, one hit"), HitTimes(Duel.Fight, HengdaoCut) == TArray<int64>{ 1000 });
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatWalkToCastTest, "RoadsOfJade.Combat.WalkToCast",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCombatWalkToCastTest::RunTest(const FString& Parameters)
{
    // 13 m away: 10 m to walk at 5 m/s.
    const auto Setup = [](FCombatEncounter& Fight, int32& Opponent)
    {
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        Opponent = Fight.AddNonPlayer(Enemy({ 1300, 0 }, 1000));
        Fight.SelectTarget(Player, Opponent, 0);
        Fight.SetAutoAttack(Player, true, 0);
        return Player;
    };
    int32 Opponent = 0;
    {
        FCombatEncounter Fight;
        const int32 Player = Setup(Fight, Opponent);
        Same(*this, TEXT("Accepted from afar"), Fight.StartAbility(Player, HengdaoCut, 0), ECombatResult::Accepted);
        // Repeated presses walk no faster.
        for (int64 Now = 10; Now <= 1000; Now += 10)
        {
            Fight.StartAbility(Player, HengdaoCut, Now);
        }
        TestEqual(TEXT("5 m in a second, the first step at once"), Fight.Find(Player)->PositionCm.X, 550);
        TestEqual(TEXT("No cost on the way"), Fight.Find(Player)->Focus, 100);
        Fight.AdvanceTo(2500);
        TestTrue(TEXT("It lands on arrival"), Fight.GetEvents().ContainsByPredicate([](const FCombatEvent& Event)
            { return Event.Type == ECombatEventType::Hit && Event.AbilityId == HengdaoCut && Event.TimeMs == 2000; }));
        TestTrue(TEXT("In reach, not beside the enemy"), FMath::IsWithinInclusive(Fight.Find(Player)->PositionCm.X, 1000, 1010));
    }
    {
        FCombatEncounter Fight;
        const int32 Player = Setup(Fight, Opponent);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Fight.MoveCombatant(Player, { 0, 100 }, 500);
        Fight.AdvanceTo(5000);
        TestTrue(TEXT("The player's own step ends the walk"), Fight.Find(Player)->PositionCm == FIntPoint(0, 100));
    }
    const auto HitTimes = [](const FCombatEncounter& Fight, const int32 TargetId, const FName Ability)
    {
        TArray<int64> Times;
        for (const FCombatEvent& Event : Fight.GetEvents())
        {
            if (Event.Type == ECombatEventType::Hit && Event.TargetId == TargetId && Event.AbilityId == Ability)
            {
                Times.Add(Event.TimeMs);
            }
        }
        return Times;
    };
    // Auto attack off, from the start or on the way, changes nothing about the walk: one strike, then the character stands.
    for (const int64 OffMs : { 0, 500 })
    {
        FCombatEncounter Fight;
        const int32 Player = Setup(Fight, Opponent);
        if (OffMs == 0)
        {
            Fight.SetAutoAttack(Player, false, 0);
        }
        Same(*this, TEXT("Accepted from afar"), Fight.StartAbility(Player, HengdaoCut, 0), ECombatResult::Accepted);
        Fight.SetAutoAttack(Player, false, OffMs);
        Fight.AdvanceTo(8000);
        TestTrue(TEXT("Auto attack off: one strike on arrival"), HitTimes(Fight, Opponent, HengdaoCut) == TArray<int64>{ 2000 });
        TestTrue(TEXT("Auto attack off: no attack follows"), Fight.Find(Player)->AttackTargetId == 0
            && HitTimes(Fight, Opponent, FName(TEXT("HengdaoBasic"))).IsEmpty());
    }
    {
        // The target of the press stays the target, whatever is selected on the way.
        FCombatEncounter Fight;
        const int32 Player = Setup(Fight, Opponent);
        const int32 Other = Fight.AddNonPlayer(Enemy({ -1300, 0 }, 1000));
        Fight.StartAbility(Player, HengdaoCut, 0);
        Fight.SelectTarget(Player, Other, 500);
        Fight.AdvanceTo(6000);
        TestTrue(TEXT("The first target is hit"), HitTimes(Fight, Opponent, HengdaoCut) == TArray<int64>{ 2000 });
        TestTrue(TEXT("and the new selection is not"), HitTimes(Fight, Other, HengdaoCut).IsEmpty());
    }
    {
        // The next ability that only waits for the cooldown takes the new selection, not the target of the last walk.
        FCombatEncounter Fight;
        const int32 Player = Setup(Fight, Opponent);
        const int32 Other = Fight.AddNonPlayer(Enemy({ 1000, 200 }, 1000));
        Fight.StartAbility(Player, HengdaoCut, 0);
        Fight.SelectTarget(Player, Other, 2200);
        Fight.StartAbility(Player, HengdaoCut, 2300);
        Fight.AdvanceTo(3000);
        TestTrue(TEXT("The walk's target is not kept"), HitTimes(Fight, Opponent, HengdaoCut) == TArray<int64>{ 2000 }
            && HitTimes(Fight, Other, HengdaoCut) == TArray<int64>{ 3000 });
    }
    {
        FCombatEncounter Fight;
        const int32 Player = Setup(Fight, Opponent);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Same(*this, TEXT("Cancelled on the way"), Fight.CancelCast(Player, 500), ECombatResult::Accepted);
        const FIntPoint Stopped = Fight.Find(Player)->PositionCm;
        Fight.AdvanceTo(5000);
        TestTrue(TEXT("Cancelling ends the walk"), Fight.Find(Player)->PositionCm == Stopped && HitTimes(Fight, Opponent, HengdaoCut).IsEmpty());
    }
    {
        // The last command counts: an attack takes the place of the walking ability, another ability too.
        FCombatEncounter Fight;
        const int32 Player = Setup(Fight, Opponent);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Same(*this, TEXT("An attack on the way"), Fight.StartAttack(Player, 500), ECombatResult::Accepted);
        Fight.AdvanceTo(2500);
        TestTrue(TEXT("Only the attack strikes"), HitTimes(Fight, Opponent, HengdaoCut).IsEmpty()
            && HitTimes(Fight, Opponent, FName(TEXT("HengdaoBasic"))).Num() == 1);

        FCombatEncounter Again;
        const int32 Fighter = Setup(Again, Opponent);
        Again.StartAbility(Fighter, HengdaoCut, 0);
        Again.StartAbility(Fighter, RisingSlash, 500);
        Again.AdvanceTo(2600);
        TestTrue(TEXT("Only the last ability strikes"), HitTimes(Again, Opponent, HengdaoCut).IsEmpty()
            && HitTimes(Again, Opponent, RisingSlash) == TArray<int64>{ 2500 });
    }
    // What makes the target impossible ends the walk with its reason and without cost.
    const auto Ends = [&](const TCHAR* Case, TFunctionRef<void(FCombatEncounter&)> Change, const ECombatResult Reason)
    {
        FCombatEncounter Fight;
        const int32 Player = Setup(Fight, Opponent);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Fight.AdvanceTo(500);
        Change(Fight);
        const FIntPoint Stopped = Fight.Find(Player)->PositionCm;
        Fight.AdvanceTo(5000);
        const FCombatEvent* Refused = Fight.GetEvents().FindByPredicate([](const FCombatEvent& Event) { return Event.Type == ECombatEventType::QueueRefused; });
        TestTrue(Case, Refused && Refused->Reason == Reason && Refused->TargetId == Opponent && Fight.Find(Player)->PositionCm == Stopped
            && Fight.Find(Player)->Focus == 100);
    };
    Ends(TEXT("Hidden"), [&](FCombatEncounter& Fight) { Fight.SetHidden(Opponent, true, 500); }, ECombatResult::TargetHidden);
    Ends(TEXT("Gone"), [&](FCombatEncounter& Fight) { Fight.RemoveFromZone(Opponent, 500); }, ECombatResult::TargetGone);
    {
        // An ability that waited for the shared cooldown walks as well.
        FCombatEncounter Fight;
        const int32 Player = Setup(Fight, Opponent);
        Fight.MoveCombatant(Player, { 1000, 0 }, 0);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Fight.StartAbility(Player, HengdaoCut, 500);
        Fight.MoveCombatant(Opponent, { 2000, 0 }, 600);
        Fight.AdvanceTo(3000);
        TestTrue(TEXT("Queued, then walked"), HitTimes(Fight, Opponent, HengdaoCut) == TArray<int64>{ 0, 2400 });
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatTargetSelectionTest, "RoadsOfJade.Combat.TargetSelection",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCombatTargetSelectionTest::RunTest(const FString& Parameters)
{
    FCombatEncounter Fight;
    const int32 Player = Fight.AddPlayer(NewCharacter(Bow), FIntPoint::ZeroValue);
    const int32 Middle = Fight.AddNonPlayer(Enemy({ 500, 0 }, 100));
    const int32 NearA = Fight.AddNonPlayer(Enemy({ 0, 300 }, 100));
    const int32 NearB = Fight.AddNonPlayer(Enemy({ 300, 0 }, 100));
    const int32 Hidden = Fight.AddNonPlayer(Enemy({ 100, 0 }, 100));
    const int32 Far = Fight.AddNonPlayer(Enemy({ 3500, 0 }, 100));
    const int32 Trader = Fight.AddNonPlayer(Neutral(ECombatantKind::Trader, { 50, 0 }));
    Fight.SetHidden(Hidden, true, 0);

    const auto Selected = [&Fight, Player]() { return Fight.Find(Player)->TargetId.Get(0); };
    const int32 Expected[] = { NearA, NearB, Middle, Far, NearA };
    for (const int32 Id : Expected)
    {
        Fight.SelectNextEnemy(Player, 0);
        TestEqual(TEXT("Cycling picks the nearest visible living enemy next, ties by ID"), Selected(), Id);
    }

    Same(*this, TEXT("Ring: valid"), Fight.GetTargetStatus(Player, BowShot), ECombatResult::Accepted);
    Fight.SelectTarget(Player, Far, 0);
    Same(*this, TEXT("Ring: out of range"), Fight.GetTargetStatus(Player, BowShot), ECombatResult::TargetOutOfRange);
    Fight.SelectTarget(Player, Hidden, 0);
    Same(*this, TEXT("Ring: hidden"), Fight.GetTargetStatus(Player, BowShot), ECombatResult::TargetHidden);
    Fight.SelectTarget(Player, Trader, 0);
    Same(*this, TEXT("Ring: not hostile"), Fight.GetTargetStatus(Player, BowShot), ECombatResult::TargetNotHostile);
    Fight.SelectTarget(Player, Middle, 0);
    Fight.RemoveFromZone(Middle, 0);
    Same(*this, TEXT("Ring: gone"), Fight.GetTargetStatus(Player, BowShot), ECombatResult::TargetGone);

    Same(*this, TEXT("Clear"), Fight.ClearTarget(Player, 0), ECombatResult::Accepted);
    Same(*this, TEXT("Ring: no target"), Fight.GetTargetStatus(Player, BowShot), ECombatResult::NoTarget);

    FCombatEncounter Empty;
    const int32 Alone = Empty.AddPlayer(NewCharacter(Bow), FIntPoint::ZeroValue);
    const int32 Merchant = Empty.AddNonPlayer(Neutral(ECombatantKind::Trader, { 50, 0 }));
    Empty.SelectTarget(Alone, Merchant, 0);
    Same(*this, TEXT("No enemy to cycle to"), Empty.SelectNextEnemy(Alone, 0), ECombatResult::NoTarget);
    TestEqual(TEXT("A failed cycle keeps the selection"), Empty.Find(Alone)->TargetId.Get(0), Merchant);
    return true;
}
}

#endif
