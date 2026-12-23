#include "ActionBars.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

namespace RoadsOfJade::ActionBarTests
{
namespace
{
const FName Cut(TEXT("HengdaoCut"));
const FName Slash(TEXT("RisingSlash"));
const FName Guard(TEXT("HengdaoGuard"));
const FName Potion(TEXT("HealthPotion1"));

constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;
const FVector2D FullHd(1920.0, 1080.0);

FActionSlotRef MainSlot(const int32 Index) { return { EActionBar::Main, Index }; }
FActionSlotRef OwnSlot(const int32 Index) { return { EActionBar::Own, Index }; }

bool Same(FAutomationTestBase& Test, const TCHAR* What, const EActionBarResult Actual, const EActionBarResult Expected)
{
    return Test.TestEqual(What, static_cast<int32>(Actual), static_cast<int32>(Expected));
}

bool Inside(const FActionBars& Bars, const FVector2D Screen, const float Scale)
{
    const FVector2D TopLeft = Bars.GetOwnBarPosition(Screen, Scale);
    const FVector2D BottomRight = TopLeft + Bars.GetOwnBarSize(Scale);
    return TopLeft.X >= 0.0 && TopLeft.Y >= 0.0 && BottomRight.X <= Screen.X + 0.001 && BottomRight.Y <= Screen.Y + 0.001;
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FActionBarContentTest, "RoadsOfJade.ActionBars.AssignSwapClear", TestFlags)

bool FActionBarContentTest::RunTest(const FString& Parameters)
{
    FActionBars Bars;
    Same(*this, TEXT("Assign from the window"), Bars.Assign(MainSlot(0), Cut), EActionBarResult::Accepted);
    Same(*this, TEXT("Assign to the own bar"), Bars.Assign(OwnSlot(3), Potion), EActionBarResult::Accepted);
    Same(*this, TEXT("Window content replaces"), Bars.Assign(MainSlot(1), Guard), EActionBarResult::Accepted);
    Bars.Assign(MainSlot(1), Slash);
    TestEqual(TEXT("Replaced content"), Bars.Get(MainSlot(1)), Slash);

    Same(*this, TEXT("Swap inside the main bar"), Bars.Move(MainSlot(0), MainSlot(1)), EActionBarResult::Accepted);
    TestEqual(TEXT("Swapped first"), Bars.Get(MainSlot(0)), Slash);
    TestEqual(TEXT("Swapped second"), Bars.Get(MainSlot(1)), Cut);
    Same(*this, TEXT("Swap between bars"), Bars.Move(OwnSlot(3), MainSlot(0)), EActionBarResult::Accepted);
    TestEqual(TEXT("Own content now on the main bar"), Bars.Get(MainSlot(0)), Potion);
    TestEqual(TEXT("Main content now on the own bar"), Bars.Get(OwnSlot(3)), Slash);
    Same(*this, TEXT("Move onto an empty slot"), Bars.Move(OwnSlot(3), OwnSlot(9)), EActionBarResult::Accepted);
    TestTrue(TEXT("Source of a move to an empty slot is empty"), Bars.Get(OwnSlot(3)).IsNone());

    Same(*this, TEXT("Clear"), Bars.Clear(MainSlot(1)), EActionBarResult::Accepted);
    TestTrue(TEXT("Cleared slot"), Bars.Get(MainSlot(1)).IsNone());

    const FString Before = Bars.Save();
    Same(*this, TEXT("Empty content is no assignment"), Bars.Assign(MainSlot(2), NAME_None), EActionBarResult::NoContent);
    Same(*this, TEXT("Slot past the pages"), Bars.Assign(MainSlot(40), Cut), EActionBarResult::InvalidSlot);
    Same(*this, TEXT("Negative slot"), Bars.Clear(OwnSlot(-1)), EActionBarResult::InvalidSlot);
    Same(*this, TEXT("Slot past the own bar"), Bars.Move(OwnSlot(10), MainSlot(0)), EActionBarResult::InvalidSlot);
    TestEqual(TEXT("Refused changes leave the bars"), Bars.Save(), Before);
    TestTrue(TEXT("Invalid slot reads empty"), Bars.Get(MainSlot(99)).IsNone());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FActionBarLockTest, "RoadsOfJade.ActionBars.Locks", TestFlags)

bool FActionBarLockTest::RunTest(const FString& Parameters)
{
    FActionBars Bars;
    Bars.Assign(MainSlot(0), Cut);
    Bars.Assign(OwnSlot(0), Potion);
    Bars.Options.bLockSlots = true;
    const FString Before = Bars.Save();
    Same(*this, TEXT("Locked: no drop from the window"), Bars.Assign(MainSlot(1), Guard), EActionBarResult::SlotsLocked);
    Same(*this, TEXT("Locked: no drop on the own bar"), Bars.Assign(OwnSlot(1), Guard), EActionBarResult::SlotsLocked);
    Same(*this, TEXT("Locked: no swap"), Bars.Move(MainSlot(0), OwnSlot(0)), EActionBarResult::SlotsLocked);
    Same(*this, TEXT("Locked: no clear"), Bars.Clear(OwnSlot(0)), EActionBarResult::SlotsLocked);
    TestEqual(TEXT("Locked slots stay as they were"), Bars.Save(), Before);
    TestEqual(TEXT("Locked slots can still be read"), Bars.Get(MainSlot(0)), Cut);

    Bars.Options.bLockSlots = false;
    Bars.Options.bLockBar = true;
    const FVector2D Position = Bars.GetOwnBarPosition(FullHd, 1.0f);
    Same(*this, TEXT("Locked bar does not move"), Bars.MoveOwnBar(FVector2D(10.0, 10.0), FullHd, 1.0f), EActionBarResult::BarLocked);
    TestEqual(TEXT("Locked bar keeps its place"), Bars.GetOwnBarPosition(FullHd, 1.0f), Position);
    Same(*this, TEXT("Locked bar keeps its slots open"), Bars.Move(MainSlot(0), OwnSlot(0)), EActionBarResult::Accepted);
    Bars.Options.bLockBar = false;
    Same(*this, TEXT("Unlocked bar moves"), Bars.MoveOwnBar(FVector2D(10.0, 10.0), FullHd, 1.0f), EActionBarResult::Accepted);
    TestEqual(TEXT("Moved bar"), Bars.GetOwnBarPosition(FullHd, 1.0f), FVector2D(10.0, 10.0));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FActionBarPageTest, "RoadsOfJade.ActionBars.Pages", TestFlags)

bool FActionBarPageTest::RunTest(const FString& Parameters)
{
    FActionBars Bars;
    TestEqual(TEXT("Key 1 on page F1"), Bars.KeySlot(EActionBar::Main, 0).Index, 0);
    TestTrue(TEXT("Page F3"), Bars.SetPage(2));
    TestEqual(TEXT("Key 4 on page F3"), Bars.KeySlot(EActionBar::Main, 3).Index, 23);
    TestEqual(TEXT("Own keys ignore the page"), Bars.KeySlot(EActionBar::Own, 3).Index, 3);
    TestFalse(TEXT("No fifth page"), Bars.SetPage(4));
    TestFalse(TEXT("No negative page"), Bars.SetPage(-1));
    TestEqual(TEXT("A refused page keeps the shown one"), Bars.GetPage(), 2);

    // A drag starts on page F3, the player switches to F1, and the drop still swaps the slot it started from.
    Bars.Assign(Bars.KeySlot(EActionBar::Main, 3), Slash);
    const FActionSlotRef DragSource = Bars.KeySlot(EActionBar::Main, 3);
    Bars.SetPage(0);
    Bars.Assign(Bars.KeySlot(EActionBar::Main, 0), Cut);
    Same(*this, TEXT("Drop after a page change"), Bars.Move(DragSource, Bars.KeySlot(EActionBar::Main, 0)), EActionBarResult::Accepted);
    TestEqual(TEXT("Shown page got the dragged content"), Bars.Get(MainSlot(0)), Slash);
    TestEqual(TEXT("Source page got the swapped content"), Bars.Get(MainSlot(23)), Cut);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FActionBarPlacementTest, "RoadsOfJade.ActionBars.OwnBarPlacement", TestFlags)

bool FActionBarPlacementTest::RunTest(const FString& Parameters)
{
    FActionBars Bars;
    // Two vertical lines of five slots of 42 with gaps of 4 and the grip on top.
    TestEqual(TEXT("Default size"), Bars.GetOwnBarSize(1.0f), FVector2D(2 * 42 + 3 * 4, 40 + 5 * 42 + 6 * 4));
    const FVector2D Default = Bars.GetOwnBarPosition(FullHd, 1.0f);
    TestTrue(TEXT("Starts at the right edge"), Default.X > FullHd.X - 200.0 && Inside(Bars, FullHd, 1.0f));
    for (const float Scale : { 0.7f, 1.0f, 1.5f })
    {
        TestTrue(TEXT("Fits at every HUD size"), Inside(Bars, FullHd, Scale));
        TestEqual(TEXT("Starts below the place of the minimap"), Bars.GetOwnBarPosition(FullHd, Scale).Y, 214.0 * Scale, 0.001);
    }

    Bars.Options.bVertical = false;
    Bars.Options.bTwoLines = false;
    TestEqual(TEXT("One horizontal line"), Bars.GetOwnBarSize(1.0f), FVector2D(40 + 10 * 42 + 11 * 4, 42 + 2 * 4));
    Bars.Options.SizePercent = 120;
    TestTrue(TEXT("Larger slots"), Bars.GetOwnBarSize(1.0f).X > 40 + 10 * 42 + 11 * 4);
    Bars.Options.bFolded = true;
    TestEqual(TEXT("Folded keeps the grip"), Bars.GetOwnBarSize(1.0f).X, 40.0);
    Bars.Options.bFolded = false;

    const FVector2D Corners[] = { { -500.0, -500.0 }, { 5000.0, -20.0 }, { 5000.0, 5000.0 }, { -1.0, 3000.0 } };
    for (const FVector2D& Corner : Corners)
    {
        Same(*this, TEXT("Move"), Bars.MoveOwnBar(Corner, FullHd, 1.0f), EActionBarResult::Accepted);
        TestTrue(TEXT("Dragged past an edge stays inside"), Inside(Bars, FullHd, 1.0f));
    }
    // Moved to the right edge at 80%, then larger slots and the largest HUD: still inside.
    Bars.Options.SizePercent = 80;
    Bars.MoveOwnBar(FVector2D(5000.0, 5000.0), FullHd, 1.0f);
    Bars.Options.SizePercent = 120;
    Bars.Options.bTwoLines = true;
    TestTrue(TEXT("Grown bar stays inside"), Inside(Bars, FullHd, 1.5f));
    TestTrue(TEXT("Smaller screen keeps it inside"), Inside(Bars, FVector2D(1280.0, 720.0), 1.0f));
    Same(*this, TEXT("No screen"), Bars.MoveOwnBar(FVector2D::ZeroVector, FVector2D::ZeroVector, 1.0f), EActionBarResult::InvalidSlot);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FActionBarSaveTest, "RoadsOfJade.ActionBars.SaveAndLoad", TestFlags)

bool FActionBarSaveTest::RunTest(const FString& Parameters)
{
    const TSet<FName> Known{ Cut, Slash, Guard, Potion };
    FActionBars Bars;
    Bars.Assign(MainSlot(0), Cut);
    Bars.Assign(MainSlot(39), Slash);
    Bars.Assign(OwnSlot(9), Potion);
    Bars.SetPage(3);
    Bars.Options = { false, false, 80, true, true, false, true, FVector2D(0.25, 0.5) };
    Bars.HudPercent = 135;
    Bars.Arrangement = EHudArrangement::Centre;
    Bars.bAutoAttack = false;
    Bars.bOthersNumbers = false;
    Bars.Effects = { { EEffectLevel::Ultra, EEffectLevel::Standard, EEffectLevel::SignalsOnly } };

    bool bDamaged = true;
    const FActionBars Loaded = FActionBars::Load(Bars.Save(), Known, bDamaged);
    TestFalse(TEXT("Clean save"), bDamaged);
    TestEqual(TEXT("Round trip"), Loaded.Save(), Bars.Save());
    TestEqual(TEXT("Saved page"), Loaded.GetPage(), 3);
    TestEqual(TEXT("Saved slot on the last page"), Loaded.Get(MainSlot(39)), Slash);
    TestTrue(TEXT("Saved HUD settings"), Loaded.HudPercent == 135 && Loaded.Arrangement == EHudArrangement::Centre && !Loaded.bAutoAttack
        && !Loaded.bOthersNumbers);
    TestTrue(TEXT("Saved effect levels"), Loaded.Effects[EEffectSource::Own] == EEffectLevel::Ultra
        && Loaded.Effects[EEffectSource::Group] == EEffectLevel::Standard && Loaded.Effects[EEffectSource::Others] == EEffectLevel::SignalsOnly);
    TestEqual(TEXT("Saved position"), Loaded.Options.Position, FVector2D(0.25, 0.5));

    const FString Defaults = FActionBars().Save();
    const TCHAR* Broken[] = { TEXT(""), TEXT("not json"), TEXT("[1,2]"), TEXT("{\"version\":2}"), TEXT("{\"main\":[]}") };
    for (const TCHAR* Text : Broken)
    {
        const FActionBars Reset = FActionBars::Load(Text, Known, bDamaged);
        TestTrue(FString::Printf(TEXT("Damaged: %s"), Text), bDamaged);
        TestEqual(FString::Printf(TEXT("Defaults for: %s"), Text), Reset.Save(), Defaults);
    }

    // One damaged field each: the rest loads, the field falls back.
    FString Text = Bars.Save();
    Text.ReplaceInline(TEXT("\"RisingSlash\""), TEXT("\"GoldenSword\""));
    FActionBars Partial = FActionBars::Load(Text, Known, bDamaged);
    TestTrue(TEXT("Unknown content is damage"), bDamaged);
    TestTrue(TEXT("Unknown content is dropped"), Partial.Get(MainSlot(39)).IsNone());
    TestEqual(TEXT("Known content stays"), Partial.Get(MainSlot(0)), Cut);

    const auto LoadWith = [&](const TCHAR* From, const TCHAR* To)
    {
        FString Changed = Bars.Save();
        TestTrue(FString::Printf(TEXT("Field %s present"), From), Changed.ReplaceInline(From, To) == 1);
        return FActionBars::Load(Changed, Known, bDamaged);
    };
    TestEqual(TEXT("Odd size falls back"), LoadWith(TEXT("\"size\": 80"), TEXT("\"size\": 90")).Options.SizePercent, 100);
    TestTrue(TEXT("Odd size is damage"), bDamaged);
    TestEqual(TEXT("Size as text falls back"), LoadWith(TEXT("\"size\": 80"), TEXT("\"size\": \"80\"")).Options.SizePercent, 100);
    TestEqual(TEXT("Page out of range falls back"), LoadWith(TEXT("\"page\": 3"), TEXT("\"page\": 7")).GetPage(), 0);
    TestEqual(TEXT("Position off screen falls back"),
        LoadWith(TEXT("\"x\": 0.25"), TEXT("\"x\": 5")).Options.Position, FVector2D(-1.0, -1.0));
    for (const TCHAR* Odd : { TEXT("\"hud\": 300"), TEXT("\"hud\": 65"), TEXT("\"hud\": 101"), TEXT("\"hud\": 102.5"), TEXT("\"hud\": \"135\"") })
    {
        TestEqual(FString::Printf(TEXT("HUD size falls back: %s"), Odd), LoadWith(TEXT("\"hud\": 135"), Odd).HudPercent, 100);
        TestTrue(TEXT("Odd HUD size is damage"), bDamaged);
    }
    for (const TCHAR* Odd : { TEXT("\"arrangement\": \"C\""), TEXT("\"arrangement\": 1"), TEXT("\"other\": \"B\"") })
    {
        const FActionBars Fallback = LoadWith(TEXT("\"arrangement\": \"B\""), Odd);
        TestTrue(FString::Printf(TEXT("Arrangement falls back: %s"), Odd), bDamaged && Fallback.Arrangement == EHudArrangement::Classic);
        TestTrue(TEXT("The rest of the save stays"), Fallback.HudPercent == 135 && Fallback.Get(MainSlot(0)) == Cut);
    }
    for (const TCHAR* Odd : { TEXT("\"effectsOthers\": 4"), TEXT("\"effectsOthers\": -1"), TEXT("\"effectsOthers\": 0.5"), TEXT("\"effectsOthers\": \"0\""), TEXT("\"other\": 0") })
    {
        const FActionBars Fallback = LoadWith(TEXT("\"effectsOthers\": 0"), Odd);
        TestTrue(FString::Printf(TEXT("Effect level falls back: %s"), Odd), bDamaged && Fallback.Effects[EEffectSource::Others] == EEffectLevel::Standard);
        TestTrue(TEXT("The other levels stay"), Fallback.Effects[EEffectSource::Own] == EEffectLevel::Ultra);
    }
    // Saves from the time of four levels: 0 to 3 were signals only, reduced, standard and ultra.
    const EEffectLevel Old[] = { EEffectLevel::SignalsOnly, EEffectLevel::Standard, EEffectLevel::Standard, EEffectLevel::Ultra };
    for (int32 Number = 0; Number < UE_ARRAY_COUNT(Old); ++Number)
    {
        const FActionBars FromOld = LoadWith(TEXT("\"effectsOthers\": 0"), *FString::Printf(TEXT("\"effectsOthers\": %d"), Number));
        TestTrue(FString::Printf(TEXT("Old effect level %d"), Number), !bDamaged && FromOld.Effects[EEffectSource::Others] == Old[Number]);
    }
    TestTrue(TEXT("A save from before auto attack has it on"), LoadWith(TEXT("\"autoAttack\": false"), TEXT("\"other\": 1")).bAutoAttack);
    TestTrue(TEXT("A save from before the switch shows the numbers of others"), LoadWith(TEXT("\"othersNumbers\": false"), TEXT("\"other\": 1")).bOthersNumbers);
    TestTrue(TEXT("Wrong type keeps the default"), LoadWith(TEXT("\"vertical\": false"), TEXT("\"vertical\": 3")).Options.bVertical);
    TestTrue(TEXT("Wrong type is damage"), bDamaged);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudSizeTest, "RoadsOfJade.ActionBars.HudSize", TestFlags)

bool FHudSizeTest::RunTest(const FString& Parameters)
{
    const TPair<double, int32> Cases[] = { { 100.0, 100 }, { 70.0, 70 }, { 150.0, 150 }, { 102.4, 100 }, { 102.6, 105 },
        { 69.0, 70 }, { -500.0, 70 }, { 1000.0, 150 } };
    for (const TPair<double, int32>& Case : Cases)
    {
        TestEqual(FString::Printf(TEXT("Size for %.1f"), Case.Key), FActionBars::SnapHudPercent(Case.Key), Case.Value);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FActionBarUseTest, "RoadsOfJade.ActionBars.UseContent", TestFlags)

bool FActionBarUseTest::RunTest(const FString& Parameters)
{
    FCharacterProfile Character = FCharacterProfile::Create(FName(TEXT("China"))).GetValue();
    verify(Character.TryEquipWeapon(FName(TEXT("Hengdao"))));
    Character.Progress.Level = 12;
    verify(Character.TrySetChinaMasteries({ { FName(TEXT("Hengdao")), 1 } }, {}));
    FCombatEncounter Fight;
    const int32 Player = Fight.AddPlayer(Character, FIntPoint::ZeroValue);
    Fight.SetPotions(Player, Potion, 1);
    const auto Use = [&](const FName Content, const int64 NowMs)
    {
        return static_cast<int32>(UseBarContent(Fight, Player, Content, NowMs));
    };

    // Each kind of content reaches its own command, and the server's refusals come back unchanged.
    TestEqual(TEXT("Unknown content is refused"), Use(FName(TEXT("GoldenSword")), 0), static_cast<int32>(ECombatResult::UnknownAbility));
    TestEqual(TEXT("A potion is drunk, refused at full health"), Use(Potion, 0), static_cast<int32>(ECombatResult::HealthFull));
    TestEqual(TEXT("Potion kept"), Fight.Find(Player)->Potions.FindRef(Potion), 1);
    TestEqual(TEXT("Attacking needs a target"), Use(AttackAction, 0), static_cast<int32>(ECombatResult::NoTarget));
    TestEqual(TEXT("Sit down"), Use(SitAction, 0), static_cast<int32>(ECombatResult::Accepted));
    TestTrue(TEXT("Seated"), Fight.Find(Player)->bSeated);
    TestEqual(TEXT("An ability while seated is refused"), Use(Cut, 100), static_cast<int32>(ECombatResult::Seated));
    TestEqual(TEXT("Sit again stands up"), Use(SitAction, 2000), static_cast<int32>(ECombatResult::Accepted));
    TestFalse(TEXT("Standing"), Fight.Find(Player)->bSeated);
    TestEqual(TEXT("An ability starts once standing"), Use(Guard, 4000), static_cast<int32>(ECombatResult::Accepted));
    TestEqual(TEXT("Another player's ID is no caster"), static_cast<int32>(UseBarContent(Fight, Player + 1, Guard, 5000)),
        static_cast<int32>(ECombatResult::UnknownCaster));
    return true;
}
}

#endif
