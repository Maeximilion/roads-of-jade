#pragma once

#include "CoreTypes.h"

// Which layers of a combat effect a client draws (docs/combat-signals.md, "Effect levels"). Only appearance: the
// server, hits, ranges and timing never depend on it.
namespace RoadsOfJade
{
// Saved as its number.
enum class EEffectLevel : uint8
{
    SignalsOnly,
    Reduced,
    Standard,
    Ultra,
    Count,
};

enum class EEffectLayer : uint8
{
    // Danger, direction, start, area and hit. Never suppressed.
    Signal,
    // The effect itself.
    Body,
    // Sparks, dust, afterglow.
    Decor,
    // Extra fullness for Ultra.
    Extra,
};

// Whose effect it is. Enemies, and a group member who has become hostile, count as Others.
enum class EEffectSource : uint8
{
    Own,
    Group,
    Others,
    Count,
};

enum class EEffectShow : uint8
{
    Hidden,
    // Smaller and shorter than authored.
    Small,
    Full,
};

// The player's choice per source. The defaults wait for the owner's comparison (#27).
struct FEffectLevels
{
    EEffectLevel Levels[static_cast<int32>(EEffectSource::Count)] = { EEffectLevel::Standard, EEffectLevel::Standard, EEffectLevel::Standard };

    EEffectLevel& operator[](const EEffectSource Source) { return Levels[static_cast<int32>(Source)]; }
    EEffectLevel operator[](const EEffectSource Source) const { return Levels[static_cast<int32>(Source)]; }
};

// Where decoration of the group and others ends. Start values for measurements, not decided.
struct FEffectLimits
{
    int32 DecorRangeCm = 3000;
    int32 ExtraRangeCm = 1500;
    // Effects of the group and others that already play.
    int32 DecorBudget = 24;
    int32 ExtraBudget = 8;
};

// DistanceCm is from the camera to the effect; PlayingForeign counts the running effects of the group and others.
EEffectShow ShowEffectLayer(EEffectLayer Layer, EEffectSource Source, const FEffectLevels& Levels, double DistanceCm,
    int32 PlayingForeign, const FEffectLimits& Limits = FEffectLimits());
}
