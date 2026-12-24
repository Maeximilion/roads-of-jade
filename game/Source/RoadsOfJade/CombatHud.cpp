#include "CombatHud.h"

#include "CombatArena.h"
#include "CombatHudText.h"
#if PLATFORM_WINDOWS
#include "Windows/WindowsHWrapper.h"
#endif

#define LOCTEXT_NAMESPACE "RoadsOfJadeHud"

using namespace RoadsOfJade;

// State and input of the combat HUD; CombatHudPaint.cpp draws it.
namespace
{
// Cool and pale beside the warm own numbers, and painted smaller, so colour is not the only difference.
const FLinearColor OthersNumber(0.5f, 0.62f, 0.78f);
constexpr double DragThresholdPx = 6.0;
constexpr int64 NoticeMs = 1600;
constexpr int64 NumberMs = 1000;
constexpr int64 FlightStaggerMs = 170;
constexpr int64 InterruptedShownMs = 700;

// Without any target nothing is marked: that is the normal state between two fights.
bool IsInvalidTarget(const ECombatResult Status)
{
    return Status == ECombatResult::TargetDefeated || Status == ECombatResult::TargetGone || Status == ECombatResult::TargetHidden
        || Status == ECombatResult::TargetNotHostile;
}

bool IsMotionReduced()
{
#if PLATFORM_WINDOWS
    ::BOOL bAnimations = 1;
    return ::SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &bAnimations, 0) && !bAnimations;
#else
    return false;
#endif
}
}

ECombatNumber RoadsOfJade::NumberOf(const FCombatEvent& Event, const FCombatEncounter& Fight, const int32 OwnId)
{
    if (Event.SourceId == OwnId || Event.TargetId == OwnId)
    {
        return ECombatNumber::Own;
    }
    // A number over an empty place would give a hidden player away.
    const FCombatant* Source = Fight.Find(Event.SourceId);
    const FCombatant* Target = Fight.Find(Event.TargetId);
    return (Source && Source->bHidden) || (Target && Target->bHidden) ? ECombatNumber::None : ECombatNumber::Others;
}

void SCombatHud::Construct(const FArguments& Args)
{
    Controller = Args._Controller;
    bReducedMotion = IsMotionReduced();
    SetCanTick(true);
}

float SCombatHud::WorldUnit() const
{
    // The narrower side decides, so nothing overlaps in a window that is not 16 to 9.
    return static_cast<float>(FMath::Min(LocalSize.X / 1920.0, LocalSize.Y / 1080.0));
}

float SCombatHud::Unit() const
{
    const ACombatArenaController* Owner = Controller.Get();
    return WorldUnit() * (Owner ? Owner->Bars.HudPercent : 100) / 100.0f;
}

bool SCombatHud::IsCentred() const
{
    const ACombatArenaController* Owner = Controller.Get();
    return Owner && Owner->Bars.Arrangement == EHudArrangement::Centre;
}

const FCombatEncounter* SCombatHud::Encounter() const
{
    const ACombatArenaController* Owner = Controller.Get();
    const ACombatArenaMode* Arena = Owner ? Owner->GetArena() : nullptr;
    return Arena ? Arena->GetEncounter() : nullptr;
}

int64 SCombatHud::NowMs() const
{
    const ACombatArenaController* Owner = Controller.Get();
    const ACombatArenaMode* Arena = Owner ? Owner->GetArena() : nullptr;
    return Arena ? Arena->GetNowMs() : 0;
}

const FCombatant* SCombatHud::Player() const
{
    const FCombatEncounter* Fight = Encounter();
    return Fight ? Fight->Find(Controller->GetArena()->GetPlayerId()) : nullptr;
}

const FCombatant* SCombatHud::Target() const
{
    const FCombatant* Self = Player();
    return Self && Self->TargetId.IsSet() ? Encounter()->Find(Self->TargetId.GetValue()) : nullptr;
}

bool SCombatHud::Project(const FVector& World, FVector2D& OutLocal) const
{
    const ACombatArenaController* Owner = Controller.Get();
    FVector2D Pixel;
    if (!Owner || !Owner->ProjectWorldLocationToScreen(World, Pixel, false))
    {
        return false;
    }
    OutLocal = Pixel / ViewScale;
    return true;
}

void SCombatHud::Save() const
{
    if (const ACombatArenaController* Owner = Controller.Get())
    {
        Owner->SaveBars();
    }
}

void SCombatHud::Notice(const FText& Text, const FName Content)
{
    NoticeText = Text;
    NoticeUntilMs = NowMs() + NoticeMs;
    RefusedContent = Content;
    RefusedMs = NowMs();
}

void SCombatHud::Refused(const FName Content, const ECombatResult Reason)
{
    // A press on a running attack is ignored quietly.
    if (Reason != ECombatResult::AlreadyAttacking)
    {
        Notice(CombatHudText::Refusal(Reason, Content, Player(), NowMs()), Content);
    }
}

void SCombatHud::Pressed(const FName Content)
{
    PressedContent = Content;
    PressedMs = NowMs();
}

void SCombatHud::ToggleWindow(const EWindow Window)
{
    Picked.Reset();
    if (OpenWindows.Remove(Window) == 0)
    {
        OpenWindows.Add(Window);
    }
}

void SCombatHud::Pick(const FIntPoint Step)
{
    const TArray<FName> Content = Controller.IsValid() ? Controller->GetArena()->GetWindowContent() : TArray<FName>();
    if (!Content.IsEmpty())
    {
        const int32 Old = Picked ? Content.Find(*Picked) : INDEX_NONE;
        SetPicked(Content[Old == INDEX_NONE ? 0 : (Old + Step.X + AbilityColumns * Step.Y + Content.Num()) % Content.Num()]);
    }
}

void SCombatHud::SetPicked(const FName Content)
{
    if (!Controller.IsValid() || !OpenWindows.Contains(EWindow::Abilities))
    {
        return;
    }
    // Locked slots take nothing, so the keys go on fighting.
    if (Controller->Bars.Options.bLockSlots)
    {
        NoticeSlotsLocked();
        return;
    }
    Picked = Content;
}

bool SCombatHud::PlacePicked(const FActionSlotRef Slot)
{
    if (!Picked || !Controller.IsValid())
    {
        return false;
    }
    FActionBars& Bars = Controller->Bars;
    if (Picked->IsNone())
    {
        Bars.Clear(Slot);
        Notice(LOCTEXT("SlotCleared", "Slot cleared"), NAME_None);
    }
    else
    {
        Bars.Assign(Slot, *Picked);
        Notice(FText::Format(LOCTEXT("SlotFilled", "Placed: {0}"), CombatHudText::NameOf(*Picked)), NAME_None);
    }
    Save();
    // One choice, one key: the next one fights again.
    Picked.Reset();
    return true;
}

void SCombatHud::NoticeSlotsLocked()
{
    Notice(LOCTEXT("SlotsLocked", "The slots are locked"), NAME_None);
}

bool SCombatHud::IsAnnounced(const FCombatant& Foe)
{
    return Foe.IsWindingUpHeavy() && Foe.Tier == EEncounterTier::Unique;
}

bool SCombatHud::Threatens(const FCombatant& Foe, const FIntPoint PointCm)
{
    return IsAnnounced(Foe) && IsInArea(Foe, PointCm);
}

bool SCombatHud::CloseTop()
{
    if (bMenuOpen)
    {
        bMenuOpen = false;
        return true;
    }
    if (Picked)
    {
        Picked.Reset();
        return true;
    }
    if (OpenWindows.IsEmpty())
    {
        return false;
    }
    OpenWindows.Pop();
    return true;
}

int32 SCombatHud::ShownOrbs(const FCombatant& Self) const
{
    return FMath::Max(0, Self.Orbs - Flights.Num());
}

void SCombatHud::Tick(const FGeometry& Geometry, const double CurrentTime, const float DeltaTime)
{
    LocalSize = Geometry.GetLocalSize();
    ViewScale = Geometry.Scale;
    const FCombatEncounter* Fight = Encounter();
    const FCombatant* Self = Player();
    if (!Fight || !Self)
    {
        return;
    }
    MapMetres = FMath::FInterpTo(MapMetres, MapRadius(MapStep), static_cast<double>(DeltaTime), 9.0);
    const TArray<FCombatEvent>& Events = Fight->GetEvents();
    if (Fight != SeenEncounter || Events.Num() < EventCursor)
    {
        SeenEncounter = Fight;
        EventCursor = 0;
        WindUpStartMs.Reset();
        Flights.Reset();
        OrbsSeen = Self->Orbs;
    }
    const int64 Now = NowMs();
    int64 NextFlightMs = Now;
    for (const FOrbFlight& Flight : Flights)
    {
        NextFlightMs = FMath::Max(NextFlightMs, Flight.StartMs + FlightStaggerMs);
    }
    for (; EventCursor < Events.Num(); ++EventCursor)
    {
        const FCombatEvent& Event = Events[EventCursor];
        const FCombatant* Source = Fight->Find(Event.SourceId);
        switch (Event.Type)
        {
        case ECombatEventType::AttackWindUp:
            WindUpStartMs.Add(Event.SourceId, Event.TimeMs);
            break;
        case ECombatEventType::Hit:
        {
            const ECombatNumber Kind = NumberOf(Event, *Fight, Self->Id);
            if (Kind == ECombatNumber::None)
            {
                break;
            }
            const FCombatant* Hurt = Fight->Find(Event.TargetId);
            const bool bOnPlayer = Hurt && Hurt->Kind == ECombatantKind::Player;
            const bool bUnleashed = Source && Source->UnleashState == EUnleashState::Active;
            const bool bOthers = Kind == ECombatNumber::Others;
            Numbers.Add({ Event.TargetId, FText::AsNumber(bOnPlayer ? -Event.Amount : Event.Amount),
                bOthers ? OthersNumber : bOnPlayer ? FLinearColor(1.0f, 0.34f, 0.2f) : bUnleashed ? FLinearColor(1.0f, 0.74f, 0.25f) : FLinearColor(0.95f, 0.92f, 0.85f),
                Now, FMath::FRandRange(-12.0f, 12.0f), bOthers });
            FFloatingNumber& Number = Numbers.Last();
            Number.SourceId = Event.SourceId;
            Number.bWeapon = !GetStrikingWeapon(Source, Event.AbilityId).IsNone();
            Number.StartMs += Number.bWeapon ? FMath::RoundToInt64(Controller->GetArena()->GetToHit(Event.SourceId) * 1000.0f) : 0;
            break;
        }
        case ECombatEventType::Healed:
            if (const ECombatNumber Kind = NumberOf(Event, *Fight, Self->Id); Kind != ECombatNumber::None)
            {
                const bool bOthers = Kind == ECombatNumber::Others;
                Numbers.Add({ Event.TargetId, FText::Format(LOCTEXT("Healed", "+{0}"), Event.Amount), bOthers ? OthersNumber : FLinearColor(0.4f, 0.9f, 0.6f), Now, 0.0f, bOthers });
            }
            break;
        case ECombatEventType::OrbGained:
            // Amount is the new count: one orb flies per bead it fills, so a Unique sends all five one after the other.
            if (Source && Event.TargetId == Self->Id)
            {
                for (int32 Bead = FMath::Min(OrbsSeen, Event.Amount - 1); Bead < Event.Amount; ++Bead)
                {
                    Flights.Add({ FVector(Source->PositionCm.X, Source->PositionCm.Y, 40.0), Bead, NextFlightMs });
                    NextFlightMs += FlightStaggerMs;
                }
                OrbsSeen = Event.Amount;
            }
            break;
        case ECombatEventType::QueueRefused:
            if (Event.SourceId == Self->Id)
            {
                Refused(Event.AbilityId, Event.Reason);
            }
            break;
        case ECombatEventType::CastInterrupted:
            if (Event.SourceId == Self->Id)
            {
                InterruptedCast = Event.AbilityId;
                InterruptedMs = Now;
            }
            break;
        case ECombatEventType::Unleashed:
            OrbsSeen = Event.SourceId == Self->Id ? 0 : OrbsSeen;
            break;
        default:
            break;
        }
    }
    if (Self->bCasting)
    {
        // The next cast takes the place of the sign; when it succeeds, the old one must not come back.
        InterruptedCast = NAME_None;
    }
    Numbers.RemoveAll([Now](const FFloatingNumber& Number) { return Now - Number.StartMs > NumberMs; });
    for (FFloatingNumber& Number : Numbers)
    {
        if (!Number.Offset && Now >= Number.StartMs)
        {
            const TOptional<FVector> Point = Number.SourceId != 0 ? Controller->GetArena()->FindHitPoint(Number.SourceId, Number.CombatantId, Number.bWeapon) : TOptional<FVector>();
            Number.Offset = Point ? *Point - Controller->GetArena()->GetCombatantLocation(Number.CombatantId) : FVector(0.0, 0.0, 60.0);
        }
    }
    Flights.RemoveAll([Now](const FOrbFlight& Flight) { return Now - Flight.StartMs > FlightMs; });

    Health.Step(Self->Id, Self->Health, Self->MaxHealth, DeltaTime);
    Focus.Step(Self->Id, GetDisplayFocus(*Self, Now), GetBaseCombatRules().MaxFocus, DeltaTime);
    if (const FCombatant* Foe = Target())
    {
        TargetHealth.Step(Foe->Id, Foe->Health, Foe->MaxHealth, DeltaTime);
    }
}

int32 SCombatHud::GetDisplayFocus(const FCombatant& Self, const int64 Now)
{
    const FCombatRules& Rules = GetBaseCombatRules();
    // The server's own regeneration rule; the next command syncs the same value.
    return static_cast<int32>(FMath::Min<int64>(Rules.MaxFocus, Self.Focus + (Now - Self.FocusUpdatedMs) / Rules.FocusRegenIntervalMs));
}

FName SCombatHud::GetInterruptedCast() const
{
    return NowMs() - InterruptedMs < InterruptedShownMs ? InterruptedCast : NAME_None;
}

SCombatHud::FSlotView SCombatHud::ViewOf(const FName Content) const
{
    FSlotView View;
    const FCombatant* Self = Player();
    const FCombatEncounter* Fight = Encounter();
    if (!Self || !Fight)
    {
        return View;
    }
    const FCombatRules& Rules = GetBaseCombatRules();
    const int64 Now = NowMs();
    if (const FCombatAbility* Ability = Rules.FindAbility(Content))
    {
        const int64 Ready = Self->AbilityReadyMs.FindRef(Content);
        if (Ready > Now && Ability->CooldownMs > 0)
        {
            View.CooldownShare = static_cast<float>(Ready - Now) / Ability->CooldownMs;
            View.CooldownSeconds = CombatHudText::SecondsLeft(Ready, Now);
        }
        else if (Self->GlobalReadyMs > Now)
        {
            View.CooldownShare = static_cast<float>(Self->GlobalReadyMs - Now) / Rules.GlobalCooldownMs;
        }
        View.bLowFocus = GetDisplayFocus(*Self, Now) < Ability->FocusCost;
        const ECombatResult Status = Ability->IsSelfBuff() ? ECombatResult::Accepted : Fight->GetTargetStatus(Self->Id, Content);
        View.bFar = Status == ECombatResult::TargetOutOfRange;
        View.bInvalidTarget = IsInvalidTarget(Status);
        View.bActive = Self->bCasting && Self->CastAbility == Content;
        View.bQueued = Self->QueuedAbility == Content;
        // While the player stands in the announced area, every guard that can still be raised is outlined.
        const FCombatant* Foe = Target();
        const bool bThreatened = Foe && Threatens(*Foe, Self->PositionCm);
        const bool bBuffRunning = Self->ActiveBuff.IsSet() && Self->ActiveBuff->EndsMs > Now;
        View.bGuardCue = bThreatened && Ability->SelfBuff.IncomingDamagePercent < 100 && Ready <= Now && !View.bLowFocus
            && !bBuffRunning;
    }
    else if (const FPotion* Potion = Rules.FindPotion(Content))
    {
        View.Count = Self->Potions.FindRef(Content);
        const int64 Ready = Self->PotionReadyMs[static_cast<uint8>(Potion->Kind)];
        if (Ready > Now)
        {
            View.CooldownShare = static_cast<float>(Ready - Now) / Potion->LockMs;
            View.CooldownSeconds = CombatHudText::SecondsLeft(Ready, Now);
        }
    }
    else if (Content == SitAction)
    {
        View.bActive = Self->bSeated;
    }
    else if (Content == AttackAction)
    {
        // Outlined while the server repeats it; the sweep runs from swing to swing.
        View.bActive = Self->AttackTargetId != 0;
        const ECombatResult Status = Fight->GetAttackStatus(Self->Id);
        View.bFar = Status == ECombatResult::TargetOutOfRange;
        View.bInvalidTarget = IsInvalidTarget(Status);
        const FBasicAttack* Attack = Rules.FindBasicAttack(Self->Weapon);
        View.CooldownShare = Attack ? FMath::Max(0.0f, static_cast<float>(Self->SwingReadyMs - Now) / Attack->IntervalMs) : 0.0f;
    }
    return View;
}

const SCombatHud::FHit* SCombatHud::HitAt(const FVector2D Local) const
{
    for (int32 Index = Hits.Num() - 1; Index >= 0; --Index)
    {
        if (Hits[Index].Rect.IsInsideOrOn(Local))
        {
            return &Hits[Index];
        }
    }
    return nullptr;
}

void SCombatHud::ToggleOption(const int32 Option)
{
    FOwnBarOptions& Options = Controller->Bars.Options;
    switch (Option)
    {
    case 0: Options.bVertical = !Options.bVertical; break;
    case 1: Options.bTwoLines = !Options.bTwoLines; break;
    case 2: Options.bTransparent = !Options.bTransparent; break;
    case 3: Options.bLockSlots = !Options.bLockSlots; break;
    case 4: Options.bLockBar = !Options.bLockBar; break;
    case 6:
        Controller->Bars.bAutoAttack = !Controller->Bars.bAutoAttack;
        Controller->StateAutoAttack();
        break;
    case 7:
    case 8:
    case 9:
    {
        EEffectLevel& Level = Controller->Bars.Effects.Levels[Option - 7];
        Level = static_cast<EEffectLevel>((static_cast<int32>(Level) + 1) % static_cast<int32>(EEffectLevel::Count));
        break;
    }
    case 10: Controller->Bars.bOthersNumbers = !Controller->Bars.bOthersNumbers; break;
    default: Options.SizePercent = Options.SizePercent == 100 ? 120 : Options.SizePercent == 120 ? 80 : 100; break;
    }
}

// Everything that acts on the press itself; slots, grips and the size track start a drag instead.
void SCombatHud::Click(const FHit& Hit)
{
    FActionBars& Bars = Controller->Bars;
    switch (Hit.Kind)
    {
    case EHit::Page:
        Bars.SetPage((Bars.GetPage() + Hit.Value + FActionBars::Pages) % FActionBars::Pages);
        break;
    case EHit::Unleash:
        Controller->Unleash();
        return;
    case EHit::MapZoom:
        MapStep = FMath::Clamp(MapStep + Hit.Value, 0, MapSteps - 1);
        return;
    case EHit::Target:
        Controller->UseContent(AttackAction);
        return;
    case EHit::Fold:
        Bars.Options.bFolded = !Bars.Options.bFolded;
        break;
    case EHit::ToggleWindow:
        ToggleWindow(static_cast<EWindow>(Hit.Value));
        return;
    case EHit::WindowClose:
        OpenWindows.Remove(static_cast<EWindow>(Hit.Value));
        return;
    case EHit::SizeReset:
        Bars.HudPercent = 100;
        break;
    case EHit::SlotsReset:
        if (bSlotsResetAsked)
        {
            Controller->FirstLayout();
        }
        bSlotsResetAsked = !bSlotsResetAsked && !Bars.Options.bLockSlots;
        break;
    case EHit::Arrangement:
        Bars.Arrangement = static_cast<EHudArrangement>(Hit.Value);
        break;
    case EHit::Option:
        ToggleOption(Hit.Value);
        break;
    default:
        return;
    }
    Save();
}

FReply SCombatHud::OnMouseButtonDown(const FGeometry& Geometry, const FPointerEvent& Event)
{
    const FVector2D Local = Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition());
    const FHit* Found = Event.GetEffectingButton() == EKeys::LeftMouseButton ? HitAt(Local) : nullptr;
    Picked.Reset();
    // Any other click takes the question back.
    bSlotsResetAsked = bSlotsResetAsked && Found && Found->Kind == EHit::SlotsReset;
    if (!Controller.IsValid() || !Found)
    {
        bMenuOpen = false;
        return FReply::Unhandled();
    }
    const FHit Hit = *Found;
    bMenuOpen = Hit.Kind == EHit::Menu && !bMenuOpen;
    FActionBars& Bars = Controller->Bars;
    Drag = FDrag();
    Drag.Start = Drag.Now = Local;
    switch (Hit.Kind)
    {
    case EHit::Slot:
        Drag.Content = Bars.Get(Hit.Slot);
        if (Drag.Content.IsNone())
        {
            return FReply::Handled();
        }
        Drag.Kind = EDrag::Slot;
        Drag.bFromSlot = true;
        Drag.Source = Hit.Slot;
        break;
    case EHit::WindowItem:
        Drag.Kind = EDrag::Slot;
        Drag.Content = Hit.Content;
        break;
    case EHit::Grip:
        if (Bars.Options.bLockBar)
        {
            Notice(LOCTEXT("BarLocked", "The bar is locked"), NAME_None);
            return FReply::Handled();
        }
        Drag.Kind = EDrag::OwnBar;
        Drag.Grab = Local - Bars.GetOwnBarPosition(LocalSize, Unit());
        break;
    case EHit::WindowBody:
    case EHit::WindowTitle:
    {
        const EWindow Window = static_cast<EWindow>(Hit.Value);
        OpenWindows.Remove(Window);
        OpenWindows.Add(Window);
        if (Hit.Kind == EHit::WindowBody)
        {
            return FReply::Handled();
        }
        Drag.Kind = EDrag::Window;
        Drag.Window = Hit.Value;
        Drag.Grab = Local - Hit.Rect.Min;
        break;
    }
    case EHit::SizeTrack:
        Drag.Kind = EDrag::HudSize;
        Drag.Track = Hit.Rect;
        DragTo(Local);
        break;
    default:
        Click(Hit);
        return FReply::Handled();
    }
    return FReply::Handled().CaptureMouse(SharedThis(this));
}

void SCombatHud::DragTo(const FVector2D Local)
{
    Drag.Now = Local;
    switch (Drag.Kind)
    {
    case EDrag::OwnBar:
        Controller->Bars.MoveOwnBar(Local - Drag.Grab, LocalSize, Unit());
        break;
    case EDrag::Window:
        WindowPositions[Drag.Window] = Local - Drag.Grab;
        break;
    case EDrag::HudSize:
        Drag.HudPercent = FActionBars::SnapHudPercent(FMath::GetMappedRangeValueClamped(
            FVector2D(Drag.Track.Min.X, Drag.Track.Max.X), FVector2D(FActionBars::MinHudPercent, FActionBars::MaxHudPercent), Local.X));
        break;
    case EDrag::Slot:
        // Clicking and dragging are told apart by a distance of 6 pixels.
        if (!Drag.bActive && !Drag.bRefused && FVector2D::Distance(Drag.Now, Drag.Start) * ViewScale >= DragThresholdPx)
        {
            Drag.bRefused = Controller->Bars.Options.bLockSlots;
            Drag.bActive = !Drag.bRefused;
            if (Drag.bRefused)
            {
                NoticeSlotsLocked();
            }
        }
        break;
    default:
        break;
    }
}

FReply SCombatHud::OnMouseMove(const FGeometry& Geometry, const FPointerEvent& Event)
{
    if (Drag.Kind == EDrag::None || !Controller.IsValid())
    {
        return FReply::Unhandled();
    }
    DragTo(Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition()));
    return FReply::Handled();
}

FReply SCombatHud::OnMouseWheel(const FGeometry& Geometry, const FPointerEvent& Event)
{
    // Over a window, a list or a slot the wheel is the HUD's; over the world it goes on to the camera.
    const FHit* Over = HitAt(Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition()));
    return Drag.Kind != EDrag::None || (Over && Over->Kind != EHit::Target) ? FReply::Handled() : FReply::Unhandled();
}

void SCombatHud::OnMouseCaptureLost(const FCaptureLostEvent& Event)
{
    // Alt+Tab or a focus change mid-drag: end it, keeping a bar move that already happened.
    if (Drag.Kind == EDrag::OwnBar)
    {
        Save();
    }
    Drag = FDrag();
}

FReply SCombatHud::OnMouseButtonUp(const FGeometry& Geometry, const FPointerEvent& Event)
{
    if (Drag.Kind == EDrag::None || !Controller.IsValid() || Event.GetEffectingButton() != EKeys::LeftMouseButton)
    {
        return FReply::Unhandled();
    }
    DragTo(Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition()));
    const FDrag Done = Drag;
    Drag = FDrag();
    FActionBars& Bars = Controller->Bars;
    if (Done.Kind == EDrag::HudSize)
    {
        Bars.HudPercent = Done.HudPercent;
    }
    else if (Done.Kind == EDrag::Slot && Done.bActive)
    {
        const FHit* Over = HitAt(Done.Now);
        if (Over && Over->Kind == EHit::Slot)
        {
            Done.bFromSlot ? Bars.Move(Done.Source, Over->Slot) : Bars.Assign(Over->Slot, Done.Content);
        }
        else if (Done.bFromSlot)
        {
            Bars.Clear(Done.Source);
            Notice(LOCTEXT("SlotCleared", "Slot cleared"), NAME_None);
        }
    }
    else if (Done.Kind == EDrag::Slot && Done.bFromSlot && !Done.bRefused)
    {
        Controller->UseSlot(Done.Source);
    }
    if (Done.Kind == EDrag::OwnBar || Done.Kind == EDrag::HudSize || Done.bActive)
    {
        Save();
    }
    return FReply::Handled().ReleaseMouseCapture();
}

#undef LOCTEXT_NAMESPACE
