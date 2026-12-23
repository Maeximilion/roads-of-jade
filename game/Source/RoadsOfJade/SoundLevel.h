#pragma once

#include "Containers/ArrayView.h"
#include "Math/UnrealMathUtility.h"

namespace RoadsOfJade
{
// How loud a recording is, against full scale (0 dB). What reaches it is cut off by the sound card and crackles.
struct FSoundLevel
{
    static constexpr float SilenceDb = -100.0f;
    float PeakDb = SilenceDb;
    // The mean of the loudest 400 ms.
    float LoudestDb = SilenceDb;
    int32 Overloaded = 0;
};

inline FSoundLevel MeasureLevel(const TConstArrayView<float> Samples, const int32 Channels, const float Rate)
{
    FSoundLevel Level;
    const int32 Window = FMath::Max(1, FMath::RoundToInt32(0.4f * Rate) * FMath::Max(1, Channels));
    float Peak = 0.0f;
    double Energy = 0.0;
    double Loudest = 0.0;
    for (int32 Index = 0; Index < Samples.Num(); ++Index)
    {
        const float Size = FMath::Abs(Samples[Index]);
        Peak = FMath::Max(Peak, Size);
        Level.Overloaded += Size >= 1.0f ? 1 : 0;
        Energy += FMath::Square(static_cast<double>(Size)) - (Index >= Window ? FMath::Square(static_cast<double>(Samples[Index - Window])) : 0.0);
        Loudest = FMath::Max(Loudest, Energy / Window);
    }
    const auto Db = [](const double Share) { return Share > 1.0e-5 ? static_cast<float>(20.0 * FMath::LogX(10.0, Share)) : FSoundLevel::SilenceDb; };
    Level.PeakDb = Db(Peak);
    Level.LoudestDb = Db(FMath::Sqrt(Loudest));
    return Level;
}
}
