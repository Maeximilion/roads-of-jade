#pragma once

#include "CharacterProfile.h"
#include "Containers/Set.h"
#include "EncounterRules.h"
#include "Containers/Array.h"
#include "Containers/Map.h"
#include "Math/IntPoint.h"
#include "Math/RandomStream.h"
#include "Misc/Optional.h"
#include "UObject/NameTypes.h"

namespace RoadsOfJade
{
struct FCombatBuffEffect
{
    int32 DurationMs = 0;
    int32 WeaponDamagePercent = 100;
    int32 IncomingDamagePercent = 100;
};

struct FCombatArmorModifiers
{
    int32 IncomingDamagePercent = 100;
    int32 SpellDamagePercent = 100;
};

// Prototype values; tuning belongs to playtests.
struct FCombatAbility
{
    FName Id;
    FName Weapon;
    int32 RangeCm;
    // 0 resolves on submission.
    int32 CastMs;
    int32 CooldownMs;
    int32 FocusCost;
    int32 Damage;
    FName Element = NAME_None;
    bool bRequiresWeaponMastery = false;
    FCombatBuffEffect SelfBuff{};

    bool IsSelfBuff() const { return SelfBuff.DurationMs > 0; }
};

struct FCombatRules
{
    TArray<FCombatAbility> Abilities;
    int32 GlobalCooldownMs;
    int32 MaxFocus;
    // One focus point returns per interval.
    int32 FocusRegenIntervalMs;
    // Maximum health at level 1.
    int32 PlayerMaxHealth;
    int32 TargetCycleRangeCm;
    TMap<EArmorProtection, FCombatArmorModifiers> ChinaArmor;
    int32 PlayerHealthPerLevel = 20;
    // Out of combat a player regains a share of maximum health per interval, starting after the delay.
    int32 HealthRegenDelayMs = 5000;
    int32 HealthRegenIntervalMs = 1000;
    int32 HealthRegenPercent = 2;
    int32 PotionHealPercent = 40;
    int32 PotionCooldownMs = 15000;
    // A drop its owner leaves becomes free for every player after this time.
    int32 DropReleaseMs = 120000;
    int32 PickupRangeCm = 300;

    const FCombatAbility* FindAbility(FName Id) const;
    int32 GetPlayerMaxHealth(int32 Level) const;
};

const FCombatRules& GetBaseCombatRules();

enum class ECombatantKind : uint8
{
    Player,
    Enemy,
    Trader,
    Object,
};

enum class ECombatResult : uint8
{
    Accepted,
    UnknownCaster,
    CasterDefeated,
    UnknownTarget,
    NoTarget,
    TargetGone,
    TargetNotHostile,
    TargetDefeated,
    TargetHidden,
    TargetOutOfRange,
    UnknownAbility,
    AbilityNotEquipped,
    AlreadyCasting,
    GlobalCooldown,
    AbilityCooldown,
    NotEnoughFocus,
    NotCasting,
    NoPotion,
    PotionCooldown,
    HealthFull,
    UnknownDrop,
    DropTaken,
    DropNotFree,
    InventoryFull,
    // Reasons a server support report is refused.
    InvalidReport,
    DuplicateReport,
    NotEngaged,
    // Reasons an accepted cast ends without a hit.
    CasterMoved,
    CastCancelled,
    LoadoutChanged,
};

enum class ECombatEventType : uint8
{
    Hit,
    Defeated,
    CastInterrupted,
    BuffApplied,
    // AbilityId carries the tier ID and Amount the level.
    Spawned,
    // An enemy returned to its initial state; its contributions so far no longer count.
    Reset,
    Healed,
    // TargetId carries the drop ID, AbilityId the item and Amount the quantity.
    PickedUp,
};

struct FCombatEvent
{
    int64 TimeMs;
    ECombatEventType Type;
    int32 SourceId;
    int32 TargetId;
    FName AbilityId;
    int32 Amount;
    ECombatResult Reason;

    bool operator==(const FCombatEvent& Other) const
    {
        return TimeMs == Other.TimeMs && Type == Other.Type && SourceId == Other.SourceId
            && TargetId == Other.TargetId && AbilityId == Other.AbilityId && Amount == Other.Amount
            && Reason == Other.Reason;
    }
};

// Non-player participants. Only enemies with a positive interval attack.
struct FNonPlayerSetup
{
    ECombatantKind Kind = ECombatantKind::Enemy;
    FIntPoint PositionCm = FIntPoint::ZeroValue;
    int32 MaxHealth = 1;
    int32 AttackDamage = 0;
    int32 AttackRangeCm = 0;
    int32 AttackIntervalMs = 0;
};

struct FActiveCombatBuff
{
    FName AbilityId;
    int64 EndsMs;
};

// Contribution log for reward decisions (#54 builds the Unique's chests on it).
enum class EContributionKind : uint8
{
    // A player's effective hit on an enemy.
    Damage,
    // An enemy's attack on a player: Intended before armor and buffs, Actual the health lost.
    ThreatTaken,
    // Support that other server systems report once per key.
    Interrupt,
    Intercept,
    Healing,
    ShieldConsumed,
    BuffEffect,
    Cleanse,
    Revive,
};

struct FContribution
{
    int32 EnemyId;
    int32 Life;
    int32 Phase;
    int32 SourceId;
    int32 TargetId;
    EContributionKind Kind;
    int32 Intended;
    int32 Actual;
};

// Interrupt and Intercept need an engaged enemy; the other kinds need a beneficiary this enemy has hurt.
struct FSupportReport
{
    FString Key;
    EContributionKind Kind = EContributionKind::Healing;
    int32 SourceId = 0;
    int32 BeneficiaryId = 0;
    int32 EnemyId = 0;
    int32 Amount = 0;
};

struct FKillRecord
{
    int32 EnemyId;
    int32 Life;
    EEncounterTier Tier;
    int32 Level;
    FName LootProfile;
    int32 Experience;
    FIntPoint PositionCm;
    int64 TimeMs;
    // Players with their own effective damage or accepted support in this life, ascending.
    TArray<int32> Eligible;
    bool bRewardsDecided = false;
};

// Grant keys are "<enemy>:<life>:<player>:<loot row or Experience>"; persistence (G04) stores them once.
struct FExperienceGrant
{
    FString Key;
    int32 PlayerId;
    int32 Amount;
};

struct FLootDrop
{
    int32 Id;
    FString Key;
    int32 OwnerId;
    FName Item;
    int32 Quantity;
    FIntPoint PositionCm;
    int64 FreeMs;
    int32 TakenBy = 0;
};

struct FCombatant
{
    int32 Id = 0;
    ECombatantKind Kind = ECombatantKind::Object;
    FIntPoint PositionCm = FIntPoint::ZeroValue;
    int32 Health = 0;
    int32 MaxHealth = 0;
    bool bHidden = false;
    bool bGone = false;

    // Players
    FName Origin;
    FName Weapon;
    FName TrainedWeapon;
    TArray<FName> TrainedElements;
    FCombatArmorModifiers Armor;
    TOptional<FActiveCombatBuff> ActiveBuff;
    int32 Focus = 0;
    int64 FocusUpdatedMs = 0;
    TOptional<int32> TargetId;
    int64 GlobalReadyMs = 0;
    TMap<FName, int64> AbilityReadyMs;
    FName CastAbility;
    int32 CastTargetId = 0;
    int64 CastEndsMs = 0;
    bool bCasting = false;
    int64 NextRegenMs = 0;
    int32 Potions = 0;
    int64 PotionReadyMs = 0;

    // Enemies
    int32 AttackDamage = 0;
    int32 AttackRangeCm = 0;
    int32 AttackIntervalMs = 0;
    TOptional<int32> AggroId;
    int64 NextAttackMs = 0;
    EEncounterTier Tier = EEncounterTier::Normal;
    int32 Level = 1;
    FName LootProfile;
    int32 Experience = 0;
    FIntPoint HomeCm = FIntPoint::ZeroValue;
    int32 MoveCmPerSecond = 0;
    // Zero: no leash.
    int32 LeashRangeCm = 0;
    int32 ZoneIndex = INDEX_NONE;
    // Rises with every respawn and reset; a kill is identified by enemy ID and life.
    int32 Life = 1;
    int32 Phase = 0;
    int64 RespawnAtMs = 0;

    bool IsDefeated() const { return Health == 0; }
};

// Server-side state of one fight. Client commands carry IDs only; the server clock is the
// only time source and never runs backwards, so the same command sequence gives the same log.
class FCombatEncounter
{
public:
    explicit FCombatEncounter(const FCombatRules& InRules = GetBaseCombatRules(),
        const FEncounterContent& InContent = GetChinaEncounterContent(), int32 InSeed = 0, int64 InStartUtcMs = 0)
        : Rules(InRules), Content(InContent), Seed(InSeed), StartUtcMs(InStartUtcMs), Random(InSeed) {}

    int32 AddPlayer(const FCharacterProfile& Profile, FIntPoint PositionCm);
    int32 AddNonPlayer(const FNonPlayerSetup& Setup);
    // Spawns the zone's enemies and returns their IDs; empty if the zone is invalid or a tier is locked at its level.
    TArray<int32> AddSpawnZone(const FSpawnZone& Zone);

    // World updates decided by other server systems (movement, line of sight, zone membership).
    void MoveCombatant(int32 Id, FIntPoint PositionCm, int64 NowMs);
    void SetHidden(int32 Id, bool bHidden, int64 NowMs);
    void RemoveFromZone(int32 Id, int64 NowMs);
    // The server supplies the profile of the same authenticated character.
    bool UpdatePlayerProfile(int32 Id, const FCharacterProfile& Profile, int64 NowMs);
    bool ReconnectPlayer(int32 Id, const FCharacterProfile& Profile, int64 NowMs);
    void AdvanceTo(int64 NowMs);
    bool SetPotions(int32 PlayerId, int32 Count);
    void SetEventActive(FName Event, bool bActive);
    ECombatResult RecordSupport(const FSupportReport& Report, int64 NowMs);
    // Decides the rewards of one kill once; a duplicate or late report returns 0.
    int32 GrantKillRewards(int32 EnemyId, int32 Life);

    // Client commands.
    ECombatResult SelectTarget(int32 CasterId, int32 TargetId, int64 NowMs);
    ECombatResult SelectNextEnemy(int32 CasterId, int64 NowMs);
    ECombatResult ClearTarget(int32 CasterId, int64 NowMs);
    ECombatResult StartAbility(int32 CasterId, FName AbilityId, int64 NowMs);
    ECombatResult CancelCast(int32 CasterId, int64 NowMs);
    ECombatResult UsePotion(int32 PlayerId, int64 NowMs);
    // bInventoryFull comes from the server's inventory, never from the client.
    ECombatResult PickUpDrop(int32 PlayerId, int32 DropId, int64 NowMs, bool bInventoryFull = false);

    // State of the caster's selection for the target ring of one ability.
    ECombatResult GetTargetStatus(int32 CasterId, FName AbilityId) const;
    TArray<FName> GetAvailableAbilities(int32 PlayerId) const;
    const FCombatant* Find(int32 Id) const;
    const TArray<FCombatEvent>& GetEvents() const { return Events; }
    int64 GetNowMs() const { return NowMs; }
    const TArray<FContribution>& GetContributions() const { return Contributions; }
    const TArray<FKillRecord>& GetKills() const { return Kills; }
    const TArray<FExperienceGrant>& GetExperienceGrants() const { return ExperienceGrants; }
    const TArray<FLootDrop>& GetDrops() const { return Drops; }

private:
    FCombatant* FindMutable(int32 Id);
    FCombatant* FindCommandablePlayer(int32 Id);
    void ApplyProfile(FCombatant& Player, const FCharacterProfile& Profile);
    static bool CanUseAbility(const FCombatant& Player, const FCombatAbility& Ability);
    const FCombatBuffEffect* FindActiveBuff(const FCombatant& Player) const;
    ECombatResult CheckTarget(const FCombatant& Caster, int32 TargetId, int32 RangeCm, bool bRequireHostile) const;
    void SyncFocus(FCombatant& Player, int64 AtMs) const;
    void SyncHealth(FCombatant& Player, int64 AtMs) const;
    void SpawnEnemy(FCombatant& Enemy);
    void StartNewLife(FCombatant& Enemy);
    void ResetEnemy(FCombatant& Enemy);
    FCombatant* FindNextContributor(const FCombatant& Enemy);
    bool CanChase(const FCombatant& Enemy, const FCombatant* Target) const;
    void RecordKill(FCombatant& Enemy);
    void ResolveCast(FCombatant& Caster, const FCombatAbility& Ability, int32 TargetId);
    void ResolveEnemyAttack(FCombatant& Enemy);
    void ApplyDamage(FCombatant& Source, FCombatant& Target, FName AbilityId, int32 Amount, int32 Intended);
    void Interrupt(FCombatant& Caster, ECombatResult Reason);

    const FCombatRules& Rules;
    const FEncounterContent& Content;
    const int32 Seed;
    const int64 StartUtcMs;
    FRandomStream Random;
    TArray<FCombatant> Combatants;
    TArray<FSpawnZone> Zones;
    TSet<FName> ActiveEvents;
    // shortcut: logs live in memory for one server process; persistence and pruning come with G04.
    TArray<FCombatEvent> Events;
    TArray<FContribution> Contributions;
    TSet<FString> SupportKeys;
    TArray<FKillRecord> Kills;
    TArray<FExperienceGrant> ExperienceGrants;
    TArray<FLootDrop> Drops;
    int64 NowMs = 0;
};
}
