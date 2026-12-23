#pragma once

#include "CombatRules.h"

namespace RoadsOfJade
{
// Stand-in players of the combat arena (docs/combat-arena.md, "Other players"). They fight and unleash beside the
// player so that competing effects can be judged. They are strangers: no group, no healing, no loot, and the player's
// own fight goes on as if they were not there.
class FArenaOthers
{
public:
    static constexpr int32 Most = 9;

    struct FOther
    {
        int32 PlayerId = 0;
        // A target of its own that never dies and never strikes.
        int32 TargetId = 0;
    };

    // Joins a fresh fight; Count is cut to 0 to Most.
    void Join(FCombatEncounter& Fight, const FCharacterProfile& Character, int32 Count, int64 NowMs);
    // Gives the commands that are due. Call it before the fight moves on.
    void Play(FCombatEncounter& Fight, int64 NowMs);

    const TArray<FOther>& Get() const { return Others; }

private:
    TArray<FOther> Others;
    int64 NextStepMs = 0;
    int32 Steps = 0;
};
}
