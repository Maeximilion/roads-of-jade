#include "EffectLevels.h"

namespace RoadsOfJade
{
EEffectShow ShowEffectLayer(const EEffectLayer Layer, const EEffectSource Source, const FEffectLevels& Levels, const double DistanceCm,
    const int32 PlayingForeign, const FEffectLimits& Limits)
{
    const EEffectLevel Level = Levels[Source];
    // The player's own decoration stays: neither the camera's distance nor a crowd may take it away.
    const auto Decorates = [&](const EEffectLevel From, const int32 RangeCm, const int32 Budget)
    {
        const bool bRoom = Source == EEffectSource::Own || (DistanceCm <= RangeCm && PlayingForeign < Budget);
        return Level >= From && bRoom ? EEffectShow::Full : EEffectShow::Hidden;
    };
    switch (Layer)
    {
    case EEffectLayer::Body:
        return Level == EEffectLevel::SignalsOnly ? EEffectShow::Hidden : Level == EEffectLevel::Reduced ? EEffectShow::Small : EEffectShow::Full;
    case EEffectLayer::Decor:
        return Decorates(EEffectLevel::Standard, Limits.DecorRangeCm, Limits.DecorBudget);
    case EEffectLayer::Extra:
        return Decorates(EEffectLevel::Ultra, Limits.ExtraRangeCm, Limits.ExtraBudget);
    default:
        return EEffectShow::Full;
    }
}
}
