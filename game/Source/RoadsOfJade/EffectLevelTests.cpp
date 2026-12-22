#include "EffectLevels.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::EffectLevelTests
{
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEffectLevelTest, "RoadsOfJade.EffectLevels.Layers",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FEffectLevelTest::RunTest(const FString& Parameters)
{
    constexpr EEffectShow Off = EEffectShow::Hidden;
    constexpr EEffectShow Small = EEffectShow::Small;
    constexpr EEffectShow Full = EEffectShow::Full;
    const EEffectLayer Layers[] = { EEffectLayer::Signal, EEffectLayer::Body, EEffectLayer::Decor, EEffectLayer::Extra };
    // Rows: signals only, reduced, standard, ultra. Columns: signal, body, decor, extra.
    const EEffectShow Expected[][4] = { { Full, Off, Off, Off }, { Full, Small, Off, Off }, { Full, Full, Full, Off }, { Full, Full, Full, Full } };
    constexpr int32 Sources = static_cast<int32>(EEffectSource::Count);
    constexpr int32 LevelCount = static_cast<int32>(EEffectLevel::Count);
    const auto Same = [this](const FString& What, const EEffectShow Actual, const EEffectShow Wanted)
    {
        TestEqual(What, static_cast<int32>(Actual), static_cast<int32>(Wanted));
    };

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
        Same(TEXT("The last decor of the budget"), ShowEffectLayer(EEffectLayer::Decor, Source, Ultra, 0.0, Limits.DecorBudget - 1), Full);
        Same(TEXT("Decor over the budget"), ShowEffectLayer(EEffectLayer::Decor, Source, Ultra, 0.0, Limits.DecorBudget), Off);
        Same(TEXT("The last extra of the budget"), ShowEffectLayer(EEffectLayer::Extra, Source, Ultra, 0.0, Limits.ExtraBudget - 1), Full);
        Same(TEXT("Extra over the budget"), ShowEffectLayer(EEffectLayer::Extra, Source, Ultra, 0.0, Limits.ExtraBudget), Off);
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
