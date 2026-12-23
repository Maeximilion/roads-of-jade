#include "HudMotion.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::HudMotionTests
{
constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSlidingBarTest, "RoadsOfJade.HudMotion.SlidingBar", TestFlags)

bool FSlidingBarTest::RunTest(const FString& Parameters)
{
    constexpr double Frame = 1.0 / 60.0;
    FSlidingBar Bar;
    Bar.Step(1, 320.0, 320.0, Frame);
    TestEqual(TEXT("A new owner starts at its value"), Bar.Shown, 320.0);

    Bar.Step(1, 220.0, 320.0, Frame);
    TestEqual(TEXT("One step covers a tenth of the rest"), Bar.Shown, 310.0, 0.0001);
    Bar.Step(1, 220.0, 320.0, Frame);
    TestEqual(TEXT("The next step covers a tenth of what is left"), Bar.Shown, 301.0, 0.0001);
    TestTrue(TEXT("The lost part stays as a ghost"), Bar.GhostLow() == 220.0 && Bar.GhostHigh() == 320.0);

    FSlidingBar Slow;
    Slow.Step(1, 320.0, 320.0, Frame);
    Slow.Step(1, 220.0, 320.0, 2.0 * Frame);
    TestEqual(TEXT("The frame rate does not change the pace"), Slow.Shown, Bar.Shown, 0.0001);
    Slow.Step(1, 220.0, 320.0, -1.0);
    TestEqual(TEXT("Time never runs backwards"), Slow.Shown, Bar.Shown, 0.0001);

    for (int32 Step = 0; Step < 120; ++Step)
    {
        Bar.Step(1, 220.0, 320.0, Frame);
    }
    TestEqual(TEXT("The bar arrives exactly"), Bar.Shown, 220.0);
    TestTrue(TEXT("The ghost is gone"), Bar.GhostLow() == 220.0 && Bar.GhostHigh() == 220.0);

    Bar.Step(1, 270.0, 320.0, Frame);
    TestTrue(TEXT("A gain shows its ghost ahead of the bar"), Bar.GhostLow() == 220.0 && Bar.GhostHigh() == 270.0 && Bar.Shown < 270.0);
    Bar.Step(2, 40.0, 150.0, Frame);
    TestTrue(TEXT("Another target does not slide"), Bar.Shown == 40.0 && Bar.GhostLow() == 40.0 && Bar.GhostHigh() == 40.0);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBeadBurnTest, "RoadsOfJade.HudMotion.CordClock", TestFlags)

bool FBeadBurnTest::RunTest(const FString& Parameters)
{
    const auto Burning = [](const int64 LeftMs)
    {
        FString Beads;
        for (int32 Bead = 0; Bead < 5; ++Bead)
        {
            const float Burn = GetBeadBurn(Bead, 5, LeftMs, 60000);
            Beads += Burn >= 1.0f ? TEXT('1') : Burn <= 0.0f ? TEXT('0') : TEXT('~');
        }
        return Beads;
    };
    // Bead 0, the first character, is the bottom one.
    TestEqual(TEXT("All burn at the start"), Burning(60000), FString(TEXT("11111")));
    TestEqual(TEXT("The top bead burns until the last second of its fifth"), Burning(49000), FString(TEXT("11111")));
    TestEqual(TEXT("Then it goes out"), Burning(48500), FString(TEXT("1111~")));
    TestEqual(TEXT("Half a second is half the flame"), GetBeadBurn(4, 5, 48500, 60000), 0.5f);
    TestEqual(TEXT("After a fifth it is out"), Burning(48000), FString(TEXT("11110")));
    TestEqual(TEXT("From top to bottom"), Burning(12500), FString(TEXT("1~000")));
    TestEqual(TEXT("The bottom bead is the last"), Burning(5000), FString(TEXT("10000")));
    TestEqual(TEXT("Over"), Burning(0), FString(TEXT("00000")));
    TestEqual(TEXT("Nothing burns after the end"), Burning(-3000), FString(TEXT("00000")));
    for (const TPair<int64, float>& At : { TPair<int64, float>(60000, 0.0f), { 58500, 0.5f }, { 57000, 1.0f }, { 1000, 1.0f }, { 500, 0.5f }, { 0, 0.0f }, { -3000, 0.0f } })
    {
        TestEqual(FString::Printf(TEXT("Light on the portrait with %lld ms left"), At.Key), GetUnleashLight(At.Key, 60000), At.Value, 0.001f);
    }
    return true;
}
}

#endif
