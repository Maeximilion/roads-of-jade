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

// An announced attack of a stronger enemy; a Normal enemy only uses its basic strike.
struct FEnemySkill
{
    FName Id;
    int32 WindUpMs;
    int32 DamagePercent;
    // Chance per attack in per mille, drawn anew each time, so the skill can also come twice in a row (owner decision
    // 56). With several skills, the first in the list whose draw succeeds. 250 is a prototype value for #55.
    int32 ChancePermille;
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
    // The basic strike's announcement; the interval runs from strike to strike and is never shorter.
    int32 WindUpMs = 0;
    TArray<FEnemySkill> Skills;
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
