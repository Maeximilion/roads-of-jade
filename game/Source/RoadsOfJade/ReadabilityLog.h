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
    // A trial: the first heavy attacks are practice and only leave a row, the next ones count, and then it is over.
    void StartTrial(int32 InPractice, int32 InCounted);
    bool IsTrialOver() const { return AreHeavyCounted() && Told.IsEmpty(); }

    // Asks this many times, half after a hit of the player and half after one of somebody else, in mixed order, whether
    // the hit was the player's own. Only after the practice, and never while a heavy attack on the player winds up.
    void StartOwnHits(int32 Questions, int32 Seed);
    bool IsAsking() const { return AskedMs >= 0; }
    // What the open question is about; for the scripted player only.
    bool IsAskedOwn() const { return IsAsking() && Told[0]; }
    // Since the open question appeared, in ms.
    int64 GetAskingMs() const { return IsAsking() ? NowMs - AskedMs : 0; }
    void AnswerOwnHit(bool bOwn);
    int32 GetToldApart() const { return ToldApart; }

    // Reads new events; heavy attacks on this player count as walked out of or as a hit.
    void Read(const FCombatEncounter& Fight, int32 PlayerId);
    // From reading a key to handing the picture with its answer to the graphics card.
    void AddResponse(double Milliseconds);

    int32 GetEvaded() const { return Evaded; }
    int32 GetHit() const { return Hit; }
    // The value that this share of the responses does not exceed; 0 without any.
    double GetResponse(double Share) const;

    // Rows since the last call, "fight ms;what;attack;value" each. A heavy attack adds ";sign;moved;left": from its start
    // to the impact, to the player's first step and to leaving the area, in ms and empty for never. Leaving is the last time
    // for who got away and the first time for who was hit, so a hit with it means out and in again. A question gives
    // "ownhit;own or other;right, wrong or none;ms to the answer".
    FString TakeRows();
    FString GetSummary() const;

private:
    // Only compared, never followed: the fight may be gone.
    const FCombatEncounter* Seen = nullptr;
    int64 NowMs = 0;
    int32 Cursor = 0;
    int32 Practice = 0;
    // 0 outside a trial.
    int32 Counted = 0;
    int32 Evaded = 0;
    int32 Hit = 0;
    // The attacks on the player that wind up now, by enemy.
    struct FSign
    {
        int64 StartMs;
        FIntPoint PlayerCm;
        int64 MovedMs = -1;
        int64 LeftMs = -1;
        int64 FirstLeftMs = -1;
        // Read at least once before the impact.
        bool bSeen = false;
    };
    TMap<int32, FSign> Signs;
    TArray<double> Responses;
    FString Rows;

    bool AreHeavyCounted() const { return Counted > 0 && Evaded + Hit >= Counted; }
    void CloseQuestion(const TCHAR* Result);
    // The questions still to come, true for a hit of the player; the first one is open while AskedMs is set.
    TArray<bool> Told;
    int32 Questions = 0;
    int32 ToldApart = 0;
    int64 AskedMs = -1;
    int64 LastAskedMs = 0;
    int64 LastOwnHitMs = -10000;
};
}
