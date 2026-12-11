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
    const int32 Distant = Fight.AddNonPlayer(Enemy({ 5000, 0 }, 100));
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
            State += FString::Printf(TEXT("%d:%d/%d/%lld/%d;"), Id, C.Health, C.Focus, C.GlobalReadyMs, C.bCasting);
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
    Fight.SelectTarget(Player, Distant, 0);
    Rejects(TEXT("Out of range"), Player, BowShot, ECombatResult::TargetOutOfRange);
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
    Rejects(TEXT("Repeated press while casting"), Player, BowShot, ECombatResult::AlreadyCasting);
    Fight.AdvanceTo(1500);
    TestEqual(TEXT("One press lands one hit"), Fight.Find(Target)->Health, 86);

    Same(*this, TEXT("Instant ability"), Fight.StartAbility(Player, PinningArrow, 1500), ECombatResult::Accepted);
    Fight.AdvanceTo(1600);
    Rejects(TEXT("Global cooldown"), Player, BowShot, ECombatResult::GlobalCooldown);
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
    Same(*this, TEXT("The global cooldown still runs"), Fight.StartAbility(Player, BowShot, 900),
        ECombatResult::GlobalCooldown);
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
