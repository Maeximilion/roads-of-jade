#pragma once

#include "Math/UnrealMathUtility.h"

// Movement of the combat HUD as plain numbers (docs/design/combat-hud.md, "Bars" and "The cord"). The server's values
// are shown as they are; only the drawing follows them with a delay.
namespace RoadsOfJade
{
// A bar that slides to its value, fast first and then slower. The changed part stays as a ghost until it arrives.
struct FSlidingBar
{
    double Shown = 0.0;

    // Each 60th of a second covers a tenth of the rest. A new owner, for example another target, starts at its value.
    void Step(const int32 NewOwner, const double Value, const double Max, const double DeltaSeconds)
    {
        if (NewOwner != Owner)
        {
            Owner = NewOwner;
            Shown = Start = Value;
        }
        Shown += (Value - Shown) * (1.0 - FMath::Pow(0.9, FMath::Max(0.0, DeltaSeconds) * 60.0));
        const double Rest = FMath::Abs(Value - Shown);
        Shown = Rest < Max * 0.001 ? Value : Shown;
        Start = Rest < Max * 0.02 ? Shown : Start;
        Target = Value;
    }

    double GhostLow() const { return FMath::Min(Start, Target); }
    double GhostHigh() const { return FMath::Max(Start, Target); }

private:
    double Start = 0.0;
    double Target = 0.0;
    int32 Owner = 0;
};

// How strongly a bead burns, 0 to 1, with bead 0 at the bottom. Each bead stands for an equal part of the unleashing;
// the top-most one that still burns goes out over the last second of its part.
inline float GetBeadBurn(const int32 Bead, const int32 Beads, const int64 LeftMs, const int64 DurationMs)
{
    return static_cast<float>(FMath::Clamp((LeftMs - static_cast<double>(DurationMs) * Bead / Beads) / 1000.0, 0.0, 1.0));
}

// How far the unleashing has come over the portrait, 0 to 1: in over three seconds, out within the last one.
inline float GetUnleashLight(const int64 LeftMs, const int64 DurationMs)
{
    return static_cast<float>(FMath::SmoothStep(0.0, 3000.0, static_cast<double>(DurationMs - LeftMs)) * FMath::SmoothStep(0.0, 1000.0, static_cast<double>(LeftMs)));
}
}
