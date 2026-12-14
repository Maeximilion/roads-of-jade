#include "CombatRules.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::EncounterTests
{
namespace
{
const FName China(TEXT("China"));
const FName Bow(TEXT("Bow"));
const FName Hengdao(TEXT("Hengdao"));
const FName BowShot(TEXT("BowShot"));
const FName HengdaoCut(TEXT("HengdaoCut"));
const FName RisingSlash(TEXT("RisingSlash"));
const FName FieldRat(TEXT("FieldRat"));
const FName RoadBandit(TEXT("RoadBandit"));
const FName Ershu(TEXT("Ershu"));
const FName Dummy(TEXT("Dummy"));
const FName Brute(TEXT("Brute"));
const FName Post(TEXT("Post"));
const FName Coin(TEXT("Coin"));
const FName HealthPotion1(TEXT("HealthPotion1"));
const FName HealthPotion2(TEXT("HealthPotion2"));
const FName HealthGrain(TEXT("HealthGrain"));
const FName VigorGrain(TEXT("VigorGrain"));
const FName RegenerationPotion(TEXT("RegenerationPotion"));

constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

FCharacterProfile NewCharacter(const FName Weapon, const int32 Level = 12)
{
    FCharacterProfile Character = FCharacterProfile::Create(China).GetValue();
    verify(Character.TryEquipWeapon(Weapon));
    Character.Progress.Level = Level;
    return Character;
}

FSpawnZone Zone(const FName Family, const int32 Level, const TArray<FIntPoint>& Candidates, const int32 MaxActive = 1,
    const bool bUnique = false)
{
    FSpawnZone Result;
    Result.Family = Family;
    Result.Level = Level;
    Result.bUnique = bUnique;
    Result.Candidates = Candidates;
    Result.MaxActive = MaxActive;
    return Result;
}

FSpawnRates Rates(const int32 Champion, const int32 Giant, const int32 PartyBase, const int32 PartyArmed = 0)
{
    FSpawnRates Result;
    Result.ChampionPermille = Champion;
    Result.GiantPermille = Giant;
    Result.PartyBasePermille = PartyBase;
    Result.PartyArmedPermille = PartyArmed;
    return Result;
}

// The China content with spawn rates fixed by the test.
FEncounterContent ChinaWith(const FSpawnRates& SpawnRates)
{
    FEncounterContent Content = GetChinaEncounterContent();
    Content.Rates = SpawnRates;
    return Content;
}

// Fragile families with the China loot rows, a brute for group fights and a harmless post for claim timing.
FEncounterContent TrainingContent(const FSpawnRates& SpawnRates = Rates(0, 0, 0))
{
    FEncounterContent Content;
    Content.Families = {
        { Dummy, 1, 0, 250, 2000, 0, 0, 10 },
        { Ershu, 1, 0, 250, 2000, 0, 0, 60 },
        { Brute, 300, 10, 250, 2000, 0, 3000, 100 },
        { Post, 36, 0, 250, 2000, 0, 3000, 10 },
    };
    Content.Loot = GetChinaEncounterContent().Loot;
    Content.Rates = SpawnRates;
    return Content;
}

// Cuts once per second from AtMs until the enemy falls.
void CutUntilDefeated(FCombatEncounter& Fight, const int32 Player, const int32 Enemy, int64& AtMs)
{
    Fight.SelectTarget(Player, Enemy, AtMs);
    for (int32 Press = 0; Press < 60 && !Fight.Find(Enemy)->IsDefeated(); ++Press, AtMs += 1000)
    {
        Fight.StartAbility(Player, HengdaoCut, AtMs);
    }
}

int32 CountItem(const FCombatEncounter& Fight, const int32 Owner, const FName Item)
{
    int32 Quantity = 0;
    for (const FLootDrop& Drop : Fight.GetDrops())
    {
        Quantity += Drop.OwnerId == Owner && Drop.Item == Item ? Drop.Quantity : 0;
    }
    return Quantity;
}

const FLootDrop* FindDrop(const FCombatEncounter& Fight, const int32 Owner, const FName Item)
{
    return Fight.GetDrops().FindByPredicate(
        [Owner, Item](const FLootDrop& Drop) { return Drop.OwnerId == Owner && Drop.Item == Item; });
}

int32 ExperienceOf(const FCombatEncounter& Fight, const int32 Player)
{
    int32 Amount = 0;
    for (const FExperienceGrant& Grant : Fight.GetExperienceGrants())
    {
        Amount += Grant.PlayerId == Player ? Grant.Amount : 0;
    }
    return Amount;
}

void Same(FAutomationTestBase& Test, const TCHAR* What, const ECombatResult Actual, const ECombatResult Expected)
{
    Test.TestEqual(What, static_cast<int32>(Actual), static_cast<int32>(Expected));
}

// A strong enemy next to the player; the player's cut at AtMs pulls it, it hits every second, and it leaves after Hits.
void TakeHits(FCombatEncounter& Fight, const int32 Player, const int32 Hits, int64& AtMs)
{
    const FIntPoint Where = Fight.Find(Player)->PositionCm + FIntPoint(100, 0);
    const int32 Attacker = Fight.AddNonPlayer({ ECombatantKind::Enemy, Where, 10000, 50, 250, 1000 });
    Fight.SelectTarget(Player, Attacker, AtMs);
    Fight.StartAbility(Player, HengdaoCut, AtMs);
    AtMs += Hits * 1000;
    Fight.RemoveFromZone(Attacker, AtMs);
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEncounterTierDataTest, "RoadsOfJade.Encounter.TierData", TestFlags)

bool FEncounterTierDataTest::RunTest(const FString& Parameters)
{
    // Catalog targets: unlock level and health, damage, size and experience in percent of Normal.
    const struct { EEncounterTier Tier; const TCHAR* Id; int32 Unlock, Health, Damage, Size, Experience; } Targets[] = {
        { EEncounterTier::Normal, TEXT("Normal"), 1, 100, 100, 100, 100 },
        { EEncounterTier::Champion, TEXT("Champion"), 10, 200, 100, 150, 200 },
        { EEncounterTier::Giant, TEXT("Giant"), 11, 2000, 150, 300, 1500 },
        { EEncounterTier::Party, TEXT("Party"), 10, 1000, 120, 100, 750 },
        { EEncounterTier::PartyChampion, TEXT("PartyChampion"), 20, 2000, 120, 150, 1500 },
        { EEncounterTier::PartyGiant, TEXT("PartyGiant"), 30, 20000, 120, 300, 11250 },
    };
    for (const auto& Target : Targets)
    {
        const FEncounterTierRules& Rules = GetTierRules(Target.Tier);
        TestEqual(TEXT("Stable tier ID"), Rules.Id, FName(Target.Id));
        TestEqual(FString::Printf(TEXT("%s unlock level"), Target.Id), Rules.UnlockLevel, Target.Unlock);
        TestEqual(FString::Printf(TEXT("%s health"), Target.Id), Rules.HealthPercent, Target.Health);
        TestEqual(FString::Printf(TEXT("%s damage"), Target.Id), Rules.DamagePercent, Target.Damage);
        TestEqual(FString::Printf(TEXT("%s size"), Target.Id), Rules.SizePercent, Target.Size);
        TestEqual(FString::Printf(TEXT("%s experience"), Target.Id), Rules.ExperiencePercent, Target.Experience);
    }

    // Default spawn rates over many rolls: Champion about 8.4%, Giant about 1.5%, party enemies about 0.5%
    // for everyone and about 49.5% on an armed spawn point.
    const FSpawnRates Defaults;
    const auto Count = [&Defaults](const bool bArmed, const int32 Level, TFunctionRef<bool(EEncounterTier)> Match)
    {
        FRandomStream Random(7);
        int32 Hits = 0;
        for (int32 Index = 0; Index < 100000; ++Index)
        {
            Hits += Match(RollSpawnTier(Level, bArmed, Defaults, Random).Tier) ? 1 : 0;
        }
        return Hits;
    };
    const auto Is = [](const EEncounterTier Expected) { return [Expected](const EEncounterTier Tier) { return Tier == Expected; }; };
    const auto IsParty = [](const EEncounterTier Tier)
    {
        return Tier == EEncounterTier::Party || Tier == EEncounterTier::PartyChampion || Tier == EEncounterTier::PartyGiant;
    };
    const int32 Champions = Count(false, 30, Is(EEncounterTier::Champion));
    const int32 Giants = Count(false, 30, Is(EEncounterTier::Giant));
    const int32 BaseParty = Count(false, 30, IsParty);
    const int32 ArmedParty = Count(true, 30, IsParty);
    const int32 ArmedPartyGiants = Count(true, 30, Is(EEncounterTier::PartyGiant));
    AddInfo(FString::Printf(TEXT("per 100000: champion %d, giant %d, party %d, armed party %d, armed party giant %d"),
        Champions, Giants, BaseParty, ArmedParty, ArmedPartyGiants));
    TestTrue(TEXT("Champion about 8.4%"), 7900 <= Champions && Champions <= 8900);
    TestTrue(TEXT("Giant about 1.5%"), 1250 <= Giants && Giants <= 1750);
    TestTrue(TEXT("Party enemies about 0.5% for everyone"), 380 <= BaseParty && BaseParty <= 620);
    TestTrue(TEXT("Party enemies about 49.5% on an armed spawn point"), 48500 <= ArmedParty && ArmedParty <= 50500);
    TestTrue(TEXT("Party Giants about 0.74% on an armed spawn point"), 600 <= ArmedPartyGiants && ArmedPartyGiants <= 900);
    TestEqual(TEXT("No party enemy below level 10"), Count(true, 9, IsParty), 0);
    TestEqual(TEXT("No Giant at level 10"), Count(false, 10, Is(EEncounterTier::Giant)), 0);
    TestEqual(TEXT("Only Normal enemies below level 10"), Count(true, 9, Is(EEncounterTier::Normal)), 100000);

    // A tier locked at the level falls back to the next lower one; the party roll still disarms.
    const struct { FSpawnRates Rates; int32 Level; EEncounterTier Expected; } Fallbacks[] = {
        { Rates(0, 1000, 1000), 9, EEncounterTier::Normal },
        { Rates(0, 1000, 1000), 10, EEncounterTier::Champion },
        { Rates(0, 1000, 1000), 11, EEncounterTier::Giant },
        { Rates(0, 1000, 1000), 30, EEncounterTier::PartyGiant },
        { Rates(1000, 0, 1000), 15, EEncounterTier::Champion },
        { Rates(1000, 0, 1000), 20, EEncounterTier::PartyChampion },
        { Rates(0, 0, 1000), 9, EEncounterTier::Normal },
        { Rates(0, 0, 1000), 10, EEncounterTier::Party },
    };
    for (const auto& Case : Fallbacks)
    {
        FRandomStream Random(1);
        const FSpawnRoll Roll = RollSpawnTier(Case.Level, false, Case.Rates, Random);
        TestEqual(FString::Printf(TEXT("Tier at level %d"), Case.Level), Roll.Tier, Case.Expected);
        TestTrue(TEXT("The party roll succeeded"), Roll.bPartyRolled);
    }

    // Spawned stats from the China families.
    const struct { FName Family; FSpawnRates Rates; int32 Level; bool bUnique; int32 Health, Damage, Experience; FName Loot; } Spawns[] = {
        { FieldRat, Rates(0, 0, 0), 12, false, 60, 8, 10, FName(TEXT("Normal")) },
        { FieldRat, Rates(1000, 0, 0), 12, false, 120, 8, 20, FName(TEXT("Champion")) },
        { FieldRat, Rates(0, 1000, 0), 12, false, 1200, 12, 150, FName(TEXT("Giant")) },
        { RoadBandit, Rates(0, 0, 1000), 12, false, 700, 10, 90, FName(TEXT("Party")) },
        { RoadBandit, Rates(1000, 0, 1000), 20, false, 1400, 10, 180, FName(TEXT("PartyChampion")) },
        { RoadBandit, Rates(0, 1000, 1000), 30, false, 14000, 10, 1350, FName(TEXT("PartyGiant")) },
        { Ershu, Rates(1000, 1000, 1000), 1, true, 150, 10, 60, Ershu },
    };
    for (const auto& Spawn : Spawns)
    {
        const FEncounterContent Content = ChinaWith(Spawn.Rates);
        FCombatEncounter Fight(GetBaseCombatRules(), Content);
        const TArray<int32> Ids = Fight.AddSpawnZone(Zone(Spawn.Family, Spawn.Level, { { 0, 0 } }, 1, Spawn.bUnique));
        if (!TestEqual(TEXT("The zone spawns"), Ids.Num(), 1))
        {
            continue;
        }
        const FCombatant& Enemy = *Fight.Find(Ids[0]);
        TestEqual(TEXT("Scaled health"), Enemy.MaxHealth, Spawn.Health);
        TestEqual(TEXT("Scaled damage"), Enemy.AttackDamage, Spawn.Damage);
        TestEqual(TEXT("Scaled experience"), Enemy.Experience, Spawn.Experience);
        TestEqual(TEXT("Loot profile"), Enemy.LootProfile, Spawn.Loot);
    }

    FCombatEncounter Checks;
    const TArray<FIntPoint> Two = { { 0, 0 }, { 500, 0 } };
    TestTrue(TEXT("An unknown family is refused"), Checks.AddSpawnZone(Zone(FName(TEXT("FixtureUnknown")), 10, Two)).IsEmpty());
    TestTrue(TEXT("Level 0 is refused"), Checks.AddSpawnZone(Zone(FieldRat, 0, Two)).IsEmpty());
    TestTrue(TEXT("Duplicate places count once"), Checks.AddSpawnZone(Zone(FieldRat, 10, { { 0, 0 }, { 0, 0 } }, 2)).IsEmpty());
    TestTrue(TEXT("More active enemies than places are refused"), Checks.AddSpawnZone(Zone(FieldRat, 10, Two, 3)).IsEmpty());
    TestTrue(TEXT("A zone without active enemies is refused"), Checks.AddSpawnZone(Zone(FieldRat, 10, Two, 0)).IsEmpty());
    const TArray<int32> Pair = Checks.AddSpawnZone(Zone(FieldRat, 10, Two, 2));
    if (TestEqual(TEXT("Two enemies spawn"), Pair.Num(), 2))
    {
        TestNotEqual(TEXT("Two active enemies take different places"), Checks.Find(Pair[0])->HomeCm, Checks.Find(Pair[1])->HomeCm);
    }

    // Data-driven loot scaling: coins per tier and level band, plus each tier's guaranteed items.
    const struct { FName Family; FSpawnRates Rates; int32 Level; bool bUnique; int32 Coins; const TCHAR* Guaranteed; } Cases[] = {
        { Dummy, Rates(0, 0, 0), 1, false, 10, nullptr },
        { Dummy, Rates(0, 0, 0), 29, false, 10, nullptr },
        { Dummy, Rates(0, 0, 0), 30, false, 20, nullptr },
        { Dummy, Rates(0, 0, 0), 54, false, 20, nullptr },
        { Dummy, Rates(0, 0, 0), 55, false, 30, nullptr },
        { Dummy, Rates(0, 0, 0), 80, false, 30, nullptr },
        { Dummy, Rates(1000, 0, 0), 10, false, 30, TEXT("CommonMaterial") },
        { Dummy, Rates(0, 1000, 0), 11, false, 80, TEXT("LargeMaterial") },
        { Dummy, Rates(0, 0, 1000), 10, false, 40, nullptr },
        { Dummy, Rates(1000, 0, 1000), 20, false, 100, TEXT("UncommonItem") },
        { Dummy, Rates(0, 1000, 1000), 30, false, 400, TEXT("RareMaterial") },
        { Dummy, Rates(0, 1000, 1000), 80, false, 600, TEXT("RareMaterial") },
        { Ershu, Rates(0, 0, 0), 1, true, 50, TEXT("ErshuKeepsakeFragment") },
    };
    for (const auto& Case : Cases)
    {
        const FEncounterContent Content = TrainingContent(Case.Rates);
        FCombatEncounter Fight(GetBaseCombatRules(), Content, 7);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        const TArray<int32> Ids = Fight.AddSpawnZone(Zone(Case.Family, Case.Level, { { 100, 0 } }, 1, Case.bUnique));
        if (!TestEqual(TEXT("The loot case spawns"), Ids.Num(), 1))
        {
            continue;
        }
        int64 AtMs = 0;
        CutUntilDefeated(Fight, Player, Ids[0], AtMs);
        const FString What = FString::Printf(TEXT("tier %d at level %d"), static_cast<int32>(Fight.Find(Ids[0])->Tier), Case.Level);
        TestEqual(FString::Printf(TEXT("Coins for %s"), *What), CountItem(Fight, Player, Coin), Case.Coins);
        if (Case.Guaranteed)
        {
            TestEqual(FString::Printf(TEXT("Guaranteed item for %s"), *What), CountItem(Fight, Player, FName(Case.Guaranteed)), 1);
        }
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEncounterSoloTest, "RoadsOfJade.Encounter.SoloLifecycle", TestFlags)

bool FEncounterSoloTest::RunTest(const FString& Parameters)
{
    const FEncounterContent Content = ChinaWith(Rates(0, 0, 0));
    FCombatEncounter Fight(GetBaseCombatRules(), Content, 3);
    const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
    const TArray<int32> Ids = Fight.AddSpawnZone(Zone(FieldRat, 12, { { 400, 0 } }));
    if (!TestEqual(TEXT("A field rat spawns in Huayin"), Ids.Num(), 1))
    {
        return false;
    }
    const int32 Rat = Ids[0];
    TestEqual(TEXT("The spawn is announced with the tier ID"), Fight.GetEvents().Last().AbilityId, FName(TEXT("Normal")));
    TestEqual(TEXT("A level 12 character has 320 health"), Fight.Find(Player)->MaxHealth, 320);

    // Aggro and chase: the first hit pulls the rat, which follows the retreating player.
    Fight.SelectTarget(Player, Rat, 0);
    Same(*this, TEXT("Four metres is too far for a cut"), Fight.StartAbility(Player, HengdaoCut, 0), ECombatResult::TargetOutOfRange);
    Fight.MoveCombatant(Player, { 150, 0 }, 500);
    Same(*this, TEXT("The first cut lands"), Fight.StartAbility(Player, HengdaoCut, 1000), ECombatResult::Accepted);
    TestEqual(TEXT("The first hitter holds aggro"), Fight.Find(Rat)->AggroId.Get(0), Player);
    TestEqual(TEXT("The first hitter holds the loot claim"), Fight.Find(Rat)->ClaimId, Player);
    Fight.MoveCombatant(Player, { -500, 0 }, 1500);
    Fight.AdvanceTo(3000);
    TestTrue(TEXT("The rat closes to attack range"), Fight.Find(Rat)->PositionCm.X < -200);
    TestEqual(TEXT("The rat's first bite lands after the chase"), Fight.Find(Player)->Health, 312);

    // Leash: running far from the rat's place returns it to its initial state.
    Fight.MoveCombatant(Player, { -3000, 0 }, 3500);
    Fight.AdvanceTo(5000);
    TestEqual(TEXT("The reset is logged"), Fight.GetEvents().Last().Type, ECombatEventType::Reset);
    TestEqual(TEXT("The rat is back at its place"), Fight.Find(Rat)->PositionCm, FIntPoint(400, 0));
    TestEqual(TEXT("The rat is back at full health"), Fight.Find(Rat)->Health, 60);
    TestEqual(TEXT("A reset starts a new life"), Fight.Find(Rat)->Life, 2);
    TestEqual(TEXT("A reset clears the claim"), Fight.Find(Rat)->ClaimId, 0);
    TestTrue(TEXT("A reset clears the hate"), Fight.Find(Rat)->Hate.IsEmpty());

    // Regeneration every 4 s: nothing in a tick after a move, 0.8% standing, 8% sitting after the posture change.
    TestEqual(TEXT("The tick after a move restores nothing"), Fight.Find(Player)->Health, 312);
    Fight.AdvanceTo(8000);
    TestEqual(TEXT("Standing still restores 0.8% of 320"), Fight.Find(Player)->Health, 314);
    Same(*this, TEXT("The player sits down"), Fight.Sit(Player, 11000), ECombatResult::Accepted);
    Same(*this, TEXT("Sitting twice is refused"), Fight.Sit(Player, 11000), ECombatResult::AlreadySeated);
    Same(*this, TEXT("No ability while seated"), Fight.StartAbility(Player, HengdaoCut, 11500), ECombatResult::Seated);
    Fight.AdvanceTo(12000);
    TestEqual(TEXT("A tick during the posture change restores nothing"), Fight.Find(Player)->Health, 314);
    Fight.AdvanceTo(16000);
    TestEqual(TEXT("Sitting restores 8% of 320, capped at the maximum"), Fight.Find(Player)->Health, 320);
    Same(*this, TEXT("The player stands up"), Fight.Stand(Player, 16500), ECombatResult::Accepted);
    Same(*this, TEXT("Standing twice is refused"), Fight.Stand(Player, 16500), ECombatResult::NotSeated);
    Same(*this, TEXT("No ability while standing up"), Fight.StartAbility(Player, HengdaoCut, 17000), ECombatResult::Seated);

    // Potions: commands the server refuses.
    Same(*this, TEXT("No potion yet"), Fight.UsePotion(Player, HealthPotion1, 18000), ECombatResult::NoPotion);
    Same(*this, TEXT("An unknown potion is refused"), Fight.UsePotion(Player, FName(TEXT("FixtureElixir")), 18000),
        ECombatResult::UnknownItem);
    TestFalse(TEXT("The server refuses a negative potion count"), Fight.SetPotions(Player, HealthPotion1, -1));
    TestFalse(TEXT("The server refuses an unknown potion"), Fight.SetPotions(Player, FName(TEXT("FixtureElixir")), 1));
    TestFalse(TEXT("Enemies carry no potions"), Fight.SetPotions(Rat, HealthPotion1, 2));
    TestTrue(TEXT("The server grants potions"), Fight.SetPotions(Player, HealthPotion1, 2) && Fight.SetPotions(Player, HealthPotion2, 1));
    Same(*this, TEXT("A potion at full health is refused"), Fight.UsePotion(Player, HealthPotion1, 18000), ECombatResult::HealthFull);
    Same(*this, TEXT("A potion above the player's level is refused"), Fight.UsePotion(Player, HealthPotion2, 18000),
        ECombatResult::LevelTooLow);
    Same(*this, TEXT("An enemy cannot drink"), Fight.UsePotion(Rat, HealthPotion1, 18000), ECombatResult::UnknownCaster);

    // The kill.
    Fight.MoveCombatant(Player, { 150, 0 }, 20000);
    int64 AtMs = 20000;
    CutUntilDefeated(Fight, Player, Rat, AtMs);
    if (!TestTrue(TEXT("The rat falls"), Fight.Find(Rat)->IsDefeated())
        || !TestEqual(TEXT("One kill is recorded"), Fight.GetKills().Num(), 1))
    {
        return false;
    }
    const FKillRecord& Kill = Fight.GetKills()[0];
    TestEqual(TEXT("The kill belongs to the second life"), Kill.Life, 2);
    TestEqual(TEXT("The solo player holds the claim"), Kill.ClaimId, Player);
    TestEqual(TEXT("The solo player gets all of the experience"), ExperienceOf(Fight, Player), 10);
    TestEqual(TEXT("Experience grant key"), Fight.GetExperienceGrants()[0].Key, FString::Printf(TEXT("%d:2:%d:Experience"), Rat, Player));
    const FLootDrop* Coins = FindDrop(Fight, Player, Coin);
    if (!TestNotNull(TEXT("Coins drop"), Coins))
    {
        return false;
    }
    const int32 CoinDrop = Coins->Id;
    TestEqual(TEXT("Normal coins in the level 1 to 29 band"), Coins->Quantity, 10);
    TestEqual(TEXT("One roll per kill: the key names the kill and the loot row"), Coins->Key, FString::Printf(TEXT("%d:2:Normal.Coin.L1"), Rat));
    TestEqual(TEXT("Without a second owner the drop is free after 60 s"), Coins->FreeMs, Kill.TimeMs + 60000);
    const int32 DropCount = Fight.GetDrops().Num();
    TestEqual(TEXT("A duplicate kill report grants nothing"), Fight.GrantKillRewards(Rat, 2), 0);
    TestEqual(TEXT("A report for the reset life grants nothing"), Fight.GrantKillRewards(Rat, 1), 0);
    TestEqual(TEXT("No drop was added"), Fight.GetDrops().Num(), DropCount);

    Same(*this, TEXT("An unknown drop is refused"), Fight.PickUpDrop(Player, 999, AtMs), ECombatResult::UnknownDrop);
    Same(*this, TEXT("An enemy cannot pick up"), Fight.PickUpDrop(Rat, CoinDrop, AtMs), ECombatResult::UnknownCaster);
    Fight.MoveCombatant(Player, { -500, 0 }, AtMs);
    Same(*this, TEXT("A drop out of reach is refused"), Fight.PickUpDrop(Player, CoinDrop, AtMs), ECombatResult::TargetOutOfRange);
    Fight.MoveCombatant(Player, { 150, 0 }, AtMs);
    Same(*this, TEXT("A full inventory keeps the drop on the ground"), Fight.PickUpDrop(Player, CoinDrop, AtMs, true),
        ECombatResult::InventoryFull);
    Same(*this, TEXT("The owner picks up the coins"), Fight.PickUpDrop(Player, CoinDrop, AtMs), ECombatResult::Accepted);
    Same(*this, TEXT("A drop is taken once"), Fight.PickUpDrop(Player, CoinDrop, AtMs), ECombatResult::DropTaken);

    // Respawn inside the Normal window of 60 to 120 seconds.
    const int64 RespawnAt = Fight.Find(Rat)->RespawnAtMs;
    TestTrue(TEXT("Respawn is scheduled inside the Normal window"),
        Kill.TimeMs + 60000 <= RespawnAt && RespawnAt <= Kill.TimeMs + 120000);
    Fight.AdvanceTo(RespawnAt);
    TestEqual(TEXT("Back at full health"), Fight.Find(Rat)->Health, 60);
    TestEqual(TEXT("A respawn starts a new life"), Fight.Find(Rat)->Life, 3);
    TestFalse(TEXT("A solo kill does not arm the spawn point"), Fight.IsSpawnPointArmed(Fight.Find(Rat)->ZoneIndex));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEncounterHateTest, "RoadsOfJade.Encounter.HateAndClaims", TestFlags)

bool FEncounterHateTest::RunTest(const FString& Parameters)
{
    const FEncounterContent Content = TrainingContent(Rates(0, 0, 0, 1000));
    {
        // Seats: target and challenger, swaps on more hate, on an idle target, and for a farther third attacker.
        FCombatEncounter Fight(GetBaseCombatRules(), Content, 11);
        const int32 A = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
        const int32 B = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 100 });
        const int32 C = Fight.AddPlayer(NewCharacter(Bow), { -1500, 0 });
        const int32 D = Fight.AddPlayer(NewCharacter(Hengdao), { 0, -100 });
        const int32 Bystander = Fight.AddPlayer(NewCharacter(Bow), { 0, -200 });
        const int32 Enemy = Fight.AddSpawnZone(Zone(Brute, 12, { { 200, 0 } }))[0];
        for (const int32 Member : { A, B, C, D })
        {
            Fight.SelectTarget(Member, Enemy, 0);
        }
        Fight.StartAbility(A, HengdaoCut, 0);
        Fight.StartAbility(B, HengdaoCut, 0);
        TestEqual(TEXT("The first attacker holds the target seat"), Fight.Find(Enemy)->AggroId.Get(0), A);
        TestEqual(TEXT("Equal hate leaves the second attacker as challenger"), Fight.Find(Enemy)->ChallengerId, B);
        TestEqual(TEXT("Hate is damage times 1.15, rounded down"), Fight.Find(Enemy)->Hate.FindRef(A), int64{13});
        Fight.StartAbility(B, RisingSlash, 1000);
        Fight.AdvanceTo(1500);
        TestEqual(TEXT("More hate takes the target seat"), Fight.Find(Enemy)->AggroId.Get(0), B);
        TestEqual(TEXT("The old target becomes challenger"), Fight.Find(Enemy)->ChallengerId, A);
        Fight.StartAbility(A, HengdaoCut, 5500);
        TestEqual(TEXT("A target idle for two attack intervals loses the seat"), Fight.Find(Enemy)->AggroId.Get(0), A);
        Fight.StartAbility(C, BowShot, 6000);
        Fight.AdvanceTo(7500);
        TestEqual(TEXT("A farther third attacker takes the target seat"), Fight.Find(Enemy)->AggroId.Get(0), C);
        TestEqual(TEXT("The old target becomes challenger"), Fight.Find(Enemy)->ChallengerId, A);
        Fight.StartAbility(D, HengdaoCut, 8000);
        TestEqual(TEXT("A nearer third attacker does not"), Fight.Find(Enemy)->AggroId.Get(0), C);
        TestTrue(TEXT("Its hate still counts"), Fight.Find(Enemy)->Hate.FindRef(D) > 0);

        for (int64 AtMs = 9000; AtMs <= 60000 && !Fight.Find(Enemy)->IsDefeated(); AtMs += 1000)
        {
            Fight.StartAbility(A, HengdaoCut, AtMs);
            Fight.StartAbility(B, HengdaoCut, AtMs);
            Fight.StartAbility(D, HengdaoCut, AtMs);
        }
        if (!TestTrue(TEXT("The group defeats the brute"), Fight.Find(Enemy)->IsDefeated()))
        {
            return false;
        }
        const FKillRecord& Kill = Fight.GetKills()[0];
        TestEqual(TEXT("The first attacker keeps the claim with enough hate"), Kill.ClaimId, A);
        int64 Total = 0;
        for (const TPair<int32, int64>& Entry : Kill.Hate)
        {
            Total += Entry.Value;
        }
        for (const int32 Member : { A, B, C, D })
        {
            TestEqual(TEXT("Experience by hate share"), ExperienceOf(Fight, Member),
                static_cast<int32>(int64{100} * Kill.Hate.FindRef(Member) / Total));
        }
        TestEqual(TEXT("The bystander gets no experience"), ExperienceOf(Fight, Bystander), 0);
        TestEqual(TEXT("One roll: the claim holder gets the coins once"), CountItem(Fight, A, Coin), 10);
        for (const int32 Member : { B, C, D, Bystander })
        {
            TestEqual(TEXT("Nobody else owns a roll"), CountItem(Fight, Member, Coin), 0);
        }
        TestTrue(TEXT("A kill by several players arms the spawn point"), Fight.IsSpawnPointArmed(Fight.Find(Enemy)->ZoneIndex));
        Fight.AdvanceTo(Fight.Find(Enemy)->RespawnAtMs);
        TestEqual(TEXT("The armed spawn point yields a party enemy"), Fight.Find(Enemy)->Tier, EEncounterTier::Party);
        TestFalse(TEXT("The party enemy disarms the spawn point"), Fight.IsSpawnPointArmed(Fight.Find(Enemy)->ZoneIndex));
    }
    {
        // Claim holder and aggro holder differ: staged pickup, on two guaranteed rows.
        FEncounterContent TwoRows = Content;
        TwoRows.Loot = {
            { FName(TEXT("Normal.Coin")), FName(TEXT("Normal")), 1, 80, Coin, 1000, 10 },
            { FName(TEXT("Normal.Gem.Fixture")), FName(TEXT("Normal")), 1, 80, FName(TEXT("Gem")), 1000, 1 },
        };
        FCombatEncounter Fight(GetBaseCombatRules(), TwoRows, 12);
        const int32 Tagger = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
        const int32 Tank = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 100 });
        const int32 Other = Fight.AddPlayer(NewCharacter(Hengdao), { 0, -100 });
        const int32 Enemy = Fight.AddSpawnZone(Zone(Brute, 12, { { 200, 0 } }))[0];
        Fight.SelectTarget(Tagger, Enemy, 0);
        Fight.SelectTarget(Tank, Enemy, 0);
        for (int64 AtMs = 0; AtMs <= 90000 && !Fight.Find(Enemy)->IsDefeated(); AtMs += 1000)
        {
            if (AtMs <= 2000)
            {
                Fight.StartAbility(Tagger, HengdaoCut, AtMs);
            }
            if (Fight.StartAbility(Tank, RisingSlash, AtMs) != ECombatResult::Accepted)
            {
                Fight.StartAbility(Tank, HengdaoCut, AtMs);
            }
        }
        if (!TestEqual(TEXT("One kill"), Fight.GetKills().Num(), 1))
        {
            return false;
        }
        const FKillRecord& Kill = Fight.GetKills()[0];
        TestEqual(TEXT("The tagger keeps the claim with at least 10% of the hate"), Kill.ClaimId, Tagger);
        TestEqual(TEXT("The tank held aggro at the kill"), Kill.AggroHolderId, Tank);
        const FLootDrop* Drop = FindDrop(Fight, Tagger, Coin);
        if (!TestNotNull(TEXT("The claim holder owns the coins"), Drop))
        {
            return false;
        }
        TestEqual(TEXT("The tank is the second owner"), Drop->SecondOwnerId, Tank);
        const int32 DropId = Drop->Id;
        const int32 GemId = FindDrop(Fight, Tagger, FName(TEXT("Gem")))->Id;
        const int64 KillMs = Kill.TimeMs;
        Same(*this, TEXT("The tank waits for the first stage"), Fight.PickUpDrop(Tank, DropId, KillMs + 59999), ECombatResult::DropNotFree);
        Same(*this, TEXT("Others wait for both stages"), Fight.PickUpDrop(Other, DropId, KillMs + 60000), ECombatResult::DropNotFree);
        Same(*this, TEXT("The claim holder's stage is over"), Fight.PickUpDrop(Tagger, DropId, KillMs + 60000), ECombatResult::DropNotFree);
        Same(*this, TEXT("Others still wait in the second stage"), Fight.PickUpDrop(Other, GemId, KillMs + 119999), ECombatResult::DropNotFree);
        Same(*this, TEXT("The aggro holder picks up in the second stage"), Fight.PickUpDrop(Tank, DropId, KillMs + 119999), ECombatResult::Accepted);
        Same(*this, TEXT("The drop is free after both stages"), Fight.PickUpDrop(Other, GemId, KillMs + 120000), ECombatResult::Accepted);
    }
    {
        // A challenger who left frees the seat; an absent target is not the aggro holder at the kill.
        FCombatEncounter Fight(GetBaseCombatRules(), Content, 16);
        const int32 A = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
        const int32 B = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 100 });
        const int32 C = Fight.AddPlayer(NewCharacter(Hengdao), { 100, 0 });
        const int32 Enemy = Fight.AddSpawnZone(Zone(Brute, 12, { { 200, 0 } }))[0];
        for (const int32 Member : { A, B, C })
        {
            Fight.SelectTarget(Member, Enemy, 0);
        }
        Fight.StartAbility(A, HengdaoCut, 0);
        Fight.StartAbility(B, HengdaoCut, 0);
        Fight.RemoveFromZone(B, 500);
        Fight.StartAbility(C, RisingSlash, 1000);
        Fight.AdvanceTo(1500);
        TestEqual(TEXT("A nearer attacker with more hate takes the seat a departed challenger held"),
            Fight.Find(Enemy)->AggroId.Get(0), C);

        FCombatEncounter Late(GetBaseCombatRules(), Content, 17);
        const int32 Target = Late.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
        const int32 Finisher = Late.AddPlayer(NewCharacter(Hengdao), { 0, 100 });
        const int32 PostId = Late.AddSpawnZone(Zone(Post, 12, { { 200, 0 } }))[0];
        Late.SelectTarget(Target, PostId, 0);
        Late.SelectTarget(Finisher, PostId, 0);
        Late.StartAbility(Target, HengdaoCut, 0);
        Late.StartAbility(Finisher, HengdaoCut, 100);
        Late.RemoveFromZone(Target, 500);
        Late.StartAbility(Finisher, HengdaoCut, 1100);
        if (TestEqual(TEXT("The post falls before its next swing"), Late.GetKills().Num(), 1))
        {
            TestEqual(TEXT("The claim stays with the briefly absent first attacker"), Late.GetKills()[0].ClaimId, Target);
            TestEqual(TEXT("The aggro holder at the kill is the present fighter"), Late.GetKills()[0].AggroHolderId, Finisher);
        }

        // The killing blow that gives the challenger more hate also moves the target seat.
        FCombatEncounter Lethal(GetBaseCombatRules(), Content, 20);
        const int32 Opener = Lethal.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
        const int32 Closer = Lethal.AddPlayer(NewCharacter(Hengdao), { 0, 100 });
        const int32 LethalPost = Lethal.AddSpawnZone(Zone(Post, 12, { { 200, 0 } }))[0];
        Lethal.SelectTarget(Opener, LethalPost, 0);
        Lethal.SelectTarget(Closer, LethalPost, 0);
        Lethal.StartAbility(Opener, HengdaoCut, 0);
        Lethal.StartAbility(Closer, HengdaoCut, 100);
        Lethal.StartAbility(Closer, HengdaoCut, 1100);
        if (TestEqual(TEXT("The second cut of the closer kills"), Lethal.GetKills().Num(), 1))
        {
            TestEqual(TEXT("The opener keeps the claim"), Lethal.GetKills()[0].ClaimId, Opener);
            TestEqual(TEXT("The closer's lethal hate makes it the aggro holder"), Lethal.GetKills()[0].AggroHolderId, Closer);
        }

        // A party roll that the level turns into a plain Champion keeps the spawn point armed.
        const FEncounterContent ChampionParty = TrainingContent(Rates(1000, 0, 0, 1000));
        FCombatEncounter Armed(GetBaseCombatRules(), ChampionParty, 18);
        const int32 First = Armed.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
        const int32 Second = Armed.AddPlayer(NewCharacter(Hengdao), { 0, 100 });
        const int32 Camp = Armed.AddSpawnZone(Zone(Post, 15, { { 200, 0 } }))[0];
        Armed.SelectTarget(First, Camp, 0);
        Armed.SelectTarget(Second, Camp, 0);
        for (int64 AtMs = 0; AtMs <= 20000 && !Armed.Find(Camp)->IsDefeated(); AtMs += 1000)
        {
            Armed.StartAbility(First, HengdaoCut, AtMs);
            Armed.StartAbility(Second, HengdaoCut, AtMs);
        }
        Armed.AdvanceTo(Armed.Find(Camp)->RespawnAtMs);
        TestEqual(TEXT("Party Champion is locked at 15: a plain Champion appears"), Armed.Find(Camp)->Tier, EEncounterTier::Champion);
        TestTrue(TEXT("The arming holds until a party enemy appears"), Armed.IsSpawnPointArmed(Armed.Find(Camp)->ZoneIndex));
    }
    {
        // A Unique pays every eligible participant personally, a helper included, and nobody else.
        FCombatEncounter Fight(GetBaseCombatRules(), GetChinaEncounterContent(), 19);
        const int32 A = Fight.AddPlayer(NewCharacter(Hengdao, 5), { 0, 0 });
        const int32 B = Fight.AddPlayer(NewCharacter(Hengdao, 5), { 0, 100 });
        const int32 Healer = Fight.AddPlayer(NewCharacter(Bow, 5), { -1000, 0 });
        const int32 Bystander = Fight.AddPlayer(NewCharacter(Bow, 5), { 0, -200 });
        const int32 Unique = Fight.AddSpawnZone(Zone(Ershu, 1, { { 200, 0 } }, 1, true))[0];
        Fight.SelectTarget(A, Unique, 0);
        Fight.SelectTarget(B, Unique, 0);
        bool bHealed = false;
        for (int64 AtMs = 0; AtMs <= 30000 && !Fight.Find(Unique)->IsDefeated(); AtMs += 1000)
        {
            Fight.StartAbility(A, HengdaoCut, AtMs);
            Fight.StartAbility(B, HengdaoCut, AtMs);
            if (!bHealed && AtMs >= 3000)
            {
                bHealed = Fight.RecordSupport({ TEXT("fixture-unique-heal"), EContributionKind::Healing, Healer,
                    Fight.Find(Unique)->AggroId.Get(0), Unique, 10 }, AtMs) == ECombatResult::Accepted;
            }
        }
        TestTrue(TEXT("The helper's healing was accepted"), bHealed);
        if (TestEqual(TEXT("The Unique falls"), Fight.GetKills().Num(), 1))
        {
            TestTrue(TEXT("Both fighters and the helper are eligible"), Fight.GetKills()[0].Eligible == TArray<int32>{ A, B, Healer });
            for (const int32 Member : { A, B, Healer })
            {
                TestEqual(TEXT("Full Unique experience for each"), ExperienceOf(Fight, Member), 60);
                TestEqual(TEXT("A personal keepsake fragment for each"), CountItem(Fight, Member, FName(TEXT("ErshuKeepsakeFragment"))), 1);
            }
            TestEqual(TEXT("The bystander gets nothing"), ExperienceOf(Fight, Bystander), 0);
            TestNotNull(TEXT("Personal keys name the player"), Fight.GetDrops().FindByPredicate([&](const FLootDrop& Drop)
                { return Drop.Key == FString::Printf(TEXT("%d:1:%d:Ershu.ErshuKeepsakeFragment"), Unique, Healer); }));
        }
    }
    {
        // Claim lapse: away for more than 60 s passes the claim to the aggro holder; 59 s does not.
        FCombatRules NoHateFloor = GetBaseCombatRules();
        NoHateFloor.ClaimMinHatePercent = 0;
        // ReturnMs: 0 stays away until the kill; otherwise the player comes back that long after leaving.
        const struct { const TCHAR* What; int64 AwayMs; bool bRemove; bool bKeeps; int64 ReturnMs; } Cases[] = {
            { TEXT("Gone for 59 s keeps the claim"), 59000, true, true, 0 },
            { TEXT("Gone for 61 s loses the claim"), 61000, true, false, 0 },
            { TEXT("Beyond the leash for 59 s keeps the claim"), 59000, false, true, 0 },
            { TEXT("Beyond the leash for 61 s loses the claim"), 61000, false, false, 0 },
            { TEXT("Back after 59 s keeps the claim"), 65000, true, true, 59000 },
            { TEXT("Back after 61 s does not regain the claim"), 65000, true, false, 61000 },
        };
        for (const auto& Case : Cases)
        {
            FCombatEncounter Fight(NoHateFloor, Content, 13);
            const int32 Tagger = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
            const int32 Killer = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 100 });
            const int32 Enemy = Fight.AddSpawnZone(Zone(Post, 12, { { 200, 0 } }))[0];
            Fight.SelectTarget(Tagger, Enemy, 0);
            Fight.SelectTarget(Killer, Enemy, 0);
            Fight.StartAbility(Tagger, HengdaoCut, 0);
            Fight.StartAbility(Killer, HengdaoCut, 100);
            if (Case.bRemove)
            {
                Fight.RemoveFromZone(Tagger, 500);
            }
            else
            {
                Fight.MoveCombatant(Tagger, { -5000, 0 }, 500);
            }
            if (Case.ReturnMs > 0)
            {
                Fight.ReconnectPlayer(Tagger, NewCharacter(Hengdao), 500 + Case.ReturnMs);
            }
            Fight.StartAbility(Killer, HengdaoCut, 500 + Case.AwayMs);
            if (!TestEqual(Case.What, Fight.GetKills().Num(), 1))
            {
                continue;
            }
            TestEqual(Case.What, Fight.GetKills()[0].ClaimId, Case.bKeeps ? Tagger : Killer);
        }

        // Less than 10% of the hate passes the claim as well.
        FCombatEncounter Fight(GetBaseCombatRules(), Content, 14);
        const int32 Tagger = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
        const int32 Killer = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 100 });
        const int32 Enemy = Fight.AddSpawnZone(Zone(Brute, 12, { { 200, 0 } }))[0];
        Fight.SelectTarget(Tagger, Enemy, 0);
        Fight.StartAbility(Tagger, HengdaoCut, 0);
        int64 AtMs = 100;
        CutUntilDefeated(Fight, Killer, Enemy, AtMs);
        if (TestEqual(TEXT("The brute falls"), Fight.GetKills().Num(), 1))
        {
            TestEqual(TEXT("Under 10% of the hate loses the claim"), Fight.GetKills()[0].ClaimId, Killer);
        }
    }
    {
        // The support report still counts once for Unique eligibility.
        FCombatEncounter Fight(GetBaseCombatRules(), Content, 15);
        const int32 Fighter = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
        const int32 Helper = Fight.AddPlayer(NewCharacter(Bow), { -1000, 0 });
        const int32 Enemy = Fight.AddSpawnZone(Zone(Brute, 12, { { 200, 0 } }))[0];
        Fight.SelectTarget(Fighter, Enemy, 0);
        Fight.StartAbility(Fighter, HengdaoCut, 0);
        Fight.AdvanceTo(2500);
        FSupportReport Heal{ TEXT("fixture-heal-1"), EContributionKind::Healing, Helper, Fighter, Enemy, 10 };
        Same(*this, TEXT("Healing a fighter the enemy hurt counts"), Fight.RecordSupport(Heal, 2500), ECombatResult::Accepted);
        Same(*this, TEXT("The same report counts once"), Fight.RecordSupport(Heal, 2500), ECombatResult::DuplicateReport);
        Same(*this, TEXT("Self-healing is no support"),
            Fight.RecordSupport({ TEXT("fixture-heal-2"), EContributionKind::Healing, Helper, Helper, Enemy, 10 }, 2500),
            ECombatResult::InvalidReport);
        Same(*this, TEXT("Support needs an enemy"),
            Fight.RecordSupport({ TEXT("fixture-heal-3"), EContributionKind::Healing, Helper, Fighter, Fighter, 10 }, 2500),
            ECombatResult::UnknownTarget);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEncounterEventLootTest, "RoadsOfJade.Encounter.EventLoot", TestFlags)

bool FEncounterEventLootTest::RunTest(const FString& Parameters)
{
    const FName Lantern(TEXT("Lantern"));
    const FName Banner(TEXT("Banner"));
    const FName Festival(TEXT("FixtureLanternFestival"));
    constexpr int64 StartUtc = 1800000000000;
    constexpr int64 EndUtc = StartUtc + 7 * 24 * 3600 * int64{1000};
    FEncounterContent Content = TrainingContent();
    Content.Loot = {
        { FName(TEXT("Normal.Coin")), FName(TEXT("Normal")), 1, 80, Coin, 1000, 10 },
        { FName(TEXT("Normal.Lantern.Fixture")), FName(TEXT("Normal")), 1, 80, Lantern, 1000, 1, Festival, StartUtc, EndUtc },
        // A window without an event still bounds its row.
        { FName(TEXT("Normal.Banner.Fixture")), FName(TEXT("Normal")), 1, 80, Banner, 1000, 1, NAME_None, StartUtc, EndUtc },
    };

    // The kill lands at 1000 ms on the server clock; the encounter's clock origin moves the kill across the window edges.
    const struct { int64 KillUtc; bool bActive; int32 Lanterns; int32 Banners; } Cases[] = {
        { StartUtc - 1, true, 0, 0 },
        { StartUtc, true, 1, 1 },
        { EndUtc - 1, true, 1, 1 },
        { EndUtc, true, 0, 0 },
        { StartUtc, false, 0, 1 },
    };
    for (const auto& Case : Cases)
    {
        FCombatEncounter Fight(GetBaseCombatRules(), Content, 5, Case.KillUtc - 1000);
        Fight.SetEventActive(Festival, Case.bActive, 0);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        const int32 Enemy = Fight.AddSpawnZone(Zone(Dummy, 1, { { 100, 0 } }))[0];
        Fight.SelectTarget(Player, Enemy, 0);
        Fight.StartAbility(Player, HengdaoCut, 1000);
        const FString What = FString::Printf(TEXT("kill at window offset %lld, event %s"),
            Case.KillUtc - StartUtc, Case.bActive ? TEXT("on") : TEXT("off"));
        if (!TestTrue(FString::Printf(TEXT("Killed for %s"), *What), Fight.Find(Enemy)->IsDefeated()))
        {
            continue;
        }
        TestEqual(FString::Printf(TEXT("Lanterns for %s"), *What), CountItem(Fight, Player, Lantern), Case.Lanterns);
        TestEqual(FString::Printf(TEXT("Windowed banners for %s"), *What), CountItem(Fight, Player, Banner), Case.Banners);
        TestEqual(FString::Printf(TEXT("Ordinary coins for %s"), *What), CountItem(Fight, Player, Coin), 10);
        if (const FLootDrop* Drop = FindDrop(Fight, Player, Lantern))
        {
            TestEqual(TEXT("The event row's ID is its idempotency key"), Drop->Key,
                FString::Printf(TEXT("%d:1:Normal.Lantern.Fixture"), Enemy));
        }
        // Switching the event on after the kill and repeating the report changes nothing.
        Fight.SetEventActive(Festival, true, Fight.GetNowMs());
        TestEqual(TEXT("A late report cannot add event loot"), Fight.GrantKillRewards(Enemy, 1), 0);
        TestEqual(TEXT("Lanterns unchanged"), CountItem(Fight, Player, Lantern), Case.Lanterns);
    }

    // A kill already due before the event is switched off still counts as during the event.
    FCombatEncounter Fight(GetBaseCombatRules(), Content, 6, StartUtc);
    Fight.SetEventActive(Festival, true, 0);
    const int32 Archer = Fight.AddPlayer(NewCharacter(Bow), FIntPoint::ZeroValue);
    const int32 Enemy = Fight.AddSpawnZone(Zone(Dummy, 1, { { 1000, 0 } }))[0];
    Fight.SelectTarget(Archer, Enemy, 0);
    Fight.StartAbility(Archer, BowShot, 0);
    Fight.SetEventActive(Festival, false, 1600);
    TestEqual(TEXT("The shot that landed at 1.5 s earns the lantern"), CountItem(Fight, Archer, Lantern), 1);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEncounterPlayerHealthTest, "RoadsOfJade.Encounter.PlayerHealth", TestFlags)

bool FEncounterPlayerHealthTest::RunTest(const FString& Parameters)
{
    const FCombatRules& Rules = GetBaseCombatRules();
    TestEqual(TEXT("Level 1 keeps the prototype's 100 health"), Rules.GetPlayerMaxHealth(1), 100);
    TestEqual(TEXT("Level 12"), Rules.GetPlayerMaxHealth(12), 320);
    TestEqual(TEXT("Level 80, the China cap"), Rules.GetPlayerMaxHealth(80), 1680);
    TestEqual(TEXT("An invalid level counts as level 1"), Rules.GetPlayerMaxHealth(0), 100);
    {
        FCombatEncounter Fight;
        FCharacterProfile Profile = NewCharacter(Hengdao);
        const int32 Player = Fight.AddPlayer(Profile, FIntPoint::ZeroValue);
        Profile.Progress.Level = 1;
        Fight.UpdatePlayerProfile(Player, Profile, 0);
        TestEqual(TEXT("A lower level caps current health"), Fight.Find(Player)->Health, 100);
        Profile.Progress.Level = 12;
        Fight.UpdatePlayerProfile(Player, Profile, 500);
        TestEqual(TEXT("A level up raises the maximum, not current health"), Fight.Find(Player)->Health, 100);
        Fight.AdvanceTo(3999);
        TestEqual(TEXT("No tick before 4 s"), Fight.Find(Player)->Health, 100);
        Fight.AdvanceTo(4000);
        TestEqual(TEXT("Standing still restores 0.8% of 320"), Fight.Find(Player)->Health, 102);
    }
    {
        // Grade potions: five steps over 4 s, a 1.1 s lock, a second potion queued behind the first.
        FCombatEncounter Fight;
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        int64 AtMs = 0;
        TakeHits(Fight, Player, 4, AtMs);
        Fight.SetPotions(Player, HealthPotion1, 3);
        const int64 DrinkMs = AtMs + 100;
        const int32 Before = Fight.Find(Player)->Health;
        Same(*this, TEXT("The first potion is drunk"), Fight.UsePotion(Player, HealthPotion1, DrinkMs), ECombatResult::Accepted);
        // 60 x 1.02^11 = 74, in five steps of 14.
        TestEqual(TEXT("The first step lands at once"), Fight.Find(Player)->Health, Before + 14);
        Same(*this, TEXT("The lock holds 1.1 s"), Fight.UsePotion(Player, HealthPotion1, DrinkMs + 1099), ECombatResult::PotionCooldown);
        Same(*this, TEXT("The second potion queues"), Fight.UsePotion(Player, HealthPotion1, DrinkMs + 1100), ECombatResult::Accepted);
        Fight.AdvanceTo(DrinkMs + 9000);
        TArray<int64> StepTimes;
        for (const FCombatEvent& Event : Fight.GetEvents())
        {
            if (Event.Type == ECombatEventType::Healed && Event.AbilityId == HealthPotion1)
            {
                StepTimes.Add(Event.TimeMs - DrinkMs);
            }
        }
        TestTrue(TEXT("Ten steps, one per second, the second potion after the first"),
            StepTimes == TArray<int64>{ 0, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000 });
        TestEqual(TEXT("One potion is left"), Fight.Find(Player)->Potions.FindRef(HealthPotion1), 1);
    }
    {
        // Vigor restores health and focus; each kind has its own lock; queued grade steps do not block a grain.
        FCombatEncounter Fight;
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        const int32 Attacker = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 10000, 50, 250, 1000 });
        Fight.SetPotions(Player, HealthGrain, 3);
        Fight.SetPotions(Player, VigorGrain, 2);
        Fight.SelectTarget(Player, Attacker, 0);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Fight.StartAbility(Player, RisingSlash, 2000);
        Same(*this, TEXT("Vigor is drunk"), Fight.UsePotion(Player, VigorGrain, 2500), ECombatResult::Accepted);
        TestEqual(TEXT("Vigor heals 25% of 320"), Fight.Find(Player)->Health, 300);
        TestEqual(TEXT("Vigor restores 25% of focus, capped"), Fight.Find(Player)->Focus, 100);
        Same(*this, TEXT("A grain during the vigor lock"), Fight.UsePotion(Player, HealthGrain, 2501), ECombatResult::Accepted);
        Same(*this, TEXT("The vigor lock holds"), Fight.UsePotion(Player, VigorGrain, 2502), ECombatResult::PotionCooldown);
        Same(*this, TEXT("The grain lock holds"), Fight.UsePotion(Player, HealthGrain, 2502), ECombatResult::PotionCooldown);
        Fight.RemoveFromZone(Attacker, 3000);
        Same(*this, TEXT("Still locked one moment before 25 s"), Fight.UsePotion(Player, HealthGrain, 27500), ECombatResult::PotionCooldown);
        Same(*this, TEXT("The grain lock ends after 25 s"), Fight.UsePotion(Player, HealthGrain, 27501), ECombatResult::Accepted);
        Same(*this, TEXT("Vigor at full health and focus is refused"), Fight.UsePotion(Player, VigorGrain, 62500), ECombatResult::HealthFull);

        FCombatEncounter Queue;
        const int32 Drinker = Queue.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        int64 AtMs = 0;
        TakeHits(Queue, Drinker, 2, AtMs);
        Queue.SetPotions(Drinker, HealthPotion1, 5);
        Queue.SetPotions(Drinker, HealthGrain, 1);
        for (int32 Index = 0; Index < 5; ++Index)
        {
            Queue.UsePotion(Drinker, HealthPotion1, AtMs + Index * 1100);
        }
        Same(*this, TEXT("A grain is not blocked by queued grade steps"),
            Queue.UsePotion(Drinker, HealthGrain, AtMs + 4500), ECombatResult::Accepted);
    }
    {
        // The regeneration potion doubles the regeneration rate.
        FCombatEncounter Fight;
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        int64 AtMs = 0;
        TakeHits(Fight, Player, 3, AtMs);
        Fight.SetPotions(Player, RegenerationPotion, 1);
        Same(*this, TEXT("The regeneration potion is drunk"), Fight.UsePotion(Player, RegenerationPotion, 4100), ECombatResult::Accepted);
        TestEqual(TEXT("It is logged as a buff"), Fight.GetEvents().Last().Type, ECombatEventType::BuffApplied);
        const int32 Before = Fight.Find(Player)->Health;
        Fight.AdvanceTo(8000);
        TestEqual(TEXT("Twice 0.8% of 320"), Fight.Find(Player)->Health, Before + 5);
    }
    {
        // A hit stands a sitting player up; a defeated player does not regenerate, drink or sit.
        FCombatEncounter Fight;
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        const int32 Attacker = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 500, 60, 250, 1000 });
        Fight.SelectTarget(Player, Attacker, 0);
        Fight.StartAbility(Player, HengdaoCut, 0);
        Same(*this, TEXT("The player sits down"), Fight.Sit(Player, 100), ECombatResult::Accepted);
        Fight.AdvanceTo(1000);
        TestFalse(TEXT("The hit stands the player up"), Fight.Find(Player)->bSeated);
        TestEqual(TEXT("Standing up takes 1.5 s"), Fight.Find(Player)->PostureReadyMs, int64{2500});
        Fight.AdvanceTo(6000);
        TestTrue(TEXT("The attacker defeats the player"), Fight.Find(Player)->IsDefeated());
        Fight.SetPotions(Player, HealthPotion1, 1);
        Fight.AdvanceTo(60000);
        TestEqual(TEXT("No regeneration while defeated"), Fight.Find(Player)->Health, 0);
        Same(*this, TEXT("A defeated character cannot drink"), Fight.UsePotion(Player, HealthPotion1, 60000), ECombatResult::CasterDefeated);
        Same(*this, TEXT("A defeated character cannot sit"), Fight.Sit(Player, 60000), ECombatResult::CasterDefeated);
    }
    return true;
}
}

#endif
