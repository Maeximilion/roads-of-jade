#include "ReadabilityLog.h"

#include "Algo/AnyOf.h"
#include "Math/RandomStream.h"

namespace RoadsOfJade
{
namespace
{
// Start value of #27: eight of ten.
constexpr int32 PassPercent = 80;
constexpr int64 QuestionGapMs = 6000;
constexpr int64 AnswerMs = 4000;
// A hit of somebody else is only asked about when no own one was near it.
// The two hits of an own blow leave half a second of each interval.
constexpr int64 ApartMs = 350;
}

void FReadabilityLog::StartOwnHits(const int32 InQuestions, const int32 Seed)
{
    Questions = InQuestions;
    Told.Reset();
    for (int32 Index = 0; Index < Questions; ++Index)
    {
        Told.Add(Index % 2 == 0);
    }
    FRandomStream Random(Seed);
    for (int32 Index = Told.Num() - 1; Index > 0; --Index)
    {
        Told.Swap(Index, Random.RandRange(0, Index));
    }
}

void FReadabilityLog::AnswerOwnHit(const bool bOwn)
{
    if (IsAsking())
    {
        const bool bRight = bOwn == Told[0];
        ToldApart += bRight ? 1 : 0;
        CloseQuestion(bRight ? TEXT("right") : TEXT("wrong"));
    }
}

void FReadabilityLog::CloseQuestion(const TCHAR* Result)
{
    Rows += FString::Printf(TEXT("%lld;ownhit;%s;%s;%lld\n"), NowMs, Told[0] ? TEXT("own") : TEXT("other"), Result, NowMs - AskedMs);
    Told.RemoveAt(0);
    LastAskedMs = NowMs;
    AskedMs = -1;
}

void FReadabilityLog::StartTrial(const int32 InPractice, const int32 InCounted)
{
    Practice = InPractice;
    Counted = InCounted;
}

void FReadabilityLog::Read(const FCombatEncounter& Fight, const int32 PlayerId)
{
    const TArray<FCombatEvent>& Events = Fight.GetEvents();
    if (&Fight != Seen || Events.Num() < Cursor)
    {
        Seen = &Fight;
        Cursor = 0;
        Signs.Reset();
        // The question goes with its fight and comes again in the next one.
        AskedMs = -1;
        // Each fight has its own clock from zero.
        LastAskedMs = 0;
        LastOwnHitMs = -10000;
    }
    NowMs = Fight.GetNowMs();
    if (IsAsking() && NowMs - AskedMs >= AnswerMs)
    {
        CloseQuestion(TEXT("none"));
    }
    const FCombatant* Player = Fight.Find(PlayerId);
    for (; Cursor < Events.Num(); ++Cursor)
    {
        const FCombatEvent& Event = Events[Cursor];
        if (Event.Type == ECombatEventType::AttackWindUp && Event.TargetId == PlayerId && Player)
        {
            Signs.Add(Event.SourceId, FSign{ Event.TimeMs, Player->PositionCm });
        }
        if (const FCombatant* Source = Event.Type == ECombatEventType::Hit ? Fight.Find(Event.SourceId) : nullptr; Source && Source->Kind == ECombatantKind::Player && Event.TargetId != Event.SourceId)
        {
            const bool bOwn = Event.SourceId == PlayerId;
            LastOwnHitMs = bOwn ? Event.TimeMs : LastOwnHitMs;
            if (bOwn && AskedMs == NowMs && !Told[0])
            {
                // Asked about somebody else's hit in this same picture, which now shows an own one too: ask another time.
                AskedMs = -1;
            }
            const bool bThreatened = Algo::AnyOf(Signs, [&Fight](const TPair<int32, FSign>& Sign) { const FCombatant* Enemy = Fight.Find(Sign.Key); return Enemy && Enemy->IsWindingUpHeavy(); });
            // An event from before this read is no longer on the screen.
            if (!IsAsking() && Told.Num() > 0 && Practice == 0 && !bThreatened && Told[0] == bOwn && NowMs - Event.TimeMs < 100
                && NowMs - LastAskedMs >= QuestionGapMs && (bOwn || Event.TimeMs - LastOwnHitMs >= ApartMs))
            {
                AskedMs = NowMs;
            }
        }
        // Who was already defeated, gone or hidden at the impact walked out of nothing.
        if (Event.Type != ECombatEventType::AreaStruck || Event.TargetId != PlayerId || Event.Reason != ECombatResult::Accepted || AreHeavyCounted())
        {
            continue;
        }
        // The hits of an impact follow it at the same moment.
        bool bHit = false;
        for (int32 Next = Cursor + 1; Next < Events.Num() && Events[Next].TimeMs == Event.TimeMs; ++Next)
        {
            bHit |= Events[Next].Type == ECombatEventType::Hit && Events[Next].SourceId == Event.SourceId && Events[Next].TargetId == PlayerId;
        }
        const bool bPractice = Practice > 0;
        bPractice ? --Practice : ++(bHit ? Hit : Evaded);
        FSign Sign = Signs.FindRef(Event.SourceId, FSign{ Event.TimeMs });
        if (Sign.bSeen && !bHit)
        {
            // Out since the last read, so at the latest now.
            const int64 AtImpactMs = Event.TimeMs - Sign.StartMs;
            Sign.LeftMs = Sign.LeftMs < 0 ? AtImpactMs : Sign.LeftMs;
            Sign.MovedMs = Sign.MovedMs < 0 ? AtImpactMs : Sign.MovedMs;
        }
        const auto Ms = [](const int64 Value) { return Value < 0 ? FString() : FString::Printf(TEXT("%lld"), Value); };
        Rows += FString::Printf(TEXT("%lld;%s;%s;%s;%lld;%s;%s\n"), Event.TimeMs, bPractice ? TEXT("practice") : TEXT("heavy"), *Event.AbilityId.ToString(),
            bHit ? TEXT("hit") : TEXT("evaded"), Event.TimeMs - Sign.StartMs, *Ms(Sign.MovedMs), *Ms(bHit ? Sign.FirstLeftMs : Sign.LeftMs));
    }
    for (TPair<int32, FSign>& Sign : Signs)
    {
        const FCombatant* Enemy = Fight.Find(Sign.Key);
        if (!Player || !Enemy || !Enemy->IsWindingUpHeavy())
        {
            continue;
        }
        const int64 SinceMs = NowMs - Sign.Value.StartMs;
        Sign.Value.bSeen = true;
        if (Sign.Value.MovedMs < 0 && Player->PositionCm != Sign.Value.PlayerCm)
        {
            Sign.Value.MovedMs = SinceMs;
        }
        Sign.Value.LeftMs = IsInArea(*Enemy, Player->PositionCm) ? -1 : Sign.Value.LeftMs < 0 ? SinceMs : Sign.Value.LeftMs;
        Sign.Value.FirstLeftMs = Sign.Value.FirstLeftMs < 0 ? Sign.Value.LeftMs : Sign.Value.FirstLeftMs;
    }
}

void FReadabilityLog::AddResponse(const double Milliseconds)
{
    if (Practice > 0 || IsTrialOver())
    {
        return;
    }
    Responses.Add(Milliseconds);
    Rows += FString::Printf(TEXT("%lld;response;;%.1f\n"), NowMs, Milliseconds);
}

double FReadabilityLog::GetResponse(const double Share) const
{
    if (Responses.IsEmpty())
    {
        return 0.0;
    }
    TArray<double> Sorted = Responses;
    Sorted.Sort();
    return Sorted[FMath::Clamp(FMath::CeilToInt32(Share * Sorted.Num()) - 1, 0, Sorted.Num() - 1)];
}

FString FReadabilityLog::TakeRows()
{
    return MoveTemp(Rows);
}

FString FReadabilityLog::GetSummary() const
{
    const bool bPassed = Evaded * 100 >= Counted * PassPercent && ToldApart * 100 >= Questions * PassPercent;
    return FString::Printf(TEXT("heavy attacks: %d of %d walked out of; key to picture: %d presses, median %.1f ms, 95%% within %.1f ms"),
        Evaded, Evaded + Hit, Responses.Num(), GetResponse(0.5), GetResponse(0.95))
        + (Questions == 0 ? FString() : FString::Printf(TEXT("; own hits told apart: %d of %d"), ToldApart, Questions - Told.Num()))
        + (Counted == 0 ? TEXT("") : !IsTrialOver() ? TEXT("; trial not finished")
            : bPassed ? TEXT("; trial passed") : TEXT("; trial not passed"));
}
}
