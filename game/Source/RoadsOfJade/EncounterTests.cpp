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
const FName FieldRat(TEXT("FieldRat"));
const FName RoadBandit(TEXT("RoadBandit"));
const FName Ershu(TEXT("Ershu"));
const FName Coin(TEXT("Coin"));

constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

FCharacterProfile NewCharacter(const FName Weapon, const int32 Level = 12)
{
    FCharacterProfile Character = FCharacterProfile::Create(China).GetValue();
    verify(Character.TryEquipWeapon(Weapon));
    Character.Progress.Level = Level;
    return Character;
}

FSpawnZone Zone(const FName Family, const int32 Level, const EEncounterTier Tier, const TArray<FIntPoint>& Candidates,
    const EEncounterTier UpgradeTier = EEncounterTier::Normal, const int32 UpgradePermille = 0, const int32 MaxActive = 1)
{
    FSpawnZone Result;
    Result.Family = Family;
    Result.Level = Level;
    Result.Tier = Tier;
    Result.UpgradeTier = UpgradeTier;
    Result.UpgradePermille = UpgradePermille;
    Result.Candidates = Candidates;
    Result.MaxActive = MaxActive;
    return Result;
}

// A 1-health, harmless family with the China loot rows: every kill takes a few cuts.
FEncounterContent TrainingContent()
{
    FEncounterContent Content;
    Content.Families = {
        { FName(TEXT("Dummy")), 1, 0, 250, 2000, 0, 0, 10 },
        { Ershu, 1, 0, 250, 2000, 0, 0, 60 },
    };
    Content.Loot = GetChinaEncounterContent().Loot;
    return Content;
}

// Cuts once per second from AtMs until the enemy falls.
void CutUntilDefeated(FCombatEncounter& Fight, const int32 Player, const int32 Enemy, int64& AtMs)
{
    Fight.SelectTarget(Player, Enemy, AtMs);
    for (int32 Press = 0; Press < 40 && !Fight.Find(Enemy)->IsDefeated(); ++Press, AtMs += 1000)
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

int32 CountEvents(const FCombatEncounter& Fight, const ECombatEventType Type)
{
    return Fight.GetEvents().FilterByPredicate([Type](const FCombatEvent& Event) { return Event.Type == Type; }).Num();
}

void Same(FAutomationTestBase& Test, const TCHAR* What, const ECombatResult Actual, const ECombatResult Expected)
{
    Test.TestEqual(What, static_cast<int32>(Actual), static_cast<int32>(Expected));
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
        TestTrue(FString::Printf(TEXT("%s respawn window"), Target.Id),
            0 < Rules.RespawnMinMs && Rules.RespawnMinMs <= Rules.RespawnMaxMs);
    }

    // Spawned stats from the China families; each tier is refused one level below its unlock level.
    const struct { FName Family; EEncounterTier Tier; int32 Health, Damage, Experience; FName Loot; } Spawns[] = {
        { FieldRat, EEncounterTier::Normal, 60, 8, 10, FName(TEXT("Normal")) },
        { FieldRat, EEncounterTier::Champion, 120, 8, 20, FName(TEXT("Champion")) },
        { FieldRat, EEncounterTier::Giant, 1200, 12, 150, FName(TEXT("Giant")) },
        { RoadBandit, EEncounterTier::Party, 700, 10, 90, FName(TEXT("Party")) },
        { RoadBandit, EEncounterTier::PartyChampion, 1400, 10, 180, FName(TEXT("PartyChampion")) },
        { RoadBandit, EEncounterTier::PartyGiant, 14000, 10, 1350, FName(TEXT("PartyGiant")) },
        { Ershu, EEncounterTier::Unique, 150, 10, 60, Ershu },
    };
    for (const auto& Spawn : Spawns)
    {
        const int32 Unlock = GetTierRules(Spawn.Tier).UnlockLevel;
        FCombatEncounter Fight;
        if (Unlock > 1)
        {
            TestTrue(TEXT("A tier is locked below its unlock level"),
                Fight.AddSpawnZone(Zone(Spawn.Family, Unlock - 1, Spawn.Tier, { { 0, 0 } })).IsEmpty());
        }
        const TArray<int32> Ids = Fight.AddSpawnZone(Zone(Spawn.Family, Unlock, Spawn.Tier, { { 0, 0 } }));
        if (!TestEqual(TEXT("The tier spawns at its unlock level"), Ids.Num(), 1))
        {
            continue;
        }
        const FCombatant& Enemy = *Fight.Find(Ids[0]);
        TestEqual(TEXT("Scaled health"), Enemy.MaxHealth, Spawn.Health);
        TestEqual(TEXT("Spawns at full health"), Enemy.Health, Spawn.Health);
        TestEqual(TEXT("Scaled damage"), Enemy.AttackDamage, Spawn.Damage);
        TestEqual(TEXT("Scaled experience"), Enemy.Experience, Spawn.Experience);
        TestEqual(TEXT("Loot profile"), Enemy.LootProfile, Spawn.Loot);
    }

    FCombatEncounter Checks;
    const TArray<FIntPoint> Two = { { 0, 0 }, { 500, 0 } };
    TestTrue(TEXT("A Champion upgrade is locked below level 10"),
        Checks.AddSpawnZone(Zone(FieldRat, 9, EEncounterTier::Normal, Two, EEncounterTier::Champion, 50)).IsEmpty());
    TestTrue(TEXT("A Party Champion upgrade is locked below level 20"),
        Checks.AddSpawnZone(Zone(RoadBandit, 19, EEncounterTier::Party, Two, EEncounterTier::PartyChampion, 100)).IsEmpty());
    TestTrue(TEXT("An unknown family is refused"),
        Checks.AddSpawnZone(Zone(FName(TEXT("FixtureUnknown")), 10, EEncounterTier::Normal, Two)).IsEmpty());
    TestTrue(TEXT("Duplicate places count once"),
        Checks.AddSpawnZone(Zone(FieldRat, 10, EEncounterTier::Normal, { { 0, 0 }, { 0, 0 } }, EEncounterTier::Normal, 0, 2)).IsEmpty());
    TestTrue(TEXT("More active enemies than places are refused"),
        Checks.AddSpawnZone(Zone(FieldRat, 10, EEncounterTier::Normal, Two, EEncounterTier::Normal, 0, 3)).IsEmpty());
    TestTrue(TEXT("A zone without active enemies is refused"),
        Checks.AddSpawnZone(Zone(FieldRat, 10, EEncounterTier::Normal, Two, EEncounterTier::Normal, 0, 0)).IsEmpty());
    TestTrue(TEXT("An upgrade chance above 100% is refused"),
        Checks.AddSpawnZone(Zone(FieldRat, 10, EEncounterTier::Normal, Two, EEncounterTier::Champion, 1001)).IsEmpty());
    const TArray<int32> Pair = Checks.AddSpawnZone(Zone(FieldRat, 10, EEncounterTier::Normal, Two, EEncounterTier::Champion, 1000, 2));
    if (TestEqual(TEXT("A certain upgrade at level 10 spawns two Champions"), Pair.Num(), 2))
    {
        TestTrue(TEXT("Both are Champions"), Checks.Find(Pair[0])->Tier == EEncounterTier::Champion
            && Checks.Find(Pair[1])->Tier == EEncounterTier::Champion);
        TestNotEqual(TEXT("Two active enemies take different places"), Checks.Find(Pair[0])->HomeCm, Checks.Find(Pair[1])->HomeCm);
    }

    // Data-driven loot scaling: coins per tier and level band, plus each tier's guaranteed items.
    const FEncounterContent Training = TrainingContent();
    const FName Dummy(TEXT("Dummy"));
    const struct { FName Family; EEncounterTier Tier; int32 Level; int32 Coins; const TCHAR* Guaranteed; } Cases[] = {
        { Dummy, EEncounterTier::Normal, 1, 10, nullptr },
        { Dummy, EEncounterTier::Normal, 29, 10, nullptr },
        { Dummy, EEncounterTier::Normal, 30, 20, nullptr },
        { Dummy, EEncounterTier::Normal, 54, 20, nullptr },
        { Dummy, EEncounterTier::Normal, 55, 30, nullptr },
        { Dummy, EEncounterTier::Normal, 80, 30, nullptr },
        { Dummy, EEncounterTier::Champion, 10, 30, TEXT("CommonMaterial") },
        { Dummy, EEncounterTier::Giant, 11, 80, TEXT("LargeMaterial") },
        { Dummy, EEncounterTier::Party, 10, 40, nullptr },
        { Dummy, EEncounterTier::PartyChampion, 20, 100, TEXT("UncommonItem") },
        { Dummy, EEncounterTier::PartyGiant, 30, 400, TEXT("RareMaterial") },
        { Dummy, EEncounterTier::PartyGiant, 80, 600, TEXT("RareMaterial") },
        { Ershu, EEncounterTier::Unique, 1, 50, TEXT("ErshuKeepsakeFragment") },
    };
    for (const auto& Case : Cases)
    {
        FCombatEncounter Fight(GetBaseCombatRules(), Training, 7);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        const TArray<int32> Ids = Fight.AddSpawnZone(Zone(Case.Family, Case.Level, Case.Tier, { { 100, 0 } }));
        if (!TestEqual(TEXT("The loot case spawns"), Ids.Num(), 1))
        {
            continue;
        }
        int64 AtMs = 0;
        CutUntilDefeated(Fight, Player, Ids[0], AtMs);
        const FString What = FString::Printf(TEXT("tier %d at level %d"), static_cast<int32>(Case.Tier), Case.Level);
        TestEqual(FString::Printf(TEXT("Coins for %s"), *What), CountItem(Fight, Player, Coin), Case.Coins);
        if (Case.Guaranteed)
        {
            TestEqual(FString::Printf(TEXT("Guaranteed item for %s"), *What), CountItem(Fight, Player, FName(Case.Guaranteed)), 1);
        }
        TestEqual(TEXT("A Normal kill never drops a higher-tier item"),
            Case.Tier == EEncounterTier::Normal ? CountItem(Fight, Player, FName(TEXT("UncommonItem"))) : 0, 0);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEncounterSoloTest, "RoadsOfJade.Encounter.SoloLifecycle", TestFlags)

bool FEncounterSoloTest::RunTest(const FString& Parameters)
{
    FCombatEncounter Fight(GetBaseCombatRules(), GetChinaEncounterContent(), 3);
    const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
    const TArray<int32> Ids = Fight.AddSpawnZone(Zone(FieldRat, 12, EEncounterTier::Normal, { { 400, 0 } }));
    if (!TestEqual(TEXT("A field rat spawns in Huayin"), Ids.Num(), 1))
    {
        return false;
    }
    const int32 Rat = Ids[0];
    TestEqual(TEXT("The spawn is announced with the tier ID"), Fight.GetEvents().Last().AbilityId, FName(TEXT("Normal")));
    TestEqual(TEXT("A level 12 character has 320 health"), Fight.Find(Player)->MaxHealth, 320);
    TestEqual(TEXT("The rat waits at its place"), Fight.Find(Rat)->PositionCm, FIntPoint(400, 0));

    // Aggro and chase: the first hit pulls the rat, which follows the retreating player.
    Fight.SelectTarget(Player, Rat, 0);
    Same(*this, TEXT("Four metres is too far for a cut"), Fight.StartAbility(Player, HengdaoCut, 0), ECombatResult::TargetOutOfRange);
    Fight.MoveCombatant(Player, { 150, 0 }, 500);
    Same(*this, TEXT("The first cut lands"), Fight.StartAbility(Player, HengdaoCut, 1000), ECombatResult::Accepted);
    TestEqual(TEXT("The first hitter holds aggro"), Fight.Find(Rat)->AggroId.Get(0), Player);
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
    TestFalse(TEXT("The rat has no target"), Fight.Find(Rat)->AggroId.IsSet());
    TestEqual(TEXT("A reset starts a new life"), Fight.Find(Rat)->Life, 2);
    TestTrue(TEXT("Contributions before the reset no longer count"), Fight.GetContributions().IsEmpty());

    // Regeneration starts five seconds after the last hit, 2% of maximum health per second.
    Fight.AdvanceTo(7999);
    TestEqual(TEXT("No regeneration inside the delay"), Fight.Find(Player)->Health, 312);
    Fight.AdvanceTo(8000);
    TestEqual(TEXT("First regeneration tick"), Fight.Find(Player)->Health, 318);
    Fight.AdvanceTo(9000);
    TestEqual(TEXT("Regeneration stops at maximum health"), Fight.Find(Player)->Health, 320);

    // Potions: commands the server refuses, then a heal.
    Same(*this, TEXT("No potion yet"), Fight.UsePotion(Player, 9000), ECombatResult::NoPotion);
    TestFalse(TEXT("The server refuses a negative potion count"), Fight.SetPotions(Player, -1));
    TestFalse(TEXT("Enemies carry no potions"), Fight.SetPotions(Rat, 2));
    TestTrue(TEXT("The server grants two potions"), Fight.SetPotions(Player, 2));
    Same(*this, TEXT("A potion at full health is refused"), Fight.UsePotion(Player, 9000), ECombatResult::HealthFull);
    Same(*this, TEXT("An enemy cannot drink"), Fight.UsePotion(Rat, 9000), ECombatResult::UnknownCaster);

    // The kill.
    Fight.MoveCombatant(Player, { 150, 0 }, 10000);
    int64 AtMs = 10000;
    CutUntilDefeated(Fight, Player, Rat, AtMs);
    if (!TestTrue(TEXT("The rat falls"), Fight.Find(Rat)->IsDefeated()))
    {
        return false;
    }
    Same(*this, TEXT("The potion heals"), Fight.UsePotion(Player, AtMs), ECombatResult::Accepted);
    TestEqual(TEXT("Potion use is logged"), Fight.GetEvents().Last().Type, ECombatEventType::Healed);
    TestEqual(TEXT("The heal is capped at maximum health"), Fight.Find(Player)->Health, 320);
    Same(*this, TEXT("The second potion waits for the cooldown"), Fight.UsePotion(Player, AtMs + 1000),
        ECombatResult::PotionCooldown);
    TestEqual(TEXT("One potion is left"), Fight.Find(Player)->Potions, 1);

    if (!TestEqual(TEXT("One kill is recorded"), Fight.GetKills().Num(), 1))
    {
        return false;
    }
    const FKillRecord& Kill = Fight.GetKills()[0];
    TestEqual(TEXT("The kill belongs to the second life"), Kill.Life, 2);
    TestTrue(TEXT("The player is eligible"), Kill.Eligible == TArray<int32>{ Player });
    if (TestEqual(TEXT("One experience grant"), Fight.GetExperienceGrants().Num(), 1))
    {
        TestEqual(TEXT("Experience grant key"), Fight.GetExperienceGrants()[0].Key, FString::Printf(TEXT("%d:2:%d:Experience"), Rat, Player));
        TestEqual(TEXT("Normal experience"), Fight.GetExperienceGrants()[0].Amount, 10);
    }
    const FLootDrop* Coins = FindDrop(Fight, Player, Coin);
    if (!TestNotNull(TEXT("Coins drop"), Coins))
    {
        return false;
    }
    const int32 CoinDrop = Coins->Id;
    TestEqual(TEXT("Normal coins in the level 1 to 29 band"), Coins->Quantity, 10);
    TestEqual(TEXT("Grant key names kill, player and loot row"), Coins->Key, FString::Printf(TEXT("%d:2:%d:Normal.Coin.L1"), Rat, Player));
    TestEqual(TEXT("The drop frees up two minutes after the kill"), Coins->FreeMs, Kill.TimeMs + 120000);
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
    Fight.AdvanceTo(RespawnAt - 1);
    TestTrue(TEXT("Still defeated before the respawn"), Fight.Find(Rat)->IsDefeated());
    Fight.AdvanceTo(RespawnAt);
    TestEqual(TEXT("Back at full health"), Fight.Find(Rat)->Health, 60);
    TestEqual(TEXT("A respawn starts a new life"), Fight.Find(Rat)->Life, 3);
    TestEqual(TEXT("Two spawns are logged"), CountEvents(Fight, ECombatEventType::Spawned), 2);
    TestEqual(TEXT("A report for a living enemy grants nothing"), Fight.GrantKillRewards(Rat, 3), 0);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEncounterGroupTest, "RoadsOfJade.Encounter.GroupLoot", TestFlags)

bool FEncounterGroupTest::RunTest(const FString& Parameters)
{
    FCombatEncounter Fight(GetBaseCombatRules(), GetChinaEncounterContent(), 11);
    const int32 BladeA = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 0 });
    const int32 BladeB = Fight.AddPlayer(NewCharacter(Hengdao), { 0, 100 });
    const int32 ArcherC = Fight.AddPlayer(NewCharacter(Bow), { -1500, 0 });
    const int32 ArcherD = Fight.AddPlayer(NewCharacter(Bow), { -1500, 100 });
    const int32 Bystander = Fight.AddPlayer(NewCharacter(Bow), { 0, -100 });
    const int32 Helper = Fight.AddPlayer(NewCharacter(Bow), { -1000, 0 });
    const TArray<int32> Ids = Fight.AddSpawnZone(Zone(RoadBandit, 12, EEncounterTier::Party, { { 200, 0 } }));
    if (!TestEqual(TEXT("A Party bandit camp spawns at level 12"), Ids.Num(), 1))
    {
        return false;
    }
    const int32 Bandit = Ids[0];
    TestEqual(TEXT("Party health does not scale with group size"), Fight.Find(Bandit)->MaxHealth, 700);
    for (const int32 Member : { BladeA, BladeB, ArcherC, ArcherD })
    {
        Fight.SelectTarget(Member, Bandit, 0);
    }

    bool bSupported = false;
    bool bRetargeted = false;
    for (int64 AtMs = 0; AtMs <= 60000 && !Fight.Find(Bandit)->IsDefeated(); AtMs += 1000)
    {
        Fight.StartAbility(BladeA, HengdaoCut, AtMs);
        Fight.StartAbility(BladeB, HengdaoCut, AtMs);
        Fight.StartAbility(ArcherC, BowShot, AtMs);
        Fight.StartAbility(ArcherD, BowShot, AtMs);
        if (AtMs == 1000)
        {
            TestEqual(TEXT("The first hitter holds aggro"), Fight.Find(Bandit)->AggroId.Get(0), BladeA);
        }
        if (AtMs == 5000)
        {
            FSupportReport Heal{ TEXT("fixture-heal-1"), EContributionKind::Healing, Helper, BladeA, Bandit, 10 };
            Same(*this, TEXT("Healing a fighter the bandit hurt counts"), Fight.RecordSupport(Heal, AtMs), ECombatResult::Accepted);
            Same(*this, TEXT("The same report counts once"), Fight.RecordSupport(Heal, AtMs), ECombatResult::DuplicateReport);
            Same(*this, TEXT("Healing an unhurt player does not count"),
                Fight.RecordSupport({ TEXT("fixture-heal-2"), EContributionKind::Healing, Helper, BladeB, Bandit, 10 }, AtMs),
                ECombatResult::NotEngaged);
            Same(*this, TEXT("Self-healing is no support"),
                Fight.RecordSupport({ TEXT("fixture-heal-3"), EContributionKind::Healing, Helper, Helper, Bandit, 10 }, AtMs),
                ECombatResult::InvalidReport);
            Same(*this, TEXT("Support without effect is refused"),
                Fight.RecordSupport({ TEXT("fixture-heal-4"), EContributionKind::Healing, Helper, BladeA, Bandit, 0 }, AtMs),
                ECombatResult::InvalidReport);
            Same(*this, TEXT("Support needs an enemy"),
                Fight.RecordSupport({ TEXT("fixture-heal-5"), EContributionKind::Healing, Helper, BladeA, BladeB, 10 }, AtMs),
                ECombatResult::UnknownTarget);
            Same(*this, TEXT("Damage cannot be reported as support"),
                Fight.RecordSupport({ TEXT("fixture-hit"), EContributionKind::Damage, Helper, BladeA, Bandit, 10 }, AtMs),
                ECombatResult::InvalidReport);
            Same(*this, TEXT("An enemy cannot report support"),
                Fight.RecordSupport({ TEXT("fixture-heal-6"), EContributionKind::Healing, Bandit, BladeA, Bandit, 10 }, AtMs),
                ECombatResult::UnknownCaster);
            bSupported = true;
        }
        if (AtMs == 12000)
        {
            // The aggro holder disconnects; the strongest remaining damage dealer takes over.
            Fight.RemoveFromZone(BladeA, AtMs);
            Fight.AdvanceTo(AtMs + 2000);
            bRetargeted = Fight.Find(Bandit)->AggroId.Get(0) == BladeB;
        }
    }
    TestTrue(TEXT("Support was reported"), bSupported);
    TestTrue(TEXT("The bandit turns to the next damage dealer"), bRetargeted);
    TestEqual(TEXT("No reset while group members still fight"), CountEvents(Fight, ECombatEventType::Reset), 0);
    if (!TestTrue(TEXT("The group defeats the Party bandit"), Fight.Find(Bandit)->IsDefeated())
        || !TestEqual(TEXT("One kill"), Fight.GetKills().Num(), 1))
    {
        return false;
    }
    const FKillRecord& Kill = Fight.GetKills()[0];
    const FCombatEvent* Defeat = Fight.GetEvents().FindByPredicate(
        [Bandit](const FCombatEvent& Event) { return Event.Type == ECombatEventType::Defeated && Event.TargetId == Bandit; });
    const int32 LastHitter = Defeat ? Defeat->SourceId : 0;
    TestTrue(TEXT("Damage dealers and the helper are eligible, the bystander is not"),
        Kill.Eligible == TArray<int32>{ BladeA, BladeB, ArcherC, ArcherD, Helper });
    for (const int32 Member : Kill.Eligible)
    {
        TestEqual(TEXT("Every eligible player gets the same Party coins"), CountItem(Fight, Member, Coin), 40);
        TestTrue(TEXT("Every eligible player gets Party experience"), Fight.GetExperienceGrants().ContainsByPredicate(
            [Member](const FExperienceGrant& Grant) { return Grant.PlayerId == Member && Grant.Amount == 90; }));
    }
    TestNotEqual(TEXT("The last hit came from the group"), LastHitter, 0);
    TestEqual(TEXT("The last hit adds nothing"), CountItem(Fight, LastHitter, Coin), 40);
    TestEqual(TEXT("The bystander gets nothing"), CountItem(Fight, Bystander, Coin), 0);

    const int64 KillMs = Kill.TimeMs;
    const int32 DropsAfterKill = Fight.GetDrops().Num();
    Same(*this, TEXT("Late support after the kill is refused"),
        Fight.RecordSupport({ TEXT("fixture-heal-late"), EContributionKind::Healing, Helper, BladeB, Bandit, 10 }, KillMs),
        ECombatResult::TargetDefeated);
    TestEqual(TEXT("A repeated kill report grants nothing"), Fight.GrantKillRewards(Bandit, Kill.Life), 0);
    TestEqual(TEXT("No new drop"), Fight.GetDrops().Num(), DropsAfterKill);

    // Pickup rights: personal first, free for all after two minutes.
    const int32 DropA = FindDrop(Fight, BladeA, Coin)->Id;
    const int32 DropB = FindDrop(Fight, BladeB, Coin)->Id;
    const int32 DropC = FindDrop(Fight, ArcherC, Coin)->Id;
    Same(*this, TEXT("Another player's drop is not free yet"), Fight.PickUpDrop(Bystander, DropA, KillMs), ECombatResult::DropNotFree);
    Same(*this, TEXT("A disconnected owner cannot pick up"), Fight.PickUpDrop(BladeA, DropA, KillMs), ECombatResult::UnknownCaster);
    TestTrue(TEXT("The aggro holder reconnects"), Fight.ReconnectPlayer(BladeA, NewCharacter(Hengdao), KillMs + 1000));
    Same(*this, TEXT("After reconnecting the owner picks up"), Fight.PickUpDrop(BladeA, DropA, KillMs + 1000), ECombatResult::Accepted);
    Same(*this, TEXT("A full inventory refuses the pickup"), Fight.PickUpDrop(BladeB, DropB, KillMs + 1000, true),
        ECombatResult::InventoryFull);
    Same(*this, TEXT("Still not free one moment before release"), Fight.PickUpDrop(Bystander, DropB, KillMs + 119999),
        ECombatResult::DropNotFree);
    Same(*this, TEXT("After release anyone may pick up"), Fight.PickUpDrop(Bystander, DropB, KillMs + 120000), ECombatResult::Accepted);
    Same(*this, TEXT("The owner finds it taken"), Fight.PickUpDrop(BladeB, DropB, KillMs + 120000), ECombatResult::DropTaken);
    Fight.MoveCombatant(ArcherC, { 0, 0 }, KillMs + 120000);
    Same(*this, TEXT("The owner can still pick up after release"), Fight.PickUpDrop(ArcherC, DropC, KillMs + 120000),
        ECombatResult::Accepted);

    const int64 RespawnAt = Fight.Find(Bandit)->RespawnAtMs;
    TestTrue(TEXT("The camp respawns inside the Party window"),
        KillMs + 15 * 60000 <= RespawnAt && RespawnAt <= KillMs + 30 * 60000);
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
    FEncounterContent Content;
    Content.Families = { { FName(TEXT("Dummy")), 1, 0, 250, 2000, 0, 0, 0 } };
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
        Fight.SetEventActive(Festival, Case.bActive);
        const int32 Player = Fight.AddPlayer(NewCharacter(Hengdao), FIntPoint::ZeroValue);
        const int32 Enemy = Fight.AddSpawnZone(Zone(FName(TEXT("Dummy")), 1, EEncounterTier::Normal, { { 100, 0 } }))[0];
        Fight.SelectTarget(Player, Enemy, 0);
        Fight.StartAbility(Player, HengdaoCut, 1000);
        const FString What = FString::Printf(TEXT("kill at window offset %lld, event %s"),
            Case.KillUtc - StartUtc, Case.bActive ? TEXT("on") : TEXT("off"));
        if (!TestTrue(FString::Printf(TEXT("Killed for %s"), *What), Fight.Find(Enemy)->IsDefeated()))
        {
            continue;
        }
        TestEqual(FString::Printf(TEXT("Lanterns for %s"), *What), CountItem(Fight, Player, Lantern), Case.Lanterns);
        TestEqual(FString::Printf(TEXT("Ordinary coins for %s"), *What), CountItem(Fight, Player, Coin), 10);
        TestEqual(FString::Printf(TEXT("Windowed banners for %s"), *What), CountItem(Fight, Player, Banner), Case.Banners);
        if (const FLootDrop* Drop = FindDrop(Fight, Player, Lantern))
        {
            TestEqual(TEXT("The event row's ID is its idempotency key"), Drop->Key,
                FString::Printf(TEXT("%d:1:%d:Normal.Lantern.Fixture"), Enemy, Player));
        }
        // Switching the event on after the kill and repeating the report changes nothing.
        Fight.SetEventActive(Festival, true);
        TestEqual(TEXT("A late report cannot add event loot"), Fight.GrantKillRewards(Enemy, 1), 0);
        TestEqual(TEXT("Lanterns unchanged"), CountItem(Fight, Player, Lantern), Case.Lanterns);
    }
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

    FCombatEncounter Fight;
    FCharacterProfile Profile = NewCharacter(Hengdao);
    const int32 Player = Fight.AddPlayer(Profile, FIntPoint::ZeroValue);
    TestEqual(TEXT("A new combatant starts at full health"), Fight.Find(Player)->Health, 320);
    Profile.Progress.Level = 1;
    Fight.UpdatePlayerProfile(Player, Profile, 0);
    TestEqual(TEXT("A lower level caps current health"), Fight.Find(Player)->Health, 100);
    Profile.Progress.Level = 12;
    Fight.UpdatePlayerProfile(Player, Profile, 500);
    TestEqual(TEXT("A level up raises the maximum, not current health"), Fight.Find(Player)->Health, 100);
    Fight.AdvanceTo(1499);
    TestEqual(TEXT("No tick before the interval"), Fight.Find(Player)->Health, 100);
    Fight.AdvanceTo(1500);
    TestEqual(TEXT("Out of combat a tick returns 2% of 320"), Fight.Find(Player)->Health, 106);
    Fight.AdvanceTo(2500);
    TestEqual(TEXT("Ticks continue every second"), Fight.Find(Player)->Health, 112);

    // A hit restarts the delay; a defeated character does not regenerate.
    const int32 Brute = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 500, 50, 250, 1000 });
    Fight.SelectTarget(Player, Brute, 2500);
    Fight.StartAbility(Player, HengdaoCut, 2500);
    Fight.AdvanceTo(3500);
    TestEqual(TEXT("A tick due at the hit lands first: 112 + 6 - 50"), Fight.Find(Player)->Health, 68);
    Fight.AdvanceTo(4500);
    TestEqual(TEXT("The hit stopped regeneration"), Fight.Find(Player)->Health, 18);
    Fight.AdvanceTo(5500);
    TestTrue(TEXT("The brute defeats the character"), Fight.Find(Player)->IsDefeated());
    Fight.AdvanceTo(60000);
    TestEqual(TEXT("No regeneration while defeated"), Fight.Find(Player)->Health, 0);
    TestEqual(TEXT("With nobody left the brute resets to full health"), Fight.Find(Brute)->Health, 500);
    Same(*this, TEXT("A defeated character cannot drink"), Fight.UsePotion(Player, 60000), ECombatResult::CasterDefeated);
    return true;
}
}

#endif
