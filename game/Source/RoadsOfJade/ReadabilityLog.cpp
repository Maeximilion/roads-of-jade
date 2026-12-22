#include "ReadabilityLog.h"

namespace RoadsOfJade
{
void FReadabilityLog::Read(const FCombatEncounter& Fight, const int32 PlayerId)
{
    const TArray<FCombatEvent>& Events = Fight.GetEvents();
    if (&Fight != Seen || Events.Num() < Cursor)
    {
        Seen = &Fight;
        Cursor = 0;
    }
    NowMs = Fight.GetNowMs();
    const FCombatant* Player = Fight.Find(PlayerId);
    for (; Cursor < Events.Num(); ++Cursor)
    {
        const FCombatEvent& Event = Events[Cursor];
        if (Event.Type != ECombatEventType::AreaStruck || Event.TargetId != PlayerId)
        {
            continue;
        }
        // The hits of an impact follow it at the same moment.
        bool bHit = false;
        for (int32 Next = Cursor + 1; Next < Events.Num() && Events[Next].TimeMs == Event.TimeMs; ++Next)
        {
            bHit |= Events[Next].Type == ECombatEventType::Hit && Events[Next].SourceId == Event.SourceId && Events[Next].TargetId == PlayerId;
        }
        // Who was already defeated, gone or hidden walked out of nothing.
        if (!bHit && (!Player || Player->IsDefeated() || Player->bGone || Player->bHidden))
        {
            continue;
        }
        ++(bHit ? Hit : Evaded);
        Rows += FString::Printf(TEXT("%lld;heavy;%s;%s\n"), Event.TimeMs, *Event.AbilityId.ToString(), bHit ? TEXT("hit") : TEXT("evaded"));
    }
}

void FReadabilityLog::AddResponse(const double Milliseconds)
{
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
    return FString::Printf(TEXT("heavy attacks: %d of %d walked out of; key to picture: %d presses, median %.1f ms, 95%% within %.1f ms"),
        Evaded, Evaded + Hit, Responses.Num(), GetResponse(0.5), GetResponse(0.95));
}
}
