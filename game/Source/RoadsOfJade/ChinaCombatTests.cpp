#include "CombatRules.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::ChinaCombatTests
{
namespace
{
const FName China(TEXT("China"));
const FName Bow(TEXT("Bow"));
const FName Hengdao(TEXT("Hengdao"));
const FName Fire(TEXT("Fire"));
const FName Ice(TEXT("Ice"));
const FName Lightning(TEXT("Lightning"));
const FName BowShot(TEXT("BowShot"));
const FName PinningArrow(TEXT("PinningArrow"));
const FName HengdaoCut(TEXT("HengdaoCut"));
const FName RisingSlash(TEXT("RisingSlash"));
const FName SteadyAim(TEXT("SteadyAim"));
const FName HengdaoGuard(TEXT("HengdaoGuard"));
const FName FireBolt(TEXT("FireBolt"));
const FName FrostGuard(TEXT("FrostGuard"));
const FName Spark(TEXT("Spark"));

FCharacterProfile NewCharacter(const FName Weapon)
{
    FCharacterProfile Character = FCharacterProfile::Create(China).GetValue();
    verify(Character.TryEquipWeapon(Weapon));
    return Character;
}

FName ActiveBuff(const FCombatEncounter& Fight, const int32 Player)
{
    const TOptional<FActiveCombatBuff>& Buff = Fight.Find(Player)->ActiveBuff;
    return Buff.IsSet() ? Buff->AbilityId : NAME_None;
}

constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FChinaAllocationTest, "RoadsOfJade.ChinaCombat.Allocation", TestFlags)

bool FChinaAllocationTest::RunTest(const FString& Parameters)
{
    FCharacterProfile Profile = NewCharacter(Bow);
    Profile.Progress.Level = 30;
    Profile.Progress.Experience = 12345;
    const FName Intellect(TEXT("FixtureIntellect"));
    Profile.Progress.Attributes.Add(Intellect, 25);
    TestEqual(TEXT("Level 30 shares 90 points"), GetChinaMasteryBudget(30), 90);
    TestEqual(TEXT("Level 60 shares 180 points"), GetChinaMasteryBudget(60), 180);
    TestEqual(TEXT("Level 80 shares the regular-level cap"), GetChinaMasteryBudget(80), 180);
    TestEqual(TEXT("Level zero has no budget"), GetChinaMasteryBudget(0), 0);

    TestTrue(TEXT("One weapon and two elements can share the full budget"),
        Profile.TrySetChinaMasteries({ { Bow, 30 } }, { { Fire, 35 }, { Ice, 25 } }));
    TestFalse(TEXT("One point over budget fails"),
        Profile.TrySetChinaMasteries({ { Bow, 31 } }, { { Fire, 35 }, { Ice, 25 } }));
    TestFalse(TEXT("Two weapon lines fail even within budget"),
        Profile.TrySetChinaMasteries({ { Bow, 1 }, { Hengdao, 1 } }, {}));
    TestFalse(TEXT("Three elements fail even within budget"),
        Profile.TrySetChinaMasteries({}, { { Fire, 1 }, { Ice, 1 }, { Lightning, 1 } }));
    TestFalse(TEXT("Unknown weapon line fails"),
        Profile.TrySetChinaMasteries({ { FName(TEXT("FixtureUnknownWeapon")), 1 } }, {}));
    TestFalse(TEXT("Unknown element fails"),
        Profile.TrySetChinaMasteries({}, { { FName(TEXT("FixtureUnknownElement")), 1 } }));
    TestFalse(TEXT("Negative ranks cannot create room for other ranks"),
        Profile.TrySetChinaMasteries({ { Bow, -1 } }, { { Fire, 91 } }));
    TestFalse(TEXT("Zero ranks are not active lines"), Profile.TrySetChinaMasteries({}, { { Fire, 0 } }));
    TestFalse(TEXT("Very large ranks cannot wrap around the budget"),
        Profile.TrySetChinaMasteries({ { Bow, MAX_int32 } }, { { Fire, MAX_int32 }, { Ice, MAX_int32 } }));
    TestEqual(TEXT("Rejections keep the weapon ranks"), Profile.Progress.WeaponMastery.FindRef(Bow), 30);
    TestEqual(TEXT("Rejections keep the element ranks"), Profile.Progress.Elements.FindRef(Ice), 25);
    TestEqual(TEXT("Attributes have a separate budget"), Profile.Progress.Attributes.FindRef(Intellect), 25);
    TestEqual(TEXT("Allocating masteries does not spend experience"), Profile.Progress.Experience, int64{12345});

    Profile.Progress.Level = 60;
    TestTrue(TEXT("The level 60 boundary is usable"),
        Profile.TrySetChinaMasteries({ { Bow, 60 } }, { { Fire, 60 }, { Ice, 60 } }));
    Profile.Progress.Level = 80;
    TestFalse(TEXT("Overlevels cannot buy additional mastery ranks"),
        Profile.TrySetChinaMasteries({ { Bow, 61 } }, { { Fire, 60 }, { Ice, 60 } }));

    // Simulate older or malformed loaded data bypassing the validated respec path.
    Profile.Progress.Elements.Add(Lightning, 1);
    FCombatEncounter Fight;
    const int32 Player = Fight.AddPlayer(Profile, FIntPoint::ZeroValue);
    const TArray<FName> Abilities = Fight.GetAvailableAbilities(Player);
    TestTrue(TEXT("Invalid loaded ranks still allow the equipped starter kit"),
        Abilities == TArray<FName>{ BowShot, PinningArrow });
    TestTrue(TEXT("The server rejects an element from the invalid allocation"),
        Fight.StartAbility(Player, FrostGuard, 0) == ECombatResult::AbilityNotEquipped);
    TestTrue(TEXT("Resetting both allocations is legal"), Profile.TrySetChinaMasteries({}, {}));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FChinaJobsTest, "RoadsOfJade.ChinaCombat.JobsAndArmor", TestFlags)

bool FChinaJobsTest::RunTest(const FString& Parameters)
{
    FCharacterProfile Profile = NewCharacter(Bow);
    Profile.Progress.Level = 30;
    FCombatEncounter Fight;
    const int32 Player = Fight.AddPlayer(Profile, FIntPoint::ZeroValue);
    constexpr EArmorProtection ArmorClasses[] = {
        EArmorProtection::Light, EArmorProtection::Medium, EArmorProtection::Heavy,
    };
    constexpr ECharacterJob Jobs[] = { ECharacterJob::Trader, ECharacterJob::Hunter, ECharacterJob::Thief };
    for (const FName Weapon : { Bow, Hengdao })
    {
        const ECharacterJob PreviousJob = Profile.GetJob();
        TestTrue(TEXT("The same character equips either origin weapon"), Profile.TryEquipWeapon(Weapon));
        TestTrue(TEXT("Either weapon can accompany elemental casting"),
            Profile.TrySetChinaMasteries({ { Weapon, 1 } }, { { Fire, 1 } }));
        TestTrue(TEXT("Changing the weapon and training preserves the current job"), Profile.GetJob() == PreviousJob);
        for (const EArmorProtection Armor : ArmorClasses)
        {
            const ECharacterJob JobBeforeArmor = Profile.GetJob();
            TestTrue(TEXT("Each armor class is available to this build"), Profile.TryEquipArmor(Armor));
            TestTrue(TEXT("Changing armor preserves the current job"), Profile.GetJob() == JobBeforeArmor);
            TestTrue(TEXT("Server accepts this combat loadout"), Fight.UpdatePlayerProfile(Player, Profile, 0));
            const TArray<FName> Before = Fight.GetAvailableAbilities(Player);
            TestEqual(TEXT("Two starter moves, a weapon mastery buff and a spell"), Before.Num(), 4);
            for (const ECharacterJob Job : Jobs)
            {
                TestTrue(TEXT("Any trade job is available to this build"), Profile.TrySelectJob(Job));
                TestTrue(TEXT("The requested job is selected"), Profile.GetJob() == Job);
                Fight.UpdatePlayerProfile(Player, Profile, 0);
                TestTrue(TEXT("The job does not change the combat kit"), Fight.GetAvailableAbilities(Player) == Before);
                TestEqual(TEXT("The job does not change the weapon"), Profile.GetWeapon(), Weapon);
                TestTrue(TEXT("The job does not change the armor"), Profile.GetArmor().GetValue() == Armor);
                TestEqual(TEXT("The job does not change the spell rank"), Profile.Progress.Elements.FindRef(Fire), 1);
            }
        }
        TestTrue(TEXT("The last selected job is stored"), Profile.GetJob() == ECharacterJob::Thief);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FChinaSoloTest, "RoadsOfJade.ChinaCombat.SoloWeaponChoices", TestFlags)

bool FChinaSoloTest::RunTest(const FString& Parameters)
{
    const FNonPlayerSetup Opponent{ ECombatantKind::Enemy, { 1200, 0 }, 32, 9, 250, 1000 };
    FCombatEncounter Ranged;
    const int32 Archer = Ranged.AddPlayer(NewCharacter(Bow), FIntPoint::ZeroValue);
    const int32 RangedOpponent = Ranged.AddNonPlayer(Opponent);
    Ranged.SelectTarget(Archer, RangedOpponent, 0);
    TestTrue(TEXT("The archer can begin a shot at 12 metres"),
        Ranged.StartAbility(Archer, BowShot, 0) == ECombatResult::Accepted);
    Ranged.MoveCombatant(Archer, { 100, 0 }, 500);
    TestTrue(TEXT("Moving interrupts the aimed shot"),
        Ranged.GetEvents().Last().Reason == ECombatResult::CasterMoved);
    TestTrue(TEXT("The quick arrow lands between movements"),
        Ranged.StartAbility(Archer, PinningArrow, 1000) == ECombatResult::Accepted);
    TestEqual(TEXT("The quick arrow deals 10 damage immediately"), Ranged.Find(RangedOpponent)->Health, 22);
    Ranged.MoveCombatant(Archer, { 200, 0 }, 1200);
    Ranged.StartAbility(Archer, BowShot, 2000);
    Ranged.StartAbility(Archer, BowShot, 3500);
    Ranged.AdvanceTo(5000);
    TestEqual(TEXT("Bow defeats the opponent at distance"), Ranged.Find(RangedOpponent)->Health, 0);
    TestEqual(TEXT("The ranged victory resolves at five seconds"), Ranged.GetEvents().Last().TimeMs, int64{5000});
    TestEqual(TEXT("The archer remains outside the enemy's attack range"), Ranged.Find(Archer)->Health, 100);

    FCombatEncounter Close;
    const int32 Blade = Close.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
    const int32 CloseOpponent = Close.AddNonPlayer(Opponent);
    Close.SelectTarget(Blade, CloseOpponent, 0);
    TestTrue(TEXT("The same 12 metres is too far for Rising Slash"),
        Close.GetTargetStatus(Blade, RisingSlash) == ECombatResult::TargetOutOfRange);
    Close.MoveCombatant(Blade, { 950, 0 }, 1000);
    TestTrue(TEXT("At 2.5 metres the blade commits to a half-second heavy cut"),
        Close.StartAbility(Blade, RisingSlash, 1000) == ECombatResult::Accepted);
    Close.AdvanceTo(1500);
    TestEqual(TEXT("Rising Slash removes 22 health"), Close.Find(CloseOpponent)->Health, 10);
    TestTrue(TEXT("An instant cut finishes the opponent in reach"),
        Close.StartAbility(Blade, HengdaoCut, 2500) == ECombatResult::Accepted);
    TestEqual(TEXT("Blade defeats the same opponent up close"), Close.Find(CloseOpponent)->Health, 0);
    TestEqual(TEXT("The close-range victory resolves at 2.5 seconds"), Close.GetEvents().Last().TimeMs, int64{2500});
    TestEqual(TEXT("The blade user has traded one return hit for the close-range fight"), Close.Find(Blade)->Health, 91);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FChinaArmorTest, "RoadsOfJade.ChinaCombat.ArmorTrial", TestFlags)

bool FChinaArmorTest::RunTest(const FString& Parameters)
{
    FCharacterProfile Profile = NewCharacter(Hengdao);
    Profile.Progress.Level = 30;
    TestTrue(TEXT("The test caster learns Fire"), Profile.TrySetChinaMasteries({}, { { Fire, 1 } }));
    const struct { EArmorProtection Armor; int64 SurvivalMs; int32 Damage; } Expected[] = {
        { EArmorProtection::Light, 6000, 72 },
        { EArmorProtection::Medium, 7000, 63 },
        { EArmorProtection::Heavy, 9000, 54 },
    };
    // The probe compared armor at the prototype's flat 100 health.
    FCombatRules FlatHealth = GetBaseCombatRules();
    FlatHealth.PlayerHealthPerLevel = 0;
    for (const auto& Result : Expected)
    {
        Profile.TryEquipArmor(Result.Armor);
        const auto RunFight = [this, &Profile, &FlatHealth]()
        {
            FCombatEncounter Fight(FlatHealth);
            const int32 Player = Fight.AddPlayer(Profile, FIntPoint::ZeroValue);
            const int32 Enemy = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 600, 20, 250, 1000 });
            Fight.SelectTarget(Player, Enemy, 0);
            for (int64 AtMs = 0; AtMs < 3000; AtMs += 1000)
            {
                TestTrue(TEXT("Identical Fire Bolt schedule is accepted"),
                    Fight.StartAbility(Player, FireBolt, AtMs) == ECombatResult::Accepted);
            }
            Fight.AdvanceTo(10000);
            return Fight.GetEvents();
        };
        const TArray<FCombatEvent> Events = RunFight();
        TestTrue(TEXT("Repeating a trial reproduces all hits and their timestamps"), RunFight() == Events);
        int32 SpellDamage = 0;
        int32 SpellHits = 0;
        int64 SurvivalMs = -1;
        for (const FCombatEvent& Event : Events)
        {
            if (Event.Type == ECombatEventType::Hit && Event.AbilityId == FireBolt)
            {
                SpellDamage += Event.Amount;
                ++SpellHits;
            }
            if (Event.Type == ECombatEventType::Defeated && Event.TargetId == 1)
            {
                SurvivalMs = Event.TimeMs;
            }
        }
        AddInfo(FString::Printf(TEXT("Armor=%d survival=%lld ms Fire Bolt hits=%d damage=%d"),
            static_cast<int32>(Result.Armor), SurvivalMs, SpellHits, SpellDamage));
        TestEqual(TEXT("Time to defeat from encounter start"), SurvivalMs, Result.SurvivalMs);
        TestEqual(TEXT("Spell output compares the same three casts"), SpellHits, 3);
        TestEqual(TEXT("Total Fire Bolt damage"), SpellDamage, Result.Damage);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FChinaBuffTest, "RoadsOfJade.ChinaCombat.BuffLifecycle", TestFlags)

bool FChinaBuffTest::RunTest(const FString& Parameters)
{
    FCharacterProfile Profile = NewCharacter(Bow);
    Profile.Progress.Level = 30;
    TestTrue(TEXT("Initial training"), Profile.TrySetChinaMasteries({ { Bow, 1 } }, { { Fire, 1 }, { Ice, 1 } }));
    FCombatEncounter Fight;
    const int32 Player = Fight.AddPlayer(Profile, FIntPoint::ZeroValue);
    const int32 Enemy = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 600, 16, 250, 3000 });
    TestTrue(TEXT("An enemy cannot issue a buff command"),
        Fight.StartAbility(Enemy, SteadyAim, 0) == ECombatResult::UnknownCaster);
    TestTrue(TEXT("A self buff needs no enemy selection"),
        Fight.StartAbility(Player, SteadyAim, 0) == ECombatResult::Accepted);
    TestEqual(TEXT("Steady Aim is active"), ActiveBuff(Fight, Player), SteadyAim);
    TestEqual(TEXT("The buff event targets the player"), Fight.GetEvents().Last().TargetId, Player);
    Fight.SelectTarget(Player, Enemy, 1000);
    Fight.StartAbility(Player, BowShot, 1000);
    Fight.AdvanceTo(2500);
    TestEqual(TEXT("Steady Aim boosts Bow Shot from 14 to 17"), Fight.GetEvents().Last().Amount, 17);
    TestTrue(TEXT("Frost Guard replaces the weapon buff"),
        Fight.StartAbility(Player, FrostGuard, 2500) == ECombatResult::Accepted);
    TestEqual(TEXT("The self-buff slot now holds Frost Guard"), ActiveBuff(Fight, Player), FrostGuard);
    TestEqual(TEXT("The enemy selection is still locked to the enemy"), Fight.Find(Player)->TargetId.Get(0), Enemy);
    Profile.TryEquipWeapon(Hengdao);
    Fight.UpdatePlayerProfile(Player, Profile, 3000);
    TestEqual(TEXT("An allowed elemental buff survives a weapon switch"), ActiveBuff(Fight, Player), FrostGuard);
    TestTrue(TEXT("Training on the unequipped weapon grants no action"),
        Fight.StartAbility(Player, SteadyAim, 3500) == ECombatResult::AbilityNotEquipped);
    TestTrue(TEXT("An untrained element grants no action"),
        Fight.StartAbility(Player, Spark, 3500) == ECombatResult::AbilityNotEquipped);
    TestTrue(TEXT("Fire Bolt starts before respec"),
        Fight.StartAbility(Player, FireBolt, 3500) == ECombatResult::Accepted);
    Profile.TrySetChinaMasteries({ { Hengdao, 1 } }, { { Ice, 1 } });
    Fight.UpdatePlayerProfile(Player, Profile, 3750);
    TestTrue(TEXT("Removing Fire cancels its pending cast"), Fight.GetEvents().Last().Reason == ECombatResult::LoadoutChanged);
    TestEqual(TEXT("Still-trained Ice survives the respec"), ActiveBuff(Fight, Player), FrostGuard);
    TestTrue(TEXT("The new trained line can use its weapon guard"),
        Fight.StartAbility(Player, HengdaoGuard, 4500) == ECombatResult::Accepted);
    TestEqual(TEXT("The new buff replaces Frost Guard"), ActiveBuff(Fight, Player), HengdaoGuard);
    Profile.TryEquipWeapon(Bow);
    Fight.UpdatePlayerProfile(Player, Profile, 4800);
    TestEqual(TEXT("Unequipping Hengdao removes its guard"), ActiveBuff(Fight, Player), NAME_None);
    Profile.TryEquipWeapon(Hengdao);
    Fight.UpdatePlayerProfile(Player, Profile, 5000);
    TestEqual(TEXT("Re-equipping cannot restore a removed buff"), ActiveBuff(Fight, Player), NAME_None);
    TestEqual(TEXT("The removed Fire cast never hit"), Fight.Find(Enemy)->Health, 583);

    TestTrue(TEXT("The original Frost Guard cooldown expires"),
        Fight.StartAbility(Player, FrostGuard, 14500) == ECombatResult::Accepted);
    const int32 Health = Fight.Find(Player)->Health;
    Fight.RemoveFromZone(Player, 14600);
    TestTrue(TEXT("A disconnected combatant cannot act"),
        Fight.StartAbility(Player, HengdaoCut, 14600) == ECombatResult::UnknownCaster);
    TestFalse(TEXT("The reconnect path refuses an enemy"), Fight.ReconnectPlayer(Enemy, Profile, 14600));
    TestTrue(TEXT("The same server combatant reconnects"), Fight.ReconnectPlayer(Player, Profile, 14900));
    TestFalse(TEXT("A duplicate reconnect is refused"), Fight.ReconnectPlayer(Player, Profile, 14900));
    TestEqual(TEXT("An eligible buff survives reconnect"), ActiveBuff(Fight, Player), FrostGuard);
    TestEqual(TEXT("Reconnect does not heal"), Fight.Find(Player)->Health, Health);
    TestTrue(TEXT("Reconnect cannot reset the original ability cooldown"),
        Fight.StartAbility(Player, FrostGuard, 15500) == ECombatResult::AbilityCooldown);
    Fight.AdvanceTo(17500);
    TestEqual(TEXT("Frost Guard halves the incoming hit"), Fight.GetEvents().Last().Amount, 8);
    Fight.AdvanceTo(20500);
    TestEqual(TEXT("The hit at the original expiry receives no buff mitigation"), Fight.GetEvents().Last().Amount, 16);
    TestEqual(TEXT("The buff expires at the original time"), ActiveBuff(Fight, Player), NAME_None);
    Fight.RemoveFromZone(Enemy, 20500);

    TestTrue(TEXT("Frost Guard can be applied again"),
        Fight.StartAbility(Player, FrostGuard, 26500) == ECombatResult::Accepted);
    Fight.RemoveFromZone(Player, 26600);
    Profile.TrySetChinaMasteries({ { Hengdao, 1 } }, { { Lightning, 1 } });
    TestTrue(TEXT("The current profile is reapplied on login"), Fight.ReconnectPlayer(Player, Profile, 26700));
    TestEqual(TEXT("An unlearned elemental buff is removed on login"), ActiveBuff(Fight, Player), NAME_None);
    TestTrue(TEXT("The removed Ice ability is refused"),
        Fight.StartAbility(Player, FrostGuard, 27500) == ECombatResult::AbilityNotEquipped);

    Profile.TrySetChinaMasteries({ { Hengdao, 1 } }, { { Ice, 1 } });
    Fight.UpdatePlayerProfile(Player, Profile, 38500);
    TestTrue(TEXT("Can train and cast Frost Guard again"),
        Fight.StartAbility(Player, FrostGuard, 38500) == ECombatResult::Accepted);
    Fight.RemoveFromZone(Player, 38600);
    TestTrue(TEXT("Can reconnect after the buff's expiry"), Fight.ReconnectPlayer(Player, Profile, 44500));
    TestEqual(TEXT("An expired buff cannot resume"), ActiveBuff(Fight, Player), NAME_None);

    TestTrue(TEXT("Frost Guard is still available after a valid relog"),
        Fight.StartAbility(Player, FrostGuard, 50500) == ECombatResult::Accepted);
    Profile.TrySetChinaMasteries({ { Hengdao, 1 } }, { { Lightning, 1 } });
    Fight.UpdatePlayerProfile(Player, Profile, 50600);
    TestEqual(TEXT("A live respec immediately clears an unlearned buff"), ActiveBuff(Fight, Player), NAME_None);
    return true;
}
}

#endif
