#pragma once

#include "CharacterProfile.h"
#include "Containers/Array.h"
#include "Containers/Map.h"
#include "Math/IntPoint.h"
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
    int32 PlayerMaxHealth;
    int32 TargetCycleRangeCm;
    TMap<EArmorProtection, FCombatArmorModifiers> ChinaArmor;

    const FCombatAbility* FindAbility(FName Id) const;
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

struct FCombatant
{
    int32 Id = 0;
    ECombatantKind Kind = ECombatantKind::Object;
    FIntPoint PositionCm = FIntPoint::ZeroValue;
    int32 Health = 0;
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

    // Enemies
    int32 AttackDamage = 0;
    int32 AttackRangeCm = 0;
    int32 AttackIntervalMs = 0;
    TOptional<int32> AggroId;
    int64 NextAttackMs = 0;

    bool IsDefeated() const { return Health == 0; }
};

// Server-side state of one fight. Client commands carry IDs only; the server clock is the
// only time source and never runs backwards, so the same command sequence gives the same log.
class FCombatEncounter
{
public:
    explicit FCombatEncounter(const FCombatRules& InRules = GetBaseCombatRules()) : Rules(InRules) {}

    int32 AddPlayer(const FCharacterProfile& Profile, FIntPoint PositionCm);
    int32 AddNonPlayer(const FNonPlayerSetup& Setup);

    // World updates decided by other server systems (movement, line of sight, zone membership).
    void MoveCombatant(int32 Id, FIntPoint PositionCm, int64 NowMs);
    void SetHidden(int32 Id, bool bHidden, int64 NowMs);
    void RemoveFromZone(int32 Id, int64 NowMs);
    // The server supplies the profile of the same authenticated character.
    bool UpdatePlayerProfile(int32 Id, const FCharacterProfile& Profile, int64 NowMs);
    bool ReconnectPlayer(int32 Id, const FCharacterProfile& Profile, int64 NowMs);
    void AdvanceTo(int64 NowMs);

    // Client commands.
    ECombatResult SelectTarget(int32 CasterId, int32 TargetId, int64 NowMs);
    ECombatResult SelectNextEnemy(int32 CasterId, int64 NowMs);
    ECombatResult ClearTarget(int32 CasterId, int64 NowMs);
    ECombatResult StartAbility(int32 CasterId, FName AbilityId, int64 NowMs);
    ECombatResult CancelCast(int32 CasterId, int64 NowMs);

    // State of the caster's selection for the target ring of one ability.
    ECombatResult GetTargetStatus(int32 CasterId, FName AbilityId) const;
    TArray<FName> GetAvailableAbilities(int32 PlayerId) const;
    const FCombatant* Find(int32 Id) const;
    const TArray<FCombatEvent>& GetEvents() const { return Events; }
    int64 GetNowMs() const { return NowMs; }

private:
    FCombatant* FindMutable(int32 Id);
    FCombatant* FindCommandablePlayer(int32 Id);
    void ApplyProfile(FCombatant& Player, const FCharacterProfile& Profile);
    static bool CanUseAbility(const FCombatant& Player, const FCombatAbility& Ability);
    const FCombatBuffEffect* FindActiveBuff(const FCombatant& Player) const;
    ECombatResult CheckTarget(const FCombatant& Caster, int32 TargetId, int32 RangeCm, bool bRequireHostile) const;
    void SyncFocus(FCombatant& Player, int64 AtMs) const;
    void ResolveCast(FCombatant& Caster, const FCombatAbility& Ability, int32 TargetId);
    void ResolveEnemyAttack(FCombatant& Enemy);
    void ApplyDamage(FCombatant& Source, FCombatant& Target, FName AbilityId, int32 Amount);
    void Interrupt(FCombatant& Caster, ECombatResult Reason);

    const FCombatRules& Rules;
    TArray<FCombatant> Combatants;
    TArray<FCombatEvent> Events;
    int64 NowMs = 0;
};
}
