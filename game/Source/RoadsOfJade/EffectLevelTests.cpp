#include "EffectLevels.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::EffectLevelTests
{
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEffectLevelTest, "RoadsOfJade.EffectLevels.Layers",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FEffectLevelTest::RunTest(const FString& Parameters)
{
    constexpr bool Off = false;
    constexpr bool Full = true;
    const EEffectLayer Layers[] = { EEffectLayer::Signal, EEffectLayer::Body, EEffectLayer::Decor, EEffectLayer::Extra };
    constexpr int32 LevelCount = static_cast<int32>(EEffectLevel::Count);
    // Rows: signals only, standard, ultra. Columns: signal, body, decor, extra.
    const bool Expected[][4] = { { Full, Off, Off, Off }, { Full, Full, Full, Off }, { Full, Full, Full, Full } };
    constexpr int32 Sources = static_cast<int32>(EEffectSource::Count);
    static_assert(UE_ARRAY_COUNT(Expected) == LevelCount);
    const auto Same = [this](const FString& What, const bool bActual, const bool bWanted) { TestEqual(What, bActual, bWanted); };

    // Each source follows its own level, whatever the other two are set to.
    for (int32 Source = 0; Source < Sources; ++Source)
    {
        for (int32 Level = 0; Level < LevelCount; ++Level)
        {
            for (const EEffectLevel Rest : { EEffectLevel::SignalsOnly, EEffectLevel::Ultra })
            {
                FEffectLevels Levels{ { Rest, Rest, Rest } };
                Levels[static_cast<EEffectSource>(Source)] = static_cast<EEffectLevel>(Level);
                for (int32 Layer = 0; Layer < 4; ++Layer)
                {
                    Same(FString::Printf(TEXT("Source %d, level %d, layer %d"), Source, Level, Layer),
                        ShowEffectLayer(Layers[Layer], static_cast<EEffectSource>(Source), Levels, 0.0, 0), Expected[Level][Layer]);
                }
            }
        }
    }

    // Distance and number take only decoration, and never the player's own.
    const FEffectLevels Ultra{ { EEffectLevel::Ultra, EEffectLevel::Ultra, EEffectLevel::Ultra } };
    const FEffectLimits Limits;
    for (const EEffectSource Source : { EEffectSource::Group, EEffectSource::Others })
    {
        Same(TEXT("Decor at its range"), ShowEffectLayer(EEffectLayer::Decor, Source, Ultra, Limits.DecorRangeCm, 0), Full);
        Same(TEXT("Decor beyond its range"), ShowEffectLayer(EEffectLayer::Decor, Source, Ultra, Limits.DecorRangeCm + 1.0, 0), Off);
        Same(TEXT("Extra at its range"), ShowEffectLayer(EEffectLayer::Extra, Source, Ultra, Limits.ExtraRangeCm, 0), Full);
        Same(TEXT("Extra beyond its range"), ShowEffectLayer(EEffectLayer::Extra, Source, Ultra, Limits.ExtraRangeCm + 1.0, 0), Off);
        for (const EEffectLayer Layer : { EEffectLayer::Decor, EEffectLayer::Extra })
        {
            Same(TEXT("The last of the budget"), ShowEffectLayer(Layer, Source, Ultra, 0.0, Limits.UltraBudget - 1), Full);
            Same(TEXT("Over the budget"), ShowEffectLayer(Layer, Source, Ultra, 0.0, Limits.UltraBudget), Off);
        }
        const FEffectLevels Standard;
        Same(TEXT("The last decor at Standard"), ShowEffectLayer(EEffectLayer::Decor, Source, Standard, 0.0, Limits.StandardBudget - 1), Full);
        Same(TEXT("Standard ends before Ultra"), ShowEffectLayer(EEffectLayer::Decor, Source, Standard, 0.0, Limits.StandardBudget), Off);
        Same(TEXT("where Ultra goes on"), ShowEffectLayer(EEffectLayer::Decor, Source, Ultra, 0.0, Limits.StandardBudget), Full);
        Same(TEXT("The body stays in a distant crowd"), ShowEffectLayer(EEffectLayer::Body, Source, Ultra, 1.0e7, 10000), Full);
        Same(TEXT("Danger stays in a distant crowd at the lowest level"),
            ShowEffectLayer(EEffectLayer::Signal, Source, FEffectLevels{ { EEffectLevel::SignalsOnly, EEffectLevel::SignalsOnly, EEffectLevel::SignalsOnly } },
                1.0e7, 10000), Full);
    }
    Same(TEXT("The own decor stays in a crowd"), ShowEffectLayer(EEffectLayer::Decor, EEffectSource::Own, Ultra, 1.0e7, 10000), Full);
    Same(TEXT("The own extra stays in a crowd"), ShowEffectLayer(EEffectLayer::Extra, EEffectSource::Own, Ultra, 1.0e7, 10000), Full);
    return true;
}
}

#endif
