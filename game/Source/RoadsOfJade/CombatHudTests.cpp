#include "CombatHud.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "ArenaStandIns.h"
#include "CombatArena.h"
#include "CombatHudText.h"
#include "Camera/CameraComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Input/Events.h"
#include "Misc/AutomationTest.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "GameFramework/PlayerInput.h"
#include "GameFramework/SpringArmComponent.h"
#include "Rendering/DrawElements.h"
#include "Widgets/SWindow.h"

namespace RoadsOfJade::CombatHudTests
{
namespace
{
const FName Guard(TEXT("HengdaoGuard"));
const FName Cut(TEXT("HengdaoCut"));
const FName Potion(TEXT("HealthPotion1"));

// The arena in a world of its own and the HUD as the mouse sees it, at 1920x1080. Every press paints first, because
// the widget answers to what it last drew.
struct FHudRig
{
    FHudRig()
    {
        Game = NewObject<UGameInstance>(GEngine);
        Game->AddToRoot();
        Game->InitializeStandalone();
        World = Game->GetWorld();
        const FURL Url(nullptr, TEXT("/Engine/Maps/Entry?game=/Script/RoadsOfJade.CombatArenaMode"), TRAVEL_Absolute);
        World->SetGameMode(Url);
        World->InitializeActorsForPlay(Url);
        World->BeginPlay();
        Controller = World->SpawnActor<ACombatArenaController>();
        Controller->BarsFile = FPaths::Combine(FPaths::ProjectIntermediateDir(), TEXT("CombatHudTest.json"));
        Window = SNew(SWindow);
        // Without a local player the controller makes none itself.
        Hud = Controller->Hud = SNew(SCombatHud).Controller(Controller);
        Paint();
    }

    ~FHudRig()
    {
        Hud.Reset();
        Controller->Hud.Reset();
        World->EndPlay(EEndPlayReason::Quit);
        GEngine->DestroyWorldContext(World);
        World->DestroyWorld(false);
        Game->RemoveFromRoot();
    }

    void Paint()
    {
        Hud->Tick(Geometry, 0.0, 0.016f);
        FSlateWindowElementList Elements(Window);
        Hud->OnPaint(FPaintArgs(nullptr, Window->GetHittestGrid(), FVector2D::ZeroVector, 0.0, 0.016f), Geometry,
            FSlateRect(0.0f, 0.0f, 1920.0f, 1080.0f), Elements, 0, FWidgetStyle(), true);
    }

    FPointerEvent At(const FVector2D Point) const
    {
        return FPointerEvent(0, Point, Point, TSet<FKey>{ EKeys::LeftMouseButton }, EKeys::LeftMouseButton, 0.0f, FModifierKeysState());
    }

    bool Press(const FVector2D Point)
    {
        Paint();
        return Hud->OnMouseButtonDown(Geometry, At(Point)).IsEventHandled();
    }

    void Move(const FVector2D Point)
    {
        Hud->OnMouseMove(Geometry, At(Point));
        Paint();
    }

    void Click(const FVector2D Point)
    {
        Press(Point);
        Hud->OnMouseButtonUp(Geometry, At(Point));
        Paint();
    }

    // A real key through the bindings of the controller.
    void Key(const FKey Pressed, const TOptional<FKey> Held = {})
    {
        if (!Controller->PlayerInput)
        {
            Controller->InitInputSystem();
        }
        const auto Send = [this](const FKey Which, const EInputEvent Event)
        {
            Controller->PlayerInput->InputKey(FInputKeyEventArgs::CreateSimulated(Which, Event, Event == IE_Pressed ? 1.0f : 0.0f));
            Controller->PlayerInput->ProcessInputStack({ Controller->InputComponent }, 0.016f, false);
        };
        if (Held)
        {
            Send(*Held, IE_Pressed);
        }
        Send(Pressed, IE_Pressed);
        Send(Pressed, IE_Released);
        if (Held)
        {
            Send(*Held, IE_Released);
        }
    }

    void Drag(const FVector2D From, const FVector2D To)
    {
        Press(From);
        Move(FMath::Lerp(From, To, 0.5));
        Move(To);
        Hud->OnMouseButtonUp(Geometry, At(To));
        Paint();
    }

    // Places of the template at 100%.
    static FVector2D MainSlot(const int32 Key) { return FVector2D(960.0 - 270.0 + Key * 54.5 + 25.0, 1080.0 - 33.0); }
    FVector2D OwnBar() const { return Controller->Bars.GetOwnBarPosition(FVector2D(1920.0, 1080.0), 1.0f); }
    FVector2D OwnSlot(const int32 Key) const { return OwnBar() + FVector2D(4.0 + 46.0 * (Key / 5) + 21.0, 44.0 + 46.0 * (Key % 5) + 21.0); }
    FVector2D Gear() const { return OwnBar() + FVector2D(48.0 + 9.5, 10.0); }
    // Content of the settings window, which opens to the left of the own bar.
    FVector2D Settings(const double X, const double Y) const { return OwnBar() + FVector2D(-378.0 + 15.0 + X, 46.0 + Y); }

    const FCombatant& Player() const
    {
        const ACombatArenaMode* Arena = Controller->GetArena();
        return *Arena->GetEncounter()->Find(Arena->GetPlayerId());
    }

    UGameInstance* Game = nullptr;
    UWorld* World = nullptr;
    ACombatArenaController* Controller = nullptr;
    TSharedPtr<SWindow> Window;
    TSharedPtr<SCombatHud> Hud;
    const FGeometry Geometry = FGeometry::MakeRoot(FVector2f(1920.0f, 1080.0f), FSlateLayoutTransform());
};
}

constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudSlotMouseTest, "RoadsOfJade.CombatHud.SlotsByMouse", TestFlags)

bool FHudSlotMouseTest::RunTest(const FString& Parameters)
{
    FHudRig Rig;
    FActionBars& Bars = Rig.Controller->Bars;
    const FActionSlotRef First{ EActionBar::Main, 0 };
    const FActionSlotRef Third{ EActionBar::Main, 2 };
    const FActionSlotRef Own{ EActionBar::Own, 6 };
    Bars.Assign(First, Guard);

    Rig.Click(Rig.MainSlot(0));
    TestTrue(TEXT("A click uses the slot"), Rig.Player().ActiveBuff.IsSet() && Rig.Player().ActiveBuff->AbilityId == Guard);
    TestEqual(TEXT("A click moves nothing"), Bars.Get(First), Guard);
    Bars.Assign(Third, Cut);
    Rig.Click(Rig.MainSlot(2));
    TestEqual(TEXT("A second click during the shared cooldown waits"), Rig.Player().QueuedAbility, Cut);
    Bars.Clear(Third);

    Rig.Drag(Rig.MainSlot(0), Rig.OwnSlot(6));
    TestTrue(TEXT("A drag moves between the bars"), Bars.Get(First).IsNone() && Bars.Get(Own) == Guard);
    Bars.Assign(First, Cut);
    Rig.Drag(Rig.OwnSlot(6), Rig.MainSlot(0));
    TestTrue(TEXT("A used slot swaps"), Bars.Get(First) == Guard && Bars.Get(Own) == Cut);

    Bars.Options.bLockSlots = true;
    Rig.Drag(Rig.MainSlot(0), Rig.MainSlot(2));
    TestTrue(TEXT("Locked slots refuse the drag"), Bars.Get(First) == Guard && Bars.Get(Third).IsNone());
    Bars.Options.bLockSlots = false;

    Rig.Press(Rig.MainSlot(0));
    Rig.Move(Rig.MainSlot(2));
    Rig.Hud->OnMouseCaptureLost(FCaptureLostEvent(0, 0));
    Rig.Hud->OnMouseButtonUp(Rig.Geometry, Rig.At(Rig.MainSlot(2)));
    TestTrue(TEXT("A drag that lost the mouse changes nothing"), Bars.Get(First) == Guard && Bars.Get(Third).IsNone());

    Rig.Drag(Rig.MainSlot(0), FVector2D(960.0, 500.0));
    TestTrue(TEXT("Beside the bars the slot empties"), Bars.Get(First).IsNone());

    // The attack runs until it is cancelled; its slot sends the same command as a click on the enemy.
    Bars.Assign(First, AttackAction);
    const ACombatArenaMode* Arena = Rig.Controller->GetArena();
    FCombatEncounter& Fight = *const_cast<FCombatEncounter*>(Arena->GetEncounter());
    Rig.Click(Rig.MainSlot(0));
    TestEqual(TEXT("Too far away to attack"), Rig.Player().AttackTargetId, 0);
    Fight.MoveCombatant(Rig.Player().Id, Fight.Find(Rig.Player().TargetId.Get(0))->PositionCm - FIntPoint(200, 0), Arena->GetNowMs());
    Rig.Controller->StateAutoAttack();
    Rig.Click(Rig.MainSlot(0));
    TestEqual(TEXT("The slot starts the attack"), Rig.Player().AttackTargetId, Rig.Player().TargetId.Get(0));
    Fight.CancelCast(Rig.Player().Id, Arena->GetNowMs());

    // The first entry of the ability window is an ability; its slot starts at the window's content.
    Rig.Hud->ToggleWindow(SCombatHud::EWindow::Abilities);
    const FName Offered = Rig.Controller->GetArena()->GetWindowContent()[0];
    Rig.Drag(FVector2D(30.0 + 15.0 + 20.0, 202.0 + 46.0 + 20.0), Rig.MainSlot(2));
    TestEqual(TEXT("A drag from the ability window fills the slot"), Bars.Get(Third), Offered);
    const auto Wheel = [&Rig](const FVector2D Point) { return Rig.Hud->OnMouseWheel(Rig.Geometry, Rig.At(Point)).IsEventHandled(); };
    TestTrue(TEXT("The wheel over a window or a slot stays with the HUD"), Wheel(FVector2D(200.0, 400.0)) && Wheel(Rig.MainSlot(2)));
    TestFalse(TEXT("The wheel over the world is the camera's"), Wheel(FVector2D(960.0, 500.0)));

    // The page arrows wrap around; the world between the parts of the HUD stays free.
    Rig.Click(FVector2D(960.0 + 293.0, 1080.0 - 33.0 - 18.0));
    TestEqual(TEXT("Up from F1 is F4"), Bars.GetPage(), 3);
    Rig.Click(FVector2D(960.0 + 293.0, 1080.0 - 33.0 + 18.0));
    TestEqual(TEXT("Down from F4 is F1"), Bars.GetPage(), 0);
    TestFalse(TEXT("A click into the world is not the HUD's"), Rig.Press(FVector2D(960.0, 500.0)));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudSlotKeyTest, "RoadsOfJade.CombatHud.SlotsByKeyboard", TestFlags)

bool FHudSlotKeyTest::RunTest(const FString& Parameters)
{
    FHudRig Rig;
    FActionBars& Bars = Rig.Controller->Bars;
    SCombatHud& Hud = *Rig.Hud;
    const TArray<FName> Offered = Rig.Controller->GetArena()->GetWindowContent();
    const FActionSlotRef Main = Bars.KeySlot(EActionBar::Main, 6);
    const FActionSlotRef Own = Bars.KeySlot(EActionBar::Own, 9);
    const FIntPoint Right(1, 0);
    const FIntPoint Down(0, 1);
    Bars.Clear(Main);
    Hud.Pick(Right);
    Hud.PickEmpty();
    TestFalse(TEXT("With the window closed a key uses its slot"), Hud.PlacePicked(Main));

    Hud.ToggleWindow(SCombatHud::EWindow::Abilities);
    TestFalse(TEXT("An open window alone changes no key"), Hud.PlacePicked(Main));
    Hud.Pick(Down);
    Rig.Paint();
    TestTrue(TEXT("The first arrow chooses the first entry"), Hud.PlacePicked(Main) && Bars.Get(Main) == Offered[0]);
    TestFalse(TEXT("One choice, one key"), Hud.PlacePicked(Own));
    Hud.Pick(Right);
    Hud.Pick(Right);
    Hud.Pick(Down);
    TestTrue(TEXT("Right and a row down, onto the own bar"), Hud.PlacePicked(Own) && Bars.Get(Own) == Offered[3]);
    Hud.Pick(Right);
    Hud.Pick(FIntPoint(-1, 0));
    TestTrue(TEXT("Left of the first is the last; a used slot is replaced"), Hud.PlacePicked(Main) && Bars.Get(Main) == Offered.Last());
    const auto Saved = [&Rig]
    {
        FString Text;
        return FFileHelper::LoadFileToString(Text, *Rig.Controller->BarsFile) ? Text : FString();
    };
    TestEqual(TEXT("It is saved"), Saved(), Bars.Save());

    Hud.PickEmpty();
    Rig.Paint();
    TestTrue(TEXT("Del and a key empty the slot"), Hud.PlacePicked(Main) && Bars.Get(Main).IsNone());
    TestEqual(TEXT("That is saved too"), Saved(), Bars.Save());
    Bars.Options.bLockSlots = true;
    Hud.PickEmpty();
    TestFalse(TEXT("Locked slots take no choice, so the key fights"), Hud.PlacePicked(Own));
    Hud.Pick(Right);
    TestFalse(TEXT("nor an entry"), Hud.PlacePicked(Own));
    TestEqual(TEXT("and stay as they are"), Bars.Get(Own), Offered[3]);
    Bars.Options.bLockSlots = false;

    // Ways out of the choice: Esc, the mouse and the window's own key.
    Hud.Pick(Right);
    Hud.ToggleMenu();
    TestTrue(TEXT("Esc closes only the menu first"), Hud.CloseTop());
    TestTrue(TEXT("then it takes the choice back"), Hud.CloseTop() && !Hud.PlacePicked(Main));
    Hud.Pick(Right);
    TestTrue(TEXT("The window is still open"), Hud.PlacePicked(Main));
    Hud.Pick(Right);
    Rig.Press(FVector2D(960.0, 500.0));
    TestFalse(TEXT("A click takes it back"), Hud.PlacePicked(Main));
    Hud.Pick(Right);
    Hud.ToggleWindow(SCombatHud::EWindow::Abilities);
    TestFalse(TEXT("So does closing the window"), Hud.PlacePicked(Main));

    // The same with real keys: they place and empty without fighting, and fight without a choice.
    const auto Idle = [&Rig] { return Rig.Player().AttackTargetId == 0 && !Rig.Player().bCasting && Rig.Player().QueuedAbility.IsNone() && !Rig.Player().ActiveBuff.IsSet(); };
    Bars.Assign(Main, Guard);
    Bars.Clear(Own);
    Rig.Key(EKeys::K);
    Rig.Key(EKeys::Right);
    Rig.Key(EKeys::Right);
    Rig.Key(EKeys::Down);
    Rig.Key(EKeys::Zero, EKeys::LeftAlt);
    TestTrue(TEXT("Right and down, Alt and 0"), Bars.Get(Own) == Offered[3] && Idle());
    Rig.Key(EKeys::Down);
    Rig.Key(EKeys::Left);
    Rig.Key(EKeys::Up);
    Rig.Key(EKeys::Seven);
    TestTrue(TEXT("Left and up around the edge, 7"), Bars.Get(Main) == Offered[Offered.Num() - 3] && Idle());
    Rig.Key(EKeys::Delete);
    Rig.Key(EKeys::Seven);
    TestTrue(TEXT("Del and 7"), Bars.Get(Main).IsNone() && Idle());
    Bars.Assign(Main, Guard);
    Rig.Key(EKeys::Seven);
    TestTrue(TEXT("Without a choice the key fights"), Rig.Player().ActiveBuff.IsSet() && Bars.Get(Main) == Guard);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudSettingsMouseTest, "RoadsOfJade.CombatHud.SettingsByMouse", TestFlags)

bool FHudSettingsMouseTest::RunTest(const FString& Parameters)
{
    FHudRig Rig;
    FActionBars& Bars = Rig.Controller->Bars;

    // The menu leads to the same window as the gear.
    Rig.Click(FVector2D(960.0 + 334.0, 1080.0 - 58.0 + 39.0));
    Rig.Click(FVector2D(960.0 + 320.0 + 40.0, 1080.0 - 92.0 - 62.0 + 17.0));
    Rig.Click(Rig.Settings(260.0, 88.0));
    TestTrue(TEXT("Menu, settings, arrangement B"), Bars.Arrangement == EHudArrangement::Centre);
    Rig.Click(Rig.Settings(80.0, 88.0));
    TestTrue(TEXT("Back to arrangement A"), Bars.Arrangement == EHudArrangement::Classic);
    Rig.Click(Rig.Gear());
    Rig.Click(Rig.Settings(260.0, 88.0));
    TestTrue(TEXT("The gear closed the window"), Bars.Arrangement == EHudArrangement::Classic);
    Rig.Click(Rig.Gear());

    Rig.Press(Rig.Settings(8.0 + 67.5, 33.0));
    Rig.Move(Rig.Settings(8.0 + 180.0, 33.0));
    TestEqual(TEXT("The size waits for the release"), Bars.HudPercent, 100);
    Rig.Hud->OnMouseButtonUp(Rig.Geometry, Rig.At(Rig.Settings(8.0 + 130.0, 33.0)));
    TestEqual(TEXT("The slider snaps to steps of 5"), Bars.HudPercent, 130);
    Bars.HudPercent = 100;
    Rig.Press(Rig.Settings(8.0 + 67.5, 33.0));
    Rig.Hud->OnMouseButtonUp(Rig.Geometry, Rig.At(FVector2D(0.0, 0.0)));
    TestEqual(TEXT("Beyond the track is the smallest size"), Bars.HudPercent, 70);

    // At 70% the window is smaller; its reset button is found with the same numbers scaled.
    const FVector2D Small = Bars.GetOwnBarPosition(FVector2D(1920.0, 1080.0), 0.7f);
    Rig.Click(Small + FVector2D(-378.0 + 15.0 + 290.0, 46.0 + 33.0) * 0.7);
    TestEqual(TEXT("Reset returns to 100%"), Bars.HudPercent, 100);

    Rig.Click(Rig.Settings(340.0 - 30.0, 132.0 + 35.0));
    TestTrue(TEXT("An option of the own bar"), Bars.Options.bLockSlots);
    const FVector2D Before = Rig.OwnBar();
    Rig.Click(Rig.Settings(166.0 - 30.0, 132.0 + 60.0));
    Rig.Drag(Before + FVector2D(48.0, 30.0), FVector2D(800.0, 500.0));
    TestTrue(TEXT("A locked bar stays"), Bars.Options.bLockBar && Rig.OwnBar() == Before);
    Bars.Options.bLockBar = false;
    Rig.Drag(Before + FVector2D(48.0, 30.0), FVector2D(800.0, 500.0));
    TestTrue(TEXT("The grip drags the bar"), Rig.OwnBar().Equals(FVector2D(752.0, 470.0), 0.5));

    Bars.Options = FOwnBarOptions();
    Rig.Click(Rig.Settings(340.0 - 30.0, 227.0));
    TestFalse(TEXT("Auto attack off reaches the server"), Bars.bAutoAttack || Rig.Player().bAutoAttack);
    Rig.Click(Rig.Settings(340.0 - 30.0, 227.0));
    TestTrue(TEXT("Auto attack on reaches the server"), Bars.bAutoAttack && Rig.Player().bAutoAttack);

    // Each source has its own button; a click goes on by one level and wraps around after Ultra.
    Rig.Click(Rig.Settings(50.0, 293.0));
    Rig.Click(Rig.Settings(290.0, 293.0));
    Rig.Click(Rig.Settings(290.0, 293.0));
    TestTrue(TEXT("Effect levels by click"), Bars.Effects[EEffectSource::Own] == EEffectLevel::Ultra
        && Bars.Effects[EEffectSource::Group] == EEffectLevel::Standard && Bars.Effects[EEffectSource::Others] == EEffectLevel::SignalsOnly);
    TestTrue(TEXT("Numbers of others at first"), Bars.bOthersNumbers);
    Rig.Click(Rig.Settings(340.0 - 30.0, 322.0));
    TestFalse(TEXT("and off by click"), Bars.bOthersNumbers);

    // Back to the first layout: the first click asks, any other click takes the question back, and locked slots stay.
    const FVector2D SlotsReset = Rig.Settings(340.0 - 60.0, 351.0);
    Rig.Controller->FirstLayout();
    const FString First = Bars.Save();
    TestFalse(TEXT("The first layout fills the bars"), Bars.Get({ EActionBar::Main, 0 }).IsNone() || Bars.Get({ EActionBar::Own, 0 }).IsNone());
    Bars.Assign({ EActionBar::Main, 0 }, Potion);
    Bars.Assign({ EActionBar::Main, 25 }, Guard);
    Bars.Clear({ EActionBar::Own, 0 });
    const FString Changed = Bars.Save();
    Rig.Click(SlotsReset);
    TestEqual(TEXT("The first click only asks"), Bars.Save(), Changed);
    Rig.Click(Rig.Settings(150.0, 351.0));
    Rig.Click(SlotsReset);
    TestEqual(TEXT("Another click took it back"), Bars.Save(), Changed);
    Rig.Click(Rig.Settings(150.0, 351.0));
    Rig.Click(SlotsReset);
    TestTrue(TEXT("Esc closes the window with the question open"), Rig.Hud->CloseTop());
    Rig.Click(Rig.Gear());
    Rig.Click(SlotsReset);
    TestEqual(TEXT("and the way back into it took the question back"), Bars.Save(), Changed);
    Rig.Click(Rig.Settings(150.0, 351.0));
    Bars.Options.bLockSlots = true;
    Rig.Click(SlotsReset);
    Rig.Click(SlotsReset);
    Bars.Options.bLockSlots = false;
    TestEqual(TEXT("Locked slots stay"), Bars.Save(), Changed);
    Rig.Click(SlotsReset);
    Rig.Click(SlotsReset);
    TestEqual(TEXT("The second click brings the first layout back"), Bars.Save(), First);

    // Over the window nothing beneath it reacts, and Esc closes the top-most window first.
    Bars.Options = FOwnBarOptions();
    Bars.Assign({ EActionBar::Main, 0 }, Guard);
    const FVector2D Title = Rig.Settings(60.0, -30.0);
    Rig.Drag(Title, Title + FVector2D(-900.0, 900.0));
    TestTrue(TEXT("A moved window stays clear of the main bar"), Rig.Press(FVector2D(700.0, 1080.0 - 92.0 - 4.0)));
    TestTrue(TEXT("Esc had a window to close"), Rig.Hud->CloseTop());
    TestFalse(TEXT("Then Esc is free to cancel the attack"), Rig.Hud->CloseTop());
    Rig.Click(Rig.Settings(260.0, 88.0));
    TestTrue(TEXT("Esc closed the window"), Bars.Arrangement == EHudArrangement::Classic);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudSlotStateTest, "RoadsOfJade.CombatHud.SlotStates", TestFlags)

bool FHudSlotStateTest::RunTest(const FString& Parameters)
{
    FHudRig Rig;
    const ACombatArenaMode* Arena = Rig.Controller->GetArena();
    FCombatEncounter& Fight = *const_cast<FCombatEncounter*>(Arena->GetEncounter());
    const int32 Self = Arena->GetPlayerId();
    const FName Slash(TEXT("RisingSlash"));
    const auto View = [&Rig](const FName Content) { return Rig.Hud->ViewOf(Content); };
    const auto Now = [&Arena] { return Arena->GetNowMs(); };

    // The opponent of the arena stands 9 m away.
    const int32 Foe = Rig.Player().TargetId.Get(0);
    TestTrue(TEXT("Too far is not invalid"), View(Cut).bFar && !View(Cut).bInvalidTarget && View(AttackAction).bFar);
    TestFalse(TEXT("A guard needs no target"), View(Guard).bFar || View(Guard).bInvalidTarget);
    Fight.MoveCombatant(Foe, FIntPoint(200, 0), Now());
    TestFalse(TEXT("In reach nothing is marked"), View(Cut).bFar || View(Cut).bInvalidTarget || View(Cut).bLowFocus || View(Cut).bQueued);
    Fight.SetHidden(Foe, true, Now());
    TestTrue(TEXT("A target out of sight"), View(Cut).bInvalidTarget && View(AttackAction).bInvalidTarget && !View(Cut).bFar);
    Fight.SetHidden(Foe, false, Now());
    const int32 Friend = Fight.AddPlayer(FCharacterProfile::Create(TEXT("China")).GetValue(), FIntPoint(100, 0));
    Fight.SelectTarget(Self, Friend, Now());
    TestTrue(TEXT("Not hostile"), View(Cut).bInvalidTarget && !View(Cut).bFar);
    const int32 Weak = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 1 });
    Fight.SelectTarget(Self, Weak, Now());
    TestEqual(TEXT("A cut"), Fight.StartAbility(Self, Cut, Now()), ECombatResult::Accepted);
    TestTrue(TEXT("A defeated target"), Fight.Find(Weak)->IsDefeated() && View(Cut).bInvalidTarget);
    TestTrue(TEXT("The shared cooldown sweeps without seconds"), View(Cut).CooldownShare > 0.0f && View(Cut).CooldownSeconds == 0);

    // From here on the arena's clock follows the fight's.
    const int32 Dummy = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 100, 0 }, 1000000 });
    const auto GoTo = [&Rig, &Fight](const int64 AtMs)
    {
        Fight.AdvanceTo(AtMs);
        Rig.World->TimeSeconds = AtMs / 1000.0;
        Rig.Paint();
    };
    Fight.SelectTarget(Self, Dummy, Now());
    Fight.StartAbility(Self, Slash, Now());
    TestTrue(TEXT("The next one waits"), View(Slash).bQueued && !View(Slash).bActive);
    GoTo(Rig.Player().GlobalReadyMs);
    TestTrue(TEXT("It casts"), View(Slash).bActive && !View(Slash).bQueued);
    TestTrue(TEXT("Nothing was interrupted yet"), Rig.Hud->GetInterruptedCast().IsNone());
    GoTo(Rig.Player().CastEndsMs - 1);
    Fight.MoveCombatant(Self, FIntPoint(10, 0), Now());
    Rig.Paint();
    TestTrue(TEXT("A step interrupts it, and the bar says so"), !Rig.Player().bCasting && Rig.Hud->GetInterruptedCast() == Slash);
    const int64 Broken = Now();
    GoTo(Broken + 699);
    TestEqual(TEXT("for 0.7 s"), Rig.Hud->GetInterruptedCast(), Slash);
    GoTo(Broken + 700);
    TestTrue(TEXT("and no longer"), Rig.Hud->GetInterruptedCast().IsNone());

    // A bolt is broken off late, and a slash that waited for it lands within the 0.7 s.
    GoTo(FMath::Max(Now(), Rig.Player().GlobalReadyMs));
    TestEqual(TEXT("A bolt"), Fight.StartAbility(Self, TEXT("FireBolt"), Now()), ECombatResult::Accepted);
    GoTo(Now() + 900);
    Fight.CancelCast(Self, Now());
    Rig.Paint();
    TestEqual(TEXT("It is broken off"), Rig.Hud->GetInterruptedCast(), FName(TEXT("FireBolt")));
    Fight.StartAbility(Self, Slash, Now());
    GoTo(Rig.Player().GlobalReadyMs);
    TestTrue(TEXT("The slash casts"), View(Slash).bActive);
    GoTo(Rig.Player().CastEndsMs);
    TestTrue(TEXT("The sign of the bolt does not come back after it"), !Rig.Player().bCasting && Rig.Hud->GetInterruptedCast().IsNone());
    TestTrue(TEXT("An own cooldown shows its seconds"), View(Slash).CooldownShare > 0.9f && View(Slash).CooldownSeconds == 6);

    Fight.StartAttack(Self, Now());
    TestTrue(TEXT("The attack runs"), View(AttackAction).bActive);
    // It comes back faster than cuts spend it, so the test takes it away.
    FCombatant& Tired = *const_cast<FCombatant*>(Fight.Find(Self));
    Tired.Focus = 0;
    Tired.FocusUpdatedMs = Now();
    TestTrue(TEXT("Too little focus"), View(Cut).bLowFocus && !View(Cut).bInvalidTarget);
    Fight.CancelCast(Self, Now());
    TestFalse(TEXT("Not sitting"), View(SitAction).bActive);
    GoTo(Rig.Player().GlobalReadyMs);
    UseBarContent(Fight, Self, SitAction, Now());
    TestTrue(TEXT("Sitting"), View(SitAction).bActive);

    TestEqual(TEXT("A potion counts"), View(Potion).Count, 20);
    TestTrue(TEXT("An ability does not"), View(Cut).Count == INDEX_NONE);
    // The refusals the player can meet have words of their own.
    const FString Fallback = CombatHudText::Refusal(ECombatResult::UnknownCaster, Cut, &Rig.Player(), 0).ToString();
    for (const ECombatResult Reason : { ECombatResult::TargetOutOfRange, ECombatResult::NotEnoughFocus, ECombatResult::NoTarget, ECombatResult::TargetDefeated,
             ECombatResult::TargetHidden, ECombatResult::TargetGone, ECombatResult::TargetNotHostile, ECombatResult::NoPotion, ECombatResult::AbilityCooldown,
             ECombatResult::PotionCooldown, ECombatResult::AbilityNotEquipped, ECombatResult::NotEnoughOrbs, ECombatResult::Seated, ECombatResult::HealthFull,
             ECombatResult::CasterDefeated, ECombatResult::AlreadyCasting, ECombatResult::AlreadyUnleashed, ECombatResult::LevelTooLow })
    {
        const FString Text = CombatHudText::Refusal(Reason, Reason == ECombatResult::PotionCooldown ? Potion : Cut, &Rig.Player(), 0).ToString();
        TestTrue(FString::Printf(TEXT("Reason %d: %s"), static_cast<int32>(Reason), *Text), !Text.IsEmpty() && Text != Fallback);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudUnleashKeyTest, "RoadsOfJade.CombatHud.UnleashByTab", TestFlags)

bool FHudUnleashKeyTest::RunTest(const FString& Parameters)
{
    FHudRig Rig;
    const auto Tab = [&Rig] { Rig.Key(EKeys::Tab); };
    const ACombatArenaMode* Arena = Rig.Controller->GetArena();
    FCombatEncounter& Fight = *const_cast<FCombatEncounter*>(Arena->GetEncounter());
    const auto Count = [&Fight](const ECombatEventType Type) { return Fight.GetEvents().FilterByPredicate([Type](const FCombatEvent& Event) { return Event.Type == Type; }).Num(); };
    Tab();
    TestTrue(TEXT("Nothing without a full cord"), Rig.Player().UnleashState == EUnleashState::None);
    Fight.SetOrbs(Arena->GetPlayerId(), GetBaseCombatRules().Unleash.MaxOrbs);
    Tab();
    TestTrue(TEXT("Tab starts the channel"), Rig.Player().UnleashState == EUnleashState::Channel);
    Tab();
    TestEqual(TEXT("A second press starts no second one"), Count(ECombatEventType::UnleashChannel), 1);
    Fight.AdvanceTo(Rig.Player().UnleashEndsMs);
    TestTrue(TEXT("Unleashed"), Rig.Player().UnleashState == EUnleashState::Active);
    Rig.Paint();
    Tab();
    TestTrue(TEXT("nor while unleashed"), Count(ECombatEventType::UnleashChannel) == 1 && Count(ECombatEventType::Unleashed) == 1);
    TestTrue(TEXT("It uses no slot"), Rig.Player().AttackTargetId == 0 && !Rig.Player().bCasting && Rig.Player().QueuedAbility.IsNone() && Count(ECombatEventType::Hit) == 0);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudUnleashMouseTest, "RoadsOfJade.CombatHud.UnleashByMouse", TestFlags)

bool FHudUnleashMouseTest::RunTest(const FString& Parameters)
{
    for (const EHudArrangement Arrangement : { EHudArrangement::Classic, EHudArrangement::Centre })
    {
        FHudRig Rig;
        Rig.Controller->Bars.Arrangement = Arrangement;
        const FVector2D Button = Arrangement == EHudArrangement::Classic ? FVector2D(107.5, 23.0) : FVector2D(960.0, 920.0);
        Rig.Click(Button);
        TestTrue(TEXT("There is no button without a full cord"), Rig.Player().UnleashState == EUnleashState::None);
        const ACombatArenaMode* Arena = Rig.Controller->GetArena();
        const_cast<FCombatEncounter*>(Arena->GetEncounter())->SetOrbs(Arena->GetPlayerId(), GetBaseCombatRules().Unleash.MaxOrbs);
        Rig.Click(Button);
        TestTrue(TEXT("The round button starts the unleashing"), Rig.Player().UnleashState == EUnleashState::Channel);
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudWarningTest, "RoadsOfJade.CombatHud.WarningsOfUniquesOnly", TestFlags)

bool FHudWarningTest::RunTest(const FString& Parameters)
{
    for (int32 Tier = 0; Tier <= static_cast<int32>(EEncounterTier::PartyGiant); ++Tier)
    {
        FCombatant Foe;
        Foe.Kind = ECombatantKind::Enemy;
        Foe.Tier = static_cast<EEncounterTier>(Tier);
        const TArray<FEnemyAttack>& Attacks = GetChinaEncounterContent().FindFamily(TEXT("Ershu"))->Attacks;
        Foe.Attack = &Attacks[1];
        TestFalse(TEXT("Nothing without a wind-up"), SCombatHud::IsAnnounced(Foe));
        Foe.bWindingUp = true;
        TestEqual(FString::Printf(TEXT("Heavy attack of tier %d"), Tier), SCombatHud::IsAnnounced(Foe), Foe.Tier == EEncounterTier::Unique);
        Foe.Attack = &Attacks[0];
        TestFalse(FString::Printf(TEXT("Light attack of tier %d"), Tier), SCombatHud::IsAnnounced(Foe));
    }

    // The arena shows the lane on the ground while the Ershu winds up, and only then.
    FHudRig Rig;
    ACombatArenaMode* Arena = Rig.World->GetAuthGameMode<ACombatArenaMode>();
    FCombatant& Ershu = const_cast<FCombatant&>(*Arena->GetEncounter()->Find(Rig.Player().TargetId.Get(0)));
    TestTrue(TEXT("No area without an attack"), Arena->GetDangerArea()->IsHidden());
    Ershu.bWindingUp = true;
    Ershu.WindUpEndsMs = MAX_int64;
    Ershu.Attack = &GetChinaEncounterContent().FindFamily(TEXT("Ershu"))->Attacks[1];
    Ershu.AreaFromCm = { 100, 0 };
    Ershu.AreaToCm = { 100, 600 };
    Arena->Tick(0.016f);
    const FBox Lane = Arena->GetDangerArea()->GetComponentsBoundingBox(true);
    TestTrue(TEXT("The lane lies on the ground where the server hits"), !Arena->GetDangerArea()->IsHidden()
        && FMath::IsNearlyEqual(Lane.Min.X, 0.0, 1.0) && FMath::IsNearlyEqual(Lane.Max.X, 200.0, 1.0)
        && FMath::IsNearlyEqual(Lane.Min.Y, 0.0, 1.0) && FMath::IsNearlyEqual(Lane.Max.Y, 600.0, 1.0));
    TestTrue(TEXT("It threatens who stands in it"), SCombatHud::Threatens(Ershu, { 100, 300 }));
    TestFalse(TEXT("and nobody beside it, also not its target"), SCombatHud::Threatens(Ershu, { 300, 300 }));
    Ershu.bWindingUp = false;
    Arena->Tick(0.016f);
    TestTrue(TEXT("The impact removes the area"), Arena->GetDangerArea()->IsHidden());
    TestFalse(TEXT("and the threat"), SCombatHud::Threatens(Ershu, { 100, 300 }));
    Ershu.bWindingUp = true;
    Ershu.Attack = &GetChinaEncounterContent().FindFamily(TEXT("Ershu"))->Attacks[0];
    Arena->Tick(0.016f);
    TestTrue(TEXT("A light bite shows none"), Arena->GetDangerArea()->IsHidden());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaWalkTest, "RoadsOfJade.CombatArena.WalksAsTheCameraLooks", TestFlags)

bool FArenaWalkTest::RunTest(const FString& Parameters)
{
    FHudRig Rig;
    ACombatArenaPawn* Pawn = Rig.World->SpawnActor<ACombatArenaPawn>();
    const UCameraComponent* Camera = Pawn->FindComponentByClass<UCameraComponent>();
    const auto Walk = [Pawn](const FVector2D Input)
    {
        const FVector Before = Pawn->GetActorLocation();
        Pawn->MoveInput = Input;
        Pawn->Tick(0.1f);
        return (Pawn->GetActorLocation() - Before).GetSafeNormal();
    };
    const FVector Forward = Walk(FVector2D(1.0, 0.0));
    TestTrue(TEXT("W walks away from the camera"), Forward.Equals(Camera->GetForwardVector().GetSafeNormal2D(), 0.01));
    const FVector Right = Walk(FVector2D(0.0, 1.0));
    TestTrue(TEXT("D walks to the right of the picture"), Right.Equals(Camera->GetRightVector(), 0.01));

    // Without input the pawn goes where the server has the player, and reports no step of its own.
    TestTrue(TEXT("The steps are reported once"), Pawn->TakeWalked() && !Pawn->TakeWalked());
    const ACombatArenaMode* Arena = Rig.Controller->GetArena();
    const_cast<FCombatEncounter*>(Arena->GetEncounter())->MoveCombatant(Arena->GetPlayerId(), { 300, 100 }, Arena->GetNowMs());
    for (int32 Frame = 0; Frame < 30; ++Frame)
    {
        Walk(FVector2D::ZeroVector);
    }
    TestTrue(TEXT("It follows the server"), Pawn->GetActorLocation().Equals(FVector(300.0, 100.0, 0.0), 1.0) && !Pawn->TakeWalked());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaGrowthTest, "RoadsOfJade.CombatArena.GrowsWhileUnleashed", TestFlags)

bool FArenaGrowthTest::RunTest(const FString& Parameters)
{
    FHudRig Rig;
    ACombatArenaPawn* Pawn = Rig.World->SpawnActor<ACombatArenaPawn>();
    const UStaticMeshComponent* Body = Pawn->FindComponentByClass<UStaticMeshComponent>();
    USpringArmComponent* Arm = Pawn->FindComponentByClass<USpringArmComponent>();
    const UCameraComponent* Camera = Pawn->FindComponentByClass<UCameraComponent>();
    const ACombatArenaMode* Arena = Rig.Controller->GetArena();
    FCombatEncounter& Fight = *const_cast<FCombatEncounter*>(Arena->GetEncounter());
    const int32 Player = Arena->GetPlayerId();
    const int32 Foe = Fight.Find(Player)->TargetId.Get(0);
    // Without a target the camera does not turn, so any movement would come from the growing body.
    const auto Step = [&](const float Seconds)
    {
        Fight.ClearTarget(Player, Fight.GetNowMs());
        Pawn->Tick(Seconds);
        Arm->TickComponent(Seconds, LEVELTICK_All, nullptr);
    };
    Step(0.1f);
    const FVector CameraAt = Camera->GetComponentLocation();

    // Everything the rules and other figures could touch: the pawn's own place and size, its reach, and where it can be hit.
    const auto Unchanged = [&](const TCHAR* When)
    {
        TestTrue(FString::Printf(TEXT("%s: the pawn keeps its place and size and touches nothing"), When), Pawn->GetActorLocation().IsNearlyZero()
            && Pawn->GetActorScale3D().Equals(FVector::OneVector)
            && Body->GetCollisionEnabled() == ECollisionEnabled::NoCollision);
        TestTrue(FString::Printf(TEXT("%s: the camera stays"), When), Camera->GetComponentLocation().Equals(CameraAt, 0.01));
        Fight.SelectTarget(Player, Foe, Fight.GetNowMs());
        for (const int32 Cm : { 300, 301 })
        {
            Fight.MoveCombatant(Foe, { Cm, 0 }, Fight.GetNowMs());
            TestTrue(FString::Printf(TEXT("%s: reach of the cut at %d cm"), When, Cm),
                (Fight.GetTargetStatus(Player, Cut) == ECombatResult::Accepted) == (Cm == 300));
        }
        // A cleave of 3 m that lands right now, resolved by the server.
        FCombatant& Striker = const_cast<FCombatant&>(*Fight.Find(Foe));
        for (const int32 Cm : { 300, 301 })
        {
            Striker.Attack = &GetChinaEncounterContent().FindFamily(TEXT("RoadBandit"))->Attacks[1];
            Striker.AreaFromCm = { Cm, 0 };
            Striker.WindUpTargetId = Player;
            Striker.bWindingUp = true;
            Striker.WindUpEndsMs = Fight.GetNowMs();
            Fight.AdvanceTo(Fight.GetNowMs());
            TestEqual(FString::Printf(TEXT("%s: hit from %d cm"), When, Cm), Fight.GetEvents().Last().Type == ECombatEventType::Hit, Cm == 300);
        }
    };
    const auto Feet = [Body] { return Body->Bounds.Origin.Z - Body->Bounds.BoxExtent.Z; };

    Unchanged(TEXT("Before"));
    TestEqual(TEXT("Normal size"), Pawn->GetBodyScale(), 1.0f);
    const double Ground = Feet();
    const double Height = Body->Bounds.BoxExtent.Z;
    Fight.SetOrbs(Player, GetBaseCombatRules().Unleash.MaxOrbs);
    TestTrue(TEXT("The channel starts"), Fight.Unleash(Player, 0) == ECombatResult::Accepted);
    Step(0.5f);
    TestEqual(TEXT("The channel does not change the size"), Pawn->GetBodyScale(), 1.0f);
    Fight.AdvanceTo(1500);
    float Last = Pawn->GetBodyScale();
    for (int32 Tenth = 1; Tenth <= 10; ++Tenth)
    {
        Step(0.1f);
        TestTrue(TEXT("It grows steadily, without a jump"), Pawn->GetBodyScale() > Last && Pawn->GetBodyScale() - Last < 0.025f);
        Last = Pawn->GetBodyScale();
        if (Tenth == 5)
        {
            Unchanged(TEXT("While growing"));
        }
    }
    TestEqual(TEXT("12% larger after a second"), Last, 1.12f, 0.0001f);
    TestEqual(TEXT("and so is the visible body"), Body->Bounds.BoxExtent.Z, Height * 1.12, 0.1);
    TestEqual(TEXT("The feet stay on the ground"), Feet(), Ground, 0.1);
    Step(0.1f);
    Unchanged(TEXT("Unleashed"));
    // A local model takes the size over; an engine mesh stands in for it.
    UArenaStandIns* StandIns = NewObject<UArenaStandIns>();
    StandIns->PlayerMesh = LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/EditorMeshes/SkeletalMesh/DefaultSkeletalMesh.DefaultSkeletalMesh"));
    ACombatArenaMode* Mode = Rig.World->GetAuthGameMode<ACombatArenaMode>();
    Rig.Controller->Possess(Pawn);
    Mode->ShowStandIns(*StandIns);
    Mode->Tick(0.016f);
    const TActorIterator<AArenaFigures> Figures(Rig.World);
    TestTrue(TEXT("The model grows with the body"), Figures && Figures->GetPlayer()->GetComponentScale().Equals(FVector(1.12), 0.001));
    Fight.AdvanceTo(61500);
    Step(0.5f);
    TestTrue(TEXT("It shrinks at the end"), Pawn->GetBodyScale() < 1.12f && Pawn->GetBodyScale() > 1.0f);
    Unchanged(TEXT("While shrinking"));
    Step(0.6f);
    TestEqual(TEXT("Back to normal"), Pawn->GetBodyScale(), 1.0f);
    TestEqual(TEXT("The visible body too"), Body->Bounds.BoxExtent.Z, Height, 0.1);
    Unchanged(TEXT("After"));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaBodyTest, "RoadsOfJade.CombatArena.HitPointOfBodies", TestFlags)

bool FArenaBodyTest::RunTest(const FString& Parameters)
{
    // Hits on both sides sit on what is shown for them: the arena's primitives, and a model instead of either.
    FHudRig Rig;
    ACombatArenaMode* Mode = Rig.World->GetAuthGameMode<ACombatArenaMode>();
    ACombatArenaPawn* Pawn = Rig.World->SpawnActor<ACombatArenaPawn>();
    Rig.Controller->Possess(Pawn);
    const FCombatEncounter& Fight = *Mode->GetEncounter();
    const int32 Self = Mode->GetPlayerId();
    const int32 Foe = Fight.Find(Self)->TargetId.Get(0);
    const_cast<FCombatant*>(Fight.Find(Foe))->PositionCm = Fight.Find(Self)->PositionCm + FIntPoint(300, 0);
    const auto Check = [&](const TCHAR* Shown)
    {
        Mode->Tick(0.016f);
        for (const TPair<int32, int32>& Blow : { TPair<int32, int32>(Self, Foe), TPair<int32, int32>(Foe, Self) })
        {
            const FVector Middle = Mode->GetCombatantLocation(Blow.Value);
            const TOptional<FVector> Point = Mode->FindHitPoint(Blow.Key, Blow.Value, false);
            const FVector Towards = Mode->GetCombatantLocation(Blow.Key) - Middle;
            TestTrue(FString::Printf(TEXT("%s: a hit on %s is on the side of the attacker"), Shown, Blow.Value == Self ? TEXT("the player") : TEXT("the enemy")),
                Point && ((*Point - Middle) | Towards.GetSafeNormal()) > 5.0);
        }
    };
    Check(TEXT("Primitives"));
    UArenaStandIns* StandIns = NewObject<UArenaStandIns>();
    StandIns->OpponentMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    Mode->ShowStandIns(*StandIns);
    Check(TEXT("A model for the enemy only"));
    StandIns->PlayerMesh = LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/Tutorial/SubEditors/TutorialAssets/Character/TutorialTPP.TutorialTPP"));
    Mode->ShowStandIns(*StandIns);
    Check(TEXT("Models for both"));
    TestFalse(TEXT("Nobody unknown has a body"), Mode->FindHitPoint(Self, 999, false).IsSet());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaKillTest, "RoadsOfJade.CombatArena.KillMeetsBlade", TestFlags)

bool FArenaKillTest::RunTest(const FString& Parameters)
{
    FHudRig Rig;
    ACombatArenaMode* Mode = Rig.World->GetAuthGameMode<ACombatArenaMode>();
    Rig.Controller->Possess(Rig.World->SpawnActor<ACombatArenaPawn>());
    UArenaStandIns* StandIns = NewObject<UArenaStandIns>();
    StandIns->PlayerMesh = LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/EditorMeshes/SkeletalMesh/DefaultSkeletalMesh.DefaultSkeletalMesh"));
    StandIns->OpponentMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone"));
    StandIns->WeaponMesh = StandIns->OpponentMesh;
    StandIns->WeaponBone = StandIns->PlayerMesh->GetRefSkeleton().GetBoneName(0);
    StandIns->PlayerStrikes = NewObject<UAnimSequence>();
    FArenaStrike Strike;
    Strike.Hit = 0.5f;
    Strike.End = 0.7f;
    StandIns->Strikes = { Strike };
    Mode->ShowStandIns(*StandIns);
    const FCombatEncounter& Fight = *Mode->GetEncounter();
    const FCombatant& Self = *Fight.Find(Mode->GetPlayerId());
    FCombatant& Foe = const_cast<FCombatant&>(*Fight.Find(Self.TargetId.Get(0)));
    Foe.PositionCm = Self.PositionCm + FIntPoint(150, 0);
    Foe.Health = 1;
    Mode->Tick(0.016f);
    TestTrue(TEXT("The opponent stands"), Mode->GetFigures()->GetOpponent()->IsVisible());
    TestTrue(TEXT("One cut kills it"), Mode->UseContent(Cut) == ECombatResult::Accepted && Foe.IsDefeated());
    Mode->Tick(0.016f);
    Rig.Hud->Tick(Rig.Geometry, 0.0, 0.016f);
    TestEqual(TEXT("The number waits for the blade like the sparks"), Rig.Hud->CountNumbers(), 0);
    TestTrue(TEXT("It stands while the blade is on its way"), Mode->GetFigures()->GetToHit() > 0.0f && Mode->GetFigures()->GetOpponent()->IsVisible());
    for (int32 Frame = 0; Frame < 4; ++Frame)
    {
        Mode->Tick(0.016f);
    }
    Rig.World->TimeSeconds += 0.08;
    Rig.Hud->Tick(Rig.Geometry, 0.0, 0.016f);
    TestEqual(TEXT("and comes when it has landed"), Rig.Hud->CountNumbers(), 1);
    TestFalse(TEXT("and is gone when it has landed"), Mode->GetFigures()->GetOpponent()->IsVisible());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudMapTest, "RoadsOfJade.CombatHud.Minimap", TestFlags)

bool FHudMapTest::RunTest(const FString& Parameters)
{
    // What the server gives away: kind and place of whoever may be seen, and nothing about anybody else.
    FCharacterProfile Character = FCharacterProfile::Create(FName(TEXT("China"))).GetValue();
    verify(Character.TryEquipWeapon(FName(TEXT("Hengdao"))));
    FCombatEncounter Fight;
    const int32 Self = Fight.AddPlayer(Character, { 100, 200 });
    const int32 Other = Fight.AddPlayer(Character, { 0, 1000 });
    const int32 Foe = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 2000, 0 }, 1000 });
    Fight.AddNonPlayer({ ECombatantKind::Trader, { -3000, 0 }, 1000 });
    Fight.AddNonPlayer({ ECombatantKind::Object, { 0, -500 }, 1000 });
    const auto Signs = [&Fight](const int32 Viewer)
    {
        FString Text;
        for (const FMapSign& Sign : Fight.GetMapSigns(Viewer))
        {
            Text += FString::Printf(TEXT("%c%d,%d "), TEXT("PNEU")[static_cast<int32>(Sign.Sign)], Sign.PositionCm.X, Sign.PositionCm.Y);
        }
        return Text;
    };
    TestEqual(TEXT("Everybody else, one sign per kind, no objects"), Signs(Self), TEXT("P0,1000 E2000,0 N-3000,0 "));
    const_cast<FCombatant*>(Fight.Find(Foe))->Tier = EEncounterTier::Unique;
    Fight.SetHidden(Other, true, 0);
    TestEqual(TEXT("A hidden player is not there, a Unique has its own sign"), Signs(Self), TEXT("U2000,0 N-3000,0 "));
    TestEqual(TEXT("Who hides still sees"), Signs(Other), TEXT("P100,200 U2000,0 N-3000,0 "));
    Fight.MoveCombatant(Foe, { 100 + FCombatEncounter::MapReachCm, 200 }, 0);
    TestTrue(TEXT("Just within reach"), Signs(Self).StartsWith(TEXT("U")));
    Fight.MoveCombatant(Foe, { 101 + FCombatEncounter::MapReachCm, 200 }, 0);
    TestFalse(TEXT("Beyond it nothing is sent"), Signs(Self).Contains(TEXT("U")));
    TestTrue(TEXT("Nobody sees nothing"), Fight.GetMapSigns(999).IsEmpty());

    // The zoom: eleven steps like the reference, with an end on both sides.
    FHudRig Rig;
    const FVector2D In(1920.0 - 98.0 + 77.0 * FMath::Cos(FMath::DegreesToRadians(28.0)), 112.0 + 77.0 * FMath::Sin(FMath::DegreesToRadians(28.0)));
    const FVector2D Out(1920.0 - 98.0 + 77.0 * FMath::Cos(FMath::DegreesToRadians(54.0)), 112.0 + 77.0 * FMath::Sin(FMath::DegreesToRadians(54.0)));
    const auto After = [&Rig](const FVector2D Button, const int32 Clicks)
    {
        for (int32 Click = 0; Click < Clicks; ++Click)
        {
            Rig.Click(Button);
        }
        for (int32 Frame = 0; Frame < 200; ++Frame)
        {
            Rig.Hud->Tick(Rig.Geometry, 0.0, 0.016f);
        }
        return Rig.Hud->GetMapMetres();
    };
    TestEqual(TEXT("63 m at first"), After(In, 0), 63.0, 0.1);
    TestEqual(TEXT("One step closer"), After(In, 1), 56.25, 0.1);
    TestEqual(TEXT("The closest"), After(In, 20), 39.4, 0.1);
    TestEqual(TEXT("One step back from there"), After(Out, 1), 42.6, 0.1);
    TestEqual(TEXT("The farthest"), After(Out, 20), 157.5, 0.1);
    TestTrue(TEXT("which the server's reach covers"), Rig.Hud->GetMapMetres() * 100.0 <= FCombatEncounter::MapReachCm);
    TestTrue(TEXT("A click on the map does not reach the world"), Rig.Press(FVector2D(1920.0 - 98.0, 112.0)));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHudNumbersTest, "RoadsOfJade.CombatHud.NumbersOfOthers", TestFlags)

bool FHudNumbersTest::RunTest(const FString& Parameters)
{
    FCharacterProfile Character = FCharacterProfile::Create(FName(TEXT("China"))).GetValue();
    verify(Character.TryEquipWeapon(FName(TEXT("Hengdao"))));
    FCombatEncounter Fight;
    const int32 Self = Fight.AddPlayer(Character, FIntPoint::ZeroValue);
    const int32 Other = Fight.AddPlayer(Character, { 0, 100 });
    const int32 Foe = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 200, 0 }, 1000 });
    const auto Is = [&](const TCHAR* What, const int32 Source, const int32 Target, const ECombatNumber Expected)
    {
        const FCombatEvent Event{ 0, ECombatEventType::Hit, Source, Target, Cut, 5, ECombatResult::Accepted };
        TestTrue(What, NumberOf(Event, Fight, Self) == Expected);
    };
    Is(TEXT("Dealt"), Self, Foe, ECombatNumber::Own);
    Is(TEXT("Taken"), Foe, Self, ECombatNumber::Own);
    Is(TEXT("Dealt by another"), Other, Foe, ECombatNumber::Others);
    Is(TEXT("Taken by another"), Foe, Other, ECombatNumber::Others);
    Is(TEXT("Healed by itself"), Other, Other, ECombatNumber::Others);
    Fight.SetHidden(Other, true, 0);
    Is(TEXT("A hidden player deals"), Other, Foe, ECombatNumber::None);
    Is(TEXT("A hidden player takes"), Foe, Other, ECombatNumber::None);
    Is(TEXT("What a hidden player does to oneself is one's own"), Other, Self, ECombatNumber::Own);
    Fight.SetHidden(Self, true, 0);
    Is(TEXT("One's own stay while hidden"), Self, Foe, ECombatNumber::Own);
    return true;
}
}

#endif
