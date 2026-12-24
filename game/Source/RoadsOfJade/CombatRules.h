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
    // After a hit on an enemy that lives on, the server goes on with the basic attack (owner decision 62).
    bool bHandsOver = false;

    bool IsSelfBuff() const { return SelfBuff.DurationMs > 0; }
};

// The plain attack of a weapon: no cast, no focus, no mastery. Range, interval and damage are prototype values for #55.
struct FBasicAttack
{
    FName Id;
    FName Weapon;
    int32 RangeCm;
    // From swing to swing; stopping and starting again does not shorten it.
    int32 IntervalMs;
    // Of each hit.
    int32 Damage;
    // One blow can strike more than once; all its hits land before the next blow is due.
    int32 Hits = 1;
    int32 HitGapMs = 0;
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

// The unleashing: killed enemies fill the orbs, a full bar transforms the character for a while. Earning, strength
// and duration follow Silkroad Online's berserk; the channel is ours (owner decisions 48 to 51). Prototype values.
struct FUnleashRules
{
    int32 MaxOrbs = 5;
    int32 ChannelMs = 1500;
    int32 DurationMs = 60000;
    int32 DamagePercent = 200;
    int32 MoveSpeedPercent = 200;
    // Chance of one orb per kill and participant, in hundredths of a percent.
    int32 OrbChance = 800;
    int32 GiantOrbFactor = 5;
    // Each level the player is further above the enemy than the grace lowers the chance, down to the minimum.
    int32 GraceLevels = 5;
    int32 ChancePerLevel = 25;
    int32 MinOrbChance = 25;
    // Participation: share of the hate on an ordinary enemy, of the maximum health of a Unique.
    int32 MinHatePercent = 10;
    int32 MinUniquePercent = 1;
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
    FUnleashRules Unleash{};
    TArray<FBasicAttack> BasicAttacks{};
    // How often a running attack looks again at a target out of reach, and takes a step towards it.
    int32 AttackRetryMs = 100;
    // Speed on foot, a prototype value; GetMoveSpeedPercent scales it.
    int32 WalkCmPerSecond = 500;

    const FCombatAbility* FindAbility(FName Id) const;
    const FBasicAttack* FindBasicAttack(FName Weapon) const;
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

// The signs of the minimap, one per kind as in the reference: no job, guild or enmity of a player shows there.
enum class EMapSign : uint8
{
    Player,
    Npc,
    Enemy,
    Unique,
};

// All a client learns about a sign: no name, no ID and nothing of what somebody carries.
struct FMapSign
{
    EMapSign Sign = EMapSign::Player;
    FIntPoint PositionCm = FIntPoint::ZeroValue;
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
    AlreadyUnleashed,
    NotEnoughOrbs,
    AlreadyAttacking,
    // Reasons a server support report is refused.
    InvalidReport,
    DuplicateReport,
    NotEngaged,
    // Reasons an accepted cast ends without a hit.
    CasterMoved,
    CastCancelled,
    LoadoutChanged,
    // A running attack gave way to an ability.
    Replaced,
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
    // An enemy starts its attack AbilityId on TargetId; Amount carries the time to the impact. A Hit (light), an
    // AreaStruck (heavy) or a CastInterrupted with the same IDs ends it.
    AttackWindUp,
    // The impact of a heavy attack, also when nobody is hit; Amount carries how many are. A Hit for each follows.
    // Reason tells whether its target TargetId was gone, defeated or hidden at that moment.
    AreaStruck,
    // An orb flies from the enemy SourceId to the player TargetId; Amount is the player's new count.
    OrbGained,
    UnleashChannel,
    Unleashed,
    UnleashEnded,
    // The player SourceId attacks the enemy TargetId; AbilityId carries the basic attack and Amount its interval.
    AttackStarted,
    // Reason tells why; Accepted after the single swing of a player without auto attack.
    AttackEnded,
    // The queued ability AbilityId of the player SourceId could not start; Reason tells why.
    QueueRefused,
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
    // Which hit of one blow, 0 for the first.
    int32 HitIndex = 0;

    bool operator==(const FCombatEvent& Other) const
    {
        return TimeMs == Other.TimeMs && Type == Other.Type && SourceId == Other.SourceId
            && TargetId == Other.TargetId && AbilityId == Other.AbilityId && Amount == Other.Amount
            && Reason == Other.Reason && HitIndex == Other.HitIndex;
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

enum class EUnleashState : uint8
{
    None,
    Channel,
    Active,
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
    // A stand-in of the test arena: seen by everyone, struck by no heavy attack.
    bool bBystander = false;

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
    // The one ability that starts when the running action and the shared cooldown are over, none if empty.
    FName QueuedAbility;
    // On the way to a target out of reach: the target, 0 while the ability only waits, and the next try.
    int32 QueueTargetId = 0;
    int64 QueueRetryMs = 0;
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
    int32 Orbs = 0;
    EUnleashState UnleashState = EUnleashState::None;
    // End of the channel or of the unleashing.
    int64 UnleashEndsMs = 0;
    // The player's preference. Off until the client states it, so the server repeats nothing nobody asked for.
    bool bAutoAttack = false;
    // The enemy under attack, 0 for none; it stays when the player selects another target.
    int32 AttackTargetId = 0;
    int64 NextSwingMs = 0;
    int64 SwingReadyMs = 0;
    // The blow that still has hits to land, null for none. It goes on when the attack ends: a stop or another action only
    // keeps the next blow from coming, as in Silkroad Online.
    const FBasicAttack* Blow = nullptr;
    int32 BlowTargetId = 0;
    int32 BlowHits = 0;
    int64 NextHitMs = 0;
    // The earliest next step towards a target out of reach; it counts across a stop and a new start too.
    int64 StepReadyMs = 0;

    // Enemies
    FName Family;
    int32 AttackDamage = 0;
    int32 AttackRangeCm = 0;
    int32 AttackIntervalMs = 0;
    // Of the light attack.
    int32 WindUpMs = 0;
    // Attacks started in this life.
    int32 AttackCount = 0;
    // The running attack, null for a plain strike; target and area are locked when the wind-up starts.
    bool bWindingUp = false;
    const FEnemyAttack* Attack = nullptr;
    FName WindUpSkill;
    int32 WindUpTargetId = 0;
    int32 WindUpDamage = 0;
    int64 WindUpEndsMs = 0;
    // The area of a heavy attack: a lane from From to To, or a circle around From.
    FIntPoint AreaFromCm = FIntPoint::ZeroValue;
    FIntPoint AreaToCm = FIntPoint::ZeroValue;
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
    bool IsWindingUpHeavy() const { return bWindingUp && Attack && Attack->bHeavy; }
};

// Whether the point lies in the locked area of the enemy's heavy attack.
bool IsInArea(const FCombatant& Enemy, FIntPoint PointCm);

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
    void SetBystander(int32 Id);
    void RemoveFromZone(int32 Id, int64 NowMs);
    // The server supplies the profile of the same authenticated character.
    bool UpdatePlayerProfile(int32 Id, const FCharacterProfile& Profile, int64 NowMs);
    bool ReconnectPlayer(int32 Id, const FCharacterProfile& Profile, int64 NowMs);
    void AdvanceTo(int64 NowMs);
    bool SetPotions(int32 PlayerId, FName PotionId, int32 Count);
    // Loads the stored orbs of the character.
    bool SetOrbs(int32 PlayerId, int32 Count);
    // Speed on foot for the movement check; a mount or caravan keeps its own speed.
    int32 GetMoveSpeedPercent(int32 PlayerId) const;
    bool IsSpawnPointArmed(int32 ZoneIndex) const { return ZoneArmed.IsValidIndex(ZoneIndex) && ZoneArmed[ZoneIndex]; }
    void SetEventActive(FName Event, bool bActive, int64 NowMs);
    ECombatResult RecordSupport(const FSupportReport& Report, int64 NowMs);
    // Decides the rewards of one kill once; a duplicate or late report returns 0.
    int32 GrantKillRewards(int32 EnemyId, int32 Life);

    // Client commands.
    ECombatResult SelectTarget(int32 CasterId, int32 TargetId, int64 NowMs);
    ECombatResult SelectNextEnemy(int32 CasterId, int64 NowMs);
    ECombatResult ClearTarget(int32 CasterId, int64 NowMs);
    // During a cast, the channel or the shared cooldown the ability is queued instead and replaces the one queued before.
    ECombatResult StartAbility(int32 CasterId, FName AbilityId, int64 NowMs);
    // Ends a running cast, or else a running attack; either way the queued ability is dropped.
    ECombatResult CancelCast(int32 CasterId, int64 NowMs);
    // Attacks the selected enemy with the weapon's basic attack: again and again with auto attack, following it, else once.
    ECombatResult StartAttack(int32 PlayerId, int64 NowMs);
    ECombatResult SetAutoAttack(int32 PlayerId, bool bEnabled, int64 NowMs);
    ECombatResult UsePotion(int32 PlayerId, FName PotionId, int64 NowMs);
    ECombatResult Unleash(int32 PlayerId, int64 NowMs);
    ECombatResult Sit(int32 PlayerId, int64 NowMs);
    ECombatResult Stand(int32 PlayerId, int64 NowMs);
    // bInventoryFull comes from the server's inventory, never from the client.
    ECombatResult PickUpDrop(int32 PlayerId, int32 DropId, int64 NowMs, bool bInventoryFull = false);

    // Everybody else the viewer may see on the minimap, up to its farthest reach. Decided here, so that a hidden player
    // never reaches a client.
    static constexpr int32 MapReachCm = 16000;
    TArray<FMapSign> GetMapSigns(int32 ViewerId) const;

    // State of the caster's selection for the target ring of one ability.
    ECombatResult GetTargetStatus(int32 CasterId, FName AbilityId) const;
    // The same for the basic attack.
    ECombatResult GetAttackStatus(int32 PlayerId) const;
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
    ECombatResult CheckAbilityUser(const FCombatant& Caster, const FCombatAbility* Ability) const;
    // When the running action and the shared cooldown are over.
    static int64 GetFreeMs(const FCombatant& Player);
    int64 GetQueueDueMs(const FCombatant& Player) const;
    // Starts the ability now, or takes a step towards a target out of reach and keeps it queued.
    ECombatResult UseAbility(FCombatant& Caster, const FCombatAbility& Ability, int32 TargetId);
    ECombatResult BeginAbility(FCombatant& Caster, const FCombatAbility& Ability, int32 TargetId);
    void StartQueued(FCombatant& Player);
    void StepIntoReach(FCombatant& Player, int32 TargetId, int32 RangeCm);
    void ResolveCast(FCombatant& Caster, const FCombatAbility& Ability, int32 TargetId);
    int32 ScaleWeaponDamage(const FCombatant& Player, int32 Damage) const;
    void BeginAttack(FCombatant& Player, int32 TargetId);
    void Swing(FCombatant& Player);
    void EndAttack(FCombatant& Player, ECombatResult Reason);
    void LandHit(FCombatant& Player);
    void StartEnemyAttack(FCombatant& Enemy);
    const FEnemyAttack* ChooseAttack(const FCombatant& Enemy) const;
    void ResolveEnemyStrike(FCombatant& Enemy);
    void StrikeArea(FCombatant& Enemy);
    void HitPlayer(FCombatant& Enemy, FCombatant& Target);
    void CancelWindUp(FCombatant& Enemy, ECombatResult Reason);
    void AdvanceUnleash(FCombatant& Player);
    void EndUnleash(FCombatant& Player, ECombatResult Reason);
    void GrantOrbs(const FKillRecord& Kill);
    // Seeded by the key: a replayed decision rolls the same result.
    int32 Roll(const FString& Key, int32 OutOf) const;
    bool RollChance(const FString& Key, int32 Chance, int32 OutOf) const { return Roll(Key, OutOf) < Chance; }
    void ApplyDamage(FCombatant& Source, FCombatant& Target, FName AbilityId, int32 Amount, int32 Intended, int32 HitIndex = 0);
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
