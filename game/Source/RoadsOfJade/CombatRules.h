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

enum class EPotionKind : uint8
{
    // Heals a fixed amount per grade in five steps over 4 s.
    Health,
    // Heals a percentage of maximum health at once.
    HealthPercent,
    // Restores a percentage of maximum health and focus at once.
    Vigor,
    // Raises the regeneration rate by a percentage for a while.
    Regeneration,
    Count,
};

// Prototype values (owner decision 21; amounts are balance proposals for #55).
struct FPotion
{
    FName Id;
    EPotionKind Kind;
    int32 MinLevel;
    // Health per grade, the percentage of the percent kinds, or the regeneration bonus in percent.
    int32 Amount;
    // Each kind has its own lock.
    int32 LockMs;
    int32 DurationMs = 0;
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
    // Regeneration as in Silkroad Online (owner decision 20): a share of maximum health per tick while
    // standing still or sitting, nothing in a tick that saw a move or an attack.
    int32 RegenIntervalMs = 4000;
    int32 StandingRegenPermille = 8;
    int32 SittingRegenPermille = 80;
    int32 PostureChangeMs = 1500;
    // Hate per hit in percent of the damage dealt (owner decision 24).
    int32 HatePercent = 115;
    // Loot claim on ordinary enemies (owner decision 23).
    int32 ClaimLapseMs = 60000;
    int32 ClaimMinHatePercent = 10;
    // Each pickup stage: the claim holder, then the aggro holder at the kill, then everyone.
    int32 DropStageMs = 60000;
    int32 PickupRangeCm = 300;
    TArray<FPotion> Potions;

    const FCombatAbility* FindAbility(FName Id) const;
    const FPotion* FindPotion(FName Id) const;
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
    UnknownItem,
    NoPotion,
    PotionCooldown,
    LevelTooLow,
    HealthFull,
    // Posture: sitting or changing posture blocks abilities.
    Seated,
    AlreadySeated,
    NotSeated,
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
    // Players with their own effective damage or accepted support in this life, ascending (Uniques, #54).
    TArray<int32> Eligible;
    // Ordinary enemies: the loot claim, the aggro holder and each player's hate at the kill.
    int32 ClaimId = 0;
    int32 AggroHolderId = 0;
    TMap<int32, int64> Hate;
    bool bRewardsDecided = false;
};

// Grant keys: "<enemy>:<life>:<player>:Experience" for experience, "<enemy>:<life>:<loot row>" for the one
// roll of an ordinary kill and "<enemy>:<life>:<player>:<loot row>" for a Unique's personal loot.
// Persistence (G04) stores each key once.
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
    // The owner alone until OwnerUntilMs, then the second owner alone until FreeMs, then everyone.
    int64 OwnerUntilMs;
    int32 SecondOwnerId;
    int64 FreeMs;
    int32 TakenBy = 0;
};

struct FHealStep
{
    FName PotionId;
    int32 Amount;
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
    bool bSeated = false;
    // Sitting down and standing up take a moment; nothing regenerates and no ability starts before it.
    int64 PostureReadyMs = 0;
    // The last move or attack; a regeneration tick after one within the interval restores nothing.
    int64 LastActiveMs = MIN_int64 / 2;
    int32 RegenBonusPercent = 0;
    int64 RegenBonusEndsMs = 0;
    TMap<FName, int32> Potions;
    int64 PotionReadyMs[static_cast<uint8>(EPotionKind::Count)] = {};
    TArray<FHealStep> HealQueue;
    int64 NextHealStepMs = 0;

    // Enemies
    int32 AttackDamage = 0;
    int32 AttackRangeCm = 0;
    int32 AttackIntervalMs = 0;
    // The target seat; only enemies that attack hold one.
    TOptional<int32> AggroId;
    int64 NextAttackMs = 0;
    int64 TargetLastHitMs = 0;
    // The challenger seat of the hate rule.
    int32 ChallengerId = 0;
    int64 ChallengerLastHitMs = 0;
    // Hate per player in this life.
    TMap<int32, int64> Hate;
    // The first attacker of this life and since when the claim holder is away (dead, gone or beyond the leash).
    int32 ClaimId = 0;
    int64 ClaimAwaySinceMs = -1;
    // The claim holder was away for longer than the lapse time; coming back does not undo it.
    bool bClaimLapsed = false;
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
    bool SetPotions(int32 PlayerId, FName PotionId, int32 Count);
    bool IsSpawnPointArmed(int32 ZoneIndex) const { return ZoneArmed.IsValidIndex(ZoneIndex) && ZoneArmed[ZoneIndex]; }
    void SetEventActive(FName Event, bool bActive, int64 NowMs);
    ECombatResult RecordSupport(const FSupportReport& Report, int64 NowMs);
    // Decides the rewards of one kill once; a duplicate or late report returns 0.
    int32 GrantKillRewards(int32 EnemyId, int32 Life);

    // Client commands.
    ECombatResult SelectTarget(int32 CasterId, int32 TargetId, int64 NowMs);
    ECombatResult SelectNextEnemy(int32 CasterId, int64 NowMs);
    ECombatResult ClearTarget(int32 CasterId, int64 NowMs);
    ECombatResult StartAbility(int32 CasterId, FName AbilityId, int64 NowMs);
    ECombatResult CancelCast(int32 CasterId, int64 NowMs);
    ECombatResult UsePotion(int32 PlayerId, FName PotionId, int64 NowMs);
    ECombatResult Sit(int32 PlayerId, int64 NowMs);
    ECombatResult Stand(int32 PlayerId, int64 NowMs);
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
    void Heal(FCombatant& Player, FName PotionId, int32 Amount);
    void AddHate(FCombatant& Enemy, const FCombatant& Player, int32 Damage);
    void RefreshClaims(const FCombatant& Player);
    void SpawnEnemy(FCombatant& Enemy);
    void StartNewLife(FCombatant& Enemy);
    void ResetEnemy(FCombatant& Enemy);
    FCombatant* FindNextTarget(const FCombatant& Enemy);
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
    TArray<bool> ZoneArmed;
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
