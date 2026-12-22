#pragma once

#include "Containers/Array.h"
#include "Math/IntPoint.h"
#include "Math/RandomStream.h"
#include "UObject/NameTypes.h"

namespace RoadsOfJade
{
// Stable tier IDs of docs/china-encounter-tiers.md.
enum class EEncounterTier : uint8
{
    Normal,
    Champion,
    Giant,
    Unique,
    Party,
    PartyChampion,
    PartyGiant,
};

// Percentages of a Normal enemy of the same family. Prototype values from the catalog.
struct FEncounterTierRules
{
    FName Id;
    // Lowest area level at which the tier may spawn.
    int32 UnlockLevel;
    int32 HealthPercent;
    int32 DamagePercent;
    // For the client's silhouette scale; never changes hit or attack range.
    int32 SizePercent;
    int32 ExperiencePercent;
    int32 RespawnMinMs;
    int32 RespawnMaxMs;
};

const FEncounterTierRules& GetTierRules(EEncounterTier Tier);

// Where a heavy attack lands. Place and size are fixed when the attack starts, who is hit only at the impact.
enum class EAttackArea : uint8
{
    // Light attacks: the target that was in reach at the start.
    Target,
    // From the enemy through the place of the target: LengthCm long and HalfWidthCm to each side.
    Lane,
    // LengthCm around the enemy.
    AroundSelf,
};

// One attack of a species (owner decision 87): a light one always hits, a heavy one hits an area that can be left.
struct FEnemyAttack
{
    FName Id;
    // From the start of the attack to its impact.
    int32 StrikeMs = 0;
    // Each attack is drawn anew by weight, so a heavy one can also come twice in a row (owner decision 56).
    int32 Weight = 1;
    bool bHeavy = false;
    int32 DamagePercent = 100;
    EAttackArea Area = EAttackArea::Target;
    int32 LengthCm = 0;
    int32 HalfWidthCm = 0;
};

// Normal-tier values of one enemy family. A Unique family carries its own values.
struct FEnemyFamily
{
    FName Id;
    int32 Health;
    int32 Damage;
    int32 AttackRangeCm;
    int32 AttackIntervalMs;
    int32 MoveCmPerSecond;
    // Distance from home beyond which the enemy gives up its target.
    int32 LeashRangeCm;
    int32 Experience;
    // The same for every tier of the species, a light one first. The interval runs from one light impact to the next.
    // Without attacks the family strikes at once with its damage.
    TArray<FEnemyAttack> Attacks;
};

struct FLootRow
{
    // Stable row ID and idempotency key: it is part of every grant key, so it never changes once shipped.
    FName Id;
    // A tier ID, or the family ID of a named Unique with its own loot.
    FName Profile;
    int32 MinLevel;
    int32 MaxLevel;
    FName Item;
    int32 ChancePermille;
    int32 Quantity;
    // A row with an event applies only while it is active; a row with EndUtcMs only for kills in [StartUtcMs, EndUtcMs).
    FName Event = NAME_None;
    int64 StartUtcMs = 0;
    int64 EndUtcMs = 0;
};

// Per-spawn chances in per mille (owner decisions 18 and 19; the party base chance is a balance proposal).
struct FSpawnRates
{
    int32 ChampionPermille = 84;
    int32 GiantPermille = 15;
    // Every ordinary spawn, for everyone.
    int32 PartyBasePermille = 5;
    // A spawn point that a group kill armed, until a party enemy appears there.
    int32 PartyArmedPermille = 495;
};

struct FSpawnRoll
{
    EEncounterTier Tier = EEncounterTier::Normal;
    // The party roll succeeded, even where the level turned it into a plain tier.
    bool bPartyRolled = false;
};

// Rolls the tier of an ordinary spawn. A tier locked at the level falls back to the next lower one, as in
// Silkroad Online: a Party Giant below 30 becomes a Giant, a Giant at 10 a Champion, a Champion below 10 a Normal.
FSpawnRoll RollSpawnTier(int32 Level, bool bArmed, const FSpawnRates& Rates, FRandomStream& Random);

struct FEncounterContent
{
    TArray<FEnemyFamily> Families;
    TArray<FLootRow> Loot;
    FSpawnRates Rates;

    const FEnemyFamily* FindFamily(FName Id) const;
};

const FEncounterContent& GetChinaEncounterContent();

// An ordinary zone rolls each spawn's tier; a Unique zone always spawns its Unique.
struct FSpawnZone
{
    FName Family;
    int32 Level = 1;
    bool bUnique = false;
    TArray<FIntPoint> Candidates;
    int32 MaxActive = 1;
};
}
