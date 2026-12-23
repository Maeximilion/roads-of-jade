#pragma once

#include "CombatRules.h"
#include "Containers/UnrealString.h"

namespace RoadsOfJade
{
// Counts for the readability test of #27 (docs/readability-test.md). It only reads the fight; nothing on the screen
// tells the test person that it runs.
class FReadabilityLog
{
public:
    // Reads new events; heavy attacks on this player count as walked out of or as a hit.
    void Read(const FCombatEncounter& Fight, int32 PlayerId);
    // From reading a key to handing the picture with its answer to the graphics card.
    void AddResponse(double Milliseconds);

    int32 GetEvaded() const { return Evaded; }
    int32 GetHit() const { return Hit; }
    // The value that this share of the responses does not exceed; 0 without any.
    double GetResponse(double Share) const;

    // Rows since the last call, "fight ms;what;attack;value" each.
    FString TakeRows();
    FString GetSummary() const;

private:
    // Only compared, never followed: the fight may be gone.
    const FCombatEncounter* Seen = nullptr;
    int64 NowMs = 0;
    int32 Cursor = 0;
    int32 Evaded = 0;
    int32 Hit = 0;
    TArray<double> Responses;
    FString Rows;
};
}
