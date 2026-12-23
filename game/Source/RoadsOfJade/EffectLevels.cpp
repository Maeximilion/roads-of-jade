#include "EffectLevels.h"

namespace RoadsOfJade
{
bool ShowEffectLayer(const EEffectLayer Layer, const EEffectSource Source, const FEffectLevels& Levels, const double DistanceCm,
    const int32 PlayingForeign, const FEffectLimits& Limits)
{
    const EEffectLevel Level = Levels[Source];
    // The player's own decoration stays: neither the camera's distance nor a crowd may take it away.
    const int32 Budget = Level == EEffectLevel::Ultra ? Limits.UltraBudget : Limits.StandardBudget;
    const auto HasRoom = [&](const int32 RangeCm) { return Source == EEffectSource::Own || (DistanceCm <= RangeCm && PlayingForeign < Budget); };
    switch (Layer)
    {
    case EEffectLayer::Body:
        return Level >= EEffectLevel::Standard;
    case EEffectLayer::Decor:
        return Level >= EEffectLevel::Standard && HasRoom(Limits.DecorRangeCm);
    case EEffectLayer::Extra:
        return Level >= EEffectLevel::Ultra && HasRoom(Limits.ExtraRangeCm);
    default:
        return true;
    }
}
}
