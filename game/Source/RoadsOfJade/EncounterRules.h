#pragma once

#include "Containers/Array.h"
#include "Math/IntPoint.h"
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

struct FEncounterContent
{
    TArray<FEnemyFamily> Families;
    TArray<FLootRow> Loot;

    const FEnemyFamily* FindFamily(FName Id) const;
};

const FEncounterContent& GetChinaEncounterContent();

struct FSpawnZone
{
    FName Family;
    int32 Level = 1;
    EEncounterTier Tier = EEncounterTier::Normal;
    // A spawn may take this tier instead, for example a Champion in place of a Normal enemy.
    EEncounterTier UpgradeTier = EEncounterTier::Normal;
    int32 UpgradePermille = 0;
    TArray<FIntPoint> Candidates;
    int32 MaxActive = 1;
};
}
