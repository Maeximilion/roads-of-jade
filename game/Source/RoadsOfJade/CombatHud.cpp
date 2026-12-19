#include "CombatHud.h"

#include "CombatArena.h"
#include "Fonts/FontMeasure.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"

#define LOCTEXT_NAMESPACE "RoadsOfJadeHud"

using namespace RoadsOfJade;

namespace
{
// Reference sizes in pixels at 1920x1080 (docs/design/combat-hud.md).
constexpr float MainSlotPx = 66.0f;
constexpr float GapPx = 4.0f;
constexpr float MarginPx = 16.0f;
constexpr float FrameWidthPx = 300.0f;
constexpr float DragThresholdPx = 6.0f;
constexpr int64 NoticeMs = 1600;
constexpr int64 ShakeMs = 300;
constexpr int64 NumberMs = 1000;
constexpr int64 FlightMs = 750;
constexpr int64 FlightStaggerMs = 170;
constexpr int32 OptionCount = 7;

const FLinearColor Panel(0.02f, 0.02f, 0.02f, 0.6f);
const FLinearColor Ink(0.0f, 0.0f, 0.0f, 0.85f);
const FLinearColor Paper(0.96f, 0.94f, 0.88f);
const FLinearColor Jade(0.56f, 0.86f, 0.70f);
const FLinearColor Cord(0.62f, 0.10f, 0.08f);
const FLinearColor Amber(1.0f, 0.69f, 0.18f);
const FLinearColor Danger(0.95f, 0.36f, 0.22f);
const FLinearColor HealthRed(0.72f, 0.16f, 0.12f);
const FLinearColor FocusBlue(0.22f, 0.45f, 0.85f);

struct FContentText
{
    FName Id;
    FText Name;
    FText Short;
};

const FContentText* FindText(const FName Id)
{
    static const TArray<FContentText> Texts = {
        { TEXT("HengdaoCut"), LOCTEXT("HengdaoCut", "Hengdao cut"), LOCTEXT("HengdaoCutShort", "Cut") },
        { TEXT("RisingSlash"), LOCTEXT("RisingSlash", "Rising slash"), LOCTEXT("RisingSlashShort", "Rise") },
        { TEXT("HengdaoGuard"), LOCTEXT("HengdaoGuard", "Hengdao guard"), LOCTEXT("HengdaoGuardShort", "Guard") },
        { TEXT("BowShot"), LOCTEXT("BowShot", "Bow shot"), LOCTEXT("BowShotShort", "Shot") },
        { TEXT("PinningArrow"), LOCTEXT("PinningArrow", "Pinning arrow"), LOCTEXT("PinningArrowShort", "Pin") },
        { TEXT("SteadyAim"), LOCTEXT("SteadyAim", "Steady aim"), LOCTEXT("SteadyAimShort", "Aim") },
        { TEXT("FireBolt"), LOCTEXT("FireBolt", "Fire bolt"), LOCTEXT("FireBoltShort", "Fire") },
        { TEXT("FrostGuard"), LOCTEXT("FrostGuard", "Frost guard"), LOCTEXT("FrostGuardShort", "Frost") },
        { TEXT("Spark"), LOCTEXT("Spark", "Spark"), LOCTEXT("SparkShort", "Spark") },
        { TEXT("HealthPotion1"), LOCTEXT("HealthPotion1", "Health potion"), LOCTEXT("HealthPotion1Short", "Heal") },
        { TEXT("HealthGrain"), LOCTEXT("HealthGrain", "Health grain"), LOCTEXT("HealthGrainShort", "Grain") },
        { TEXT("VigorGrain"), LOCTEXT("VigorGrain", "Vigor grain"), LOCTEXT("VigorGrainShort", "Vigor") },
        { TEXT("RegenerationPotion"), LOCTEXT("RegenerationPotion", "Regeneration potion"), LOCTEXT("RegenerationPotionShort", "Regen") },
        { TEXT("Sit"), LOCTEXT("Sit", "Sit down or stand up"), LOCTEXT("SitShort", "Sit") },
        { TEXT("ErshuGlideStrike"), LOCTEXT("ErshuGlideStrike", "Glide strike"), FText::GetEmpty() },
        { TEXT("RoadBanditCleave"), LOCTEXT("RoadBanditCleave", "Cleave"), FText::GetEmpty() },
        { TEXT("FieldRatLeap"), LOCTEXT("FieldRatLeap", "Leap"), FText::GetEmpty() },
        { TEXT("Ershu"), LOCTEXT("Ershu", "Ershu"), FText::GetEmpty() },
    };
    return Texts.FindByPredicate([Id](const FContentText& Text) { return Text.Id == Id; });
}

FText NameOf(const FName Id)
{
    const FContentText* Text = FindText(Id);
    return Text ? Text->Name : LOCTEXT("UnknownContent", "Unknown");
}

FText ShortOf(const FName Id)
{
    const FContentText* Text = FindText(Id);
    return Text && !Text->Short.IsEmpty() ? Text->Short : LOCTEXT("UnknownShort", "?");
}

FText TierName(const EEncounterTier Tier)
{
    switch (Tier)
    {
    case EEncounterTier::Champion: return LOCTEXT("TierChampion", "Champion");
    case EEncounterTier::Giant: return LOCTEXT("TierGiant", "Giant");
    case EEncounterTier::Unique: return LOCTEXT("TierUnique", "Unique");
    case EEncounterTier::Party: return LOCTEXT("TierParty", "Party");
    case EEncounterTier::PartyChampion: return LOCTEXT("TierPartyChampion", "Party champion");
    case EEncounterTier::PartyGiant: return LOCTEXT("TierPartyGiant", "Party giant");
    default: return LOCTEXT("TierNormal", "Normal");
    }
}

int32 SecondsLeft(const int64 UntilMs, const int64 NowMs)
{
    return static_cast<int32>(FMath::DivideAndRoundUp<int64>(FMath::Max<int64>(0, UntilMs - NowMs), 1000));
}

FText Digit(const int32 Key)
{
    return FText::AsNumber((Key + 1) % 10);
}

int32 DisplayFocus(const FCombatant& Player, const int64 NowMs)
{
    const FCombatRules& Rules = GetBaseCombatRules();
    if (Player.Focus >= Rules.MaxFocus)
    {
        return Player.Focus;
    }
    // The server's own regeneration rule; the next command syncs the same value.
    return static_cast<int32>(FMath::Min<int64>(Rules.MaxFocus,
        Player.Focus + (NowMs - Player.FocusUpdatedMs) / Rules.FocusRegenIntervalMs));
}
}

namespace CombatHudText
{
FText EmptySlot()
{
    return LOCTEXT("EmptySlot", "This slot is empty");
}

FText Refusal(const ECombatResult Reason, const FName Content, const FCombatant* Player, const int64 NowMs)
{
    const FCombatRules& Rules = GetBaseCombatRules();
    switch (Reason)
    {
    case ECombatResult::TargetOutOfRange: return LOCTEXT("TooFar", "Too far away");
    case ECombatResult::NotEnoughFocus: return LOCTEXT("NoFocus", "Not enough focus");
    case ECombatResult::NoTarget: return LOCTEXT("NoTarget", "No target");
    case ECombatResult::TargetDefeated: return LOCTEXT("TargetDefeated", "The target is defeated");
    case ECombatResult::TargetHidden: return LOCTEXT("TargetHidden", "The target is out of sight");
    case ECombatResult::TargetGone: return LOCTEXT("TargetGone", "The target is gone");
    case ECombatResult::TargetNotHostile: return LOCTEXT("NotHostile", "Not a hostile target");
    case ECombatResult::Seated: return LOCTEXT("Seated", "Not while sitting");
    case ECombatResult::NoPotion: return LOCTEXT("NoPotion", "None left");
    case ECombatResult::HealthFull: return LOCTEXT("HealthFull", "Health is full");
    case ECombatResult::LevelTooLow: return LOCTEXT("LevelTooLow", "Your level is too low");
    case ECombatResult::AbilityNotEquipped: return LOCTEXT("NotEquipped", "Not with this weapon");
    case ECombatResult::CasterDefeated: return LOCTEXT("Defeated", "You are defeated");
    case ECombatResult::AlreadyCasting:
        return Player && Player->UnleashState == EUnleashState::Channel
            ? LOCTEXT("NoAbilityInChannel", "No abilities while the unleashing builds")
            : LOCTEXT("AlreadyCasting", "Already casting");
    case ECombatResult::AlreadyUnleashed:
        return Player && Player->UnleashState == EUnleashState::Channel
            ? LOCTEXT("UnleashBuilding", "The unleashing is building")
            : LOCTEXT("AlreadyUnleashed", "Already unleashed");
    case ECombatResult::NotEnoughOrbs:
        return FText::Format(LOCTEXT("OrbsMissing", "{0} more {0}|plural(one=orb,other=orbs) to unleash"),
            Rules.Unleash.MaxOrbs - (Player ? Player->Orbs : 0));
    case ECombatResult::AbilityCooldown:
        return FText::Format(LOCTEXT("CooldownLeft", "{0}: {1} s left"), NameOf(Content),
            Player ? SecondsLeft(Player->AbilityReadyMs.FindRef(Content), NowMs) : 0);
    case ECombatResult::PotionCooldown:
    {
        const FPotion* Potion = Rules.FindPotion(Content);
        return FText::Format(LOCTEXT("CooldownLeft", "{0}: {1} s left"), NameOf(Content),
            Player && Potion ? SecondsLeft(Player->PotionReadyMs[static_cast<uint8>(Potion->Kind)], NowMs) : 0);
    }
    default: return LOCTEXT("NotNow", "Not possible right now");
    }
}
}

// Immediate drawing in the widget's local space; every call gets its own layer so later calls draw on top.
struct FCombatHudPainter
{
    const FGeometry& Geometry;
    FSlateWindowElementList& Out;
    int32 Layer;
    float U;
    const FSlateBrush* White = FCoreStyle::Get().GetBrush("WhiteBrush");

    void Box(const FVector2D Position, const FVector2D Size, const FLinearColor& Color)
    {
        FSlateDrawElement::MakeBox(Out, ++Layer, Geometry.ToPaintGeometry(FVector2f(Size), FSlateLayoutTransform(FVector2f(Position))),
            White, ESlateDrawEffect::None, Color);
    }

    void Line(TArray<FVector2f> Points, const FLinearColor& Color, const float Thickness)
    {
        FSlateDrawElement::MakeLines(Out, ++Layer, Geometry.ToPaintGeometry(), MoveTemp(Points), ESlateDrawEffect::None, Color, true, Thickness);
    }

    void Segment(const FVector2D From, const FVector2D To, const FLinearColor& Color, const float Thickness, const bool bDashed = false)
    {
        if (!bDashed)
        {
            Line({ FVector2f(From), FVector2f(To) }, Color, Thickness);
            return;
        }
        const double Length = FVector2D::Distance(From, To);
        const double Dash = 5.0 * U;
        for (double At = 0.0; At < Length; At += 2.0 * Dash)
        {
            Line({ FVector2f(FMath::Lerp(From, To, At / Length)), FVector2f(FMath::Lerp(From, To, FMath::Min(Length, At + Dash) / Length)) },
                Color, Thickness);
        }
    }

    void Frame(const FVector2D Position, const FVector2D Size, const FLinearColor& Color, const float Thickness, const bool bDashed = false)
    {
        const FVector2D A = Position;
        const FVector2D B(Position.X + Size.X, Position.Y);
        const FVector2D C = Position + Size;
        const FVector2D D(Position.X, Position.Y + Size.Y);
        Segment(A, B, Color, Thickness, bDashed);
        Segment(B, C, Color, Thickness, bDashed);
        Segment(C, D, Color, Thickness, bDashed);
        Segment(D, A, Color, Thickness, bDashed);
    }

    TArray<FVector2f> CirclePoints(const FVector2D Center, const float Radius, const int32 Steps = 32) const
    {
        TArray<FVector2f> Points;
        for (int32 Step = 0; Step <= Steps; ++Step)
        {
            const double Angle = 2.0 * PI * Step / Steps;
            Points.Add(FVector2f(Center + FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * Radius));
        }
        return Points;
    }

    void Circle(const FVector2D Center, const float Radius, const FLinearColor& Color, const float Thickness)
    {
        Line(CirclePoints(Center, Radius), Color, Thickness);
    }

    void Disc(const FVector2D Center, const float Radius, const FLinearColor& Color)
    {
        Circle(Center, Radius * 0.5f, Color, Radius);
    }

    static FSlateFontInfo Font(const float Size, const bool bBold)
    {
        return FCoreStyle::GetDefaultFontStyle(bBold ? "Bold" : "Regular", FMath::Max(6, FMath::RoundToInt(Size)));
    }

    FVector2D Measure(const FText& Text, const float Size, const bool bBold = false) const
    {
        return FSlateApplication::Get().GetRenderer()->GetFontMeasureService()->Measure(Text, Font(Size * U, bBold));
    }

    // Text with a dark shadow; AlignX 0 is left, 0.5 centred, 1 right of Position.
    void Text(const FVector2D Position, const FText& Text, const float Size, const FLinearColor& Color, const float AlignX = 0.0f,
        const bool bBold = false)
    {
        const FVector2D At = AlignX == 0.0f ? Position : Position - FVector2D(Measure(Text, Size, bBold).X * AlignX, 0.0);
        const FSlateFontInfo Info = Font(Size * U, bBold);
        FSlateDrawElement::MakeText(Out, ++Layer, Geometry.ToPaintGeometry(FVector2f(1.0f, 1.0f), FSlateLayoutTransform(FVector2f(At + FVector2D(U, U)))),
            Text, Info, ESlateDrawEffect::None, Ink.CopyWithNewOpacity(Ink.A * Color.A));
        FSlateDrawElement::MakeText(Out, ++Layer, Geometry.ToPaintGeometry(FVector2f(1.0f, 1.0f), FSlateLayoutTransform(FVector2f(At))),
            Text, Info, ESlateDrawEffect::None, Color);
    }

    void Bar(const FVector2D Position, const FVector2D Size, const float Share, const FLinearColor& Fill)
    {
        Box(Position, Size, FLinearColor(0.0f, 0.0f, 0.0f, 0.7f));
        Box(Position, FVector2D(Size.X * FMath::Clamp(Share, 0.0f, 1.0f), Size.Y), Fill);
        Frame(Position, Size, Ink, 1.0f);
    }
};

void SCombatHud::Construct(const FArguments& Args)
{
    Controller = Args._Controller;
    SetCanTick(true);
}

float SCombatHud::Unit() const
{
    const ACombatArenaController* Owner = Controller.Get();
    return static_cast<float>(LocalSize.Y / 1080.0) * (Owner ? Owner->Bars.HudPercent : 100) / 100.0f;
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
    const ACombatArenaController* Owner = Controller.Get();
    const ACombatArenaMode* Arena = Owner ? Owner->GetArena() : nullptr;
    return Arena && Arena->GetEncounter() ? Arena->GetEncounter()->Find(Arena->GetPlayerId()) : nullptr;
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
    ShakeContent = Content;
    ShakeStartMs = NowMs();
}

void SCombatHud::Refused(const FName Content, const ECombatResult Reason)
{
    // A press during the shared cooldown is ignored quietly, as in the approved draft.
    if (Reason != ECombatResult::GlobalCooldown)
    {
        Notice(CombatHudText::Refusal(Reason, Content, Player(), NowMs()), Content);
    }
}

void SCombatHud::Tick(const FGeometry& Geometry, const double CurrentTime, const float DeltaTime)
{
    LocalSize = Geometry.GetLocalSize();
    ViewScale = Geometry.Scale;
    const FCombatEncounter* Fight = Encounter();
    if (!Fight)
    {
        return;
    }
    const TArray<FCombatEvent>& Events = Fight->GetEvents();
    if (Fight != SeenEncounter || Events.Num() < EventCursor)
    {
        SeenEncounter = Fight;
        EventCursor = 0;
        WindUpStartMs.Reset();
        Flights.Reset();
        const FCombatant* Self = Player();
        OrbsSeen = Self ? Self->Orbs : 0;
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
            const FCombatant* Hurt = Fight->Find(Event.TargetId);
            const bool bOnPlayer = Hurt && Hurt->Kind == ECombatantKind::Player;
            const bool bUnleashed = Source && Source->UnleashState == EUnleashState::Active;
            Numbers.Add({ Event.TargetId, FText::AsNumber(bOnPlayer ? -Event.Amount : Event.Amount),
                bOnPlayer ? Danger : bUnleashed ? Amber : Paper, Now, FMath::FRandRange(-12.0f, 12.0f) });
            break;
        }
        case ECombatEventType::Healed:
            Numbers.Add({ Event.TargetId, FText::Format(LOCTEXT("Healed", "+{0}"), Event.Amount), Jade, Now, 0.0f });
            break;
        case ECombatEventType::OrbGained:
            // Amount is the new count: one orb flies per bead it fills, so a Unique sends all five one after the other.
            if (Source && Player() && Event.TargetId == Player()->Id)
            {
                for (int32 Bead = FMath::Min(OrbsSeen, Event.Amount - 1); Bead < Event.Amount; ++Bead)
                {
                    Flights.Add({ FVector(Source->PositionCm.X, Source->PositionCm.Y, 40.0), Bead, NextFlightMs });
                    NextFlightMs += FlightStaggerMs;
                }
                OrbsSeen = Event.Amount;
            }
            break;
        case ECombatEventType::Unleashed:
            OrbsSeen = Player() && Event.SourceId == Player()->Id ? 0 : OrbsSeen;
            break;
        default:
            break;
        }
    }
    Numbers.RemoveAll([Now](const FFloatingNumber& Number) { return Now - Number.StartMs > NumberMs; });
    Flights.RemoveAll([Now](const FOrbFlight& Flight) { return Now - Flight.StartMs > FlightMs; });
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
            View.CooldownSeconds = SecondsLeft(Ready, Now);
        }
        else if (Self->GlobalReadyMs > Now)
        {
            View.CooldownShare = static_cast<float>(Self->GlobalReadyMs - Now) / Rules.GlobalCooldownMs;
        }
        View.bLowFocus = DisplayFocus(*Self, Now) < Ability->FocusCost;
        View.bFar = !Ability->IsSelfBuff() && Fight->GetTargetStatus(Self->Id, Content) == ECombatResult::TargetOutOfRange;
        View.bActive = Self->bCasting && Self->CastAbility == Content;
        // A skill announced on the player outlines every guard that can still be raised.
        const FCombatant* Foe = Target();
        const bool bSkillAnnounced = Foe && Foe->bWindingUp && !Foe->WindUpSkill.IsNone() && Foe->WindUpTargetId == Self->Id;
        const bool bBuffRunning = Self->ActiveBuff.IsSet() && Self->ActiveBuff->EndsMs > Now;
        View.bGuardCue = bSkillAnnounced && Ability->SelfBuff.IncomingDamagePercent < 100 && Ready <= Now && !View.bLowFocus
            && !bBuffRunning;
    }
    else if (const FPotion* Potion = Rules.FindPotion(Content))
    {
        View.Count = Self->Potions.FindRef(Content);
        const int64 Ready = Self->PotionReadyMs[static_cast<uint8>(Potion->Kind)];
        if (Ready > Now)
        {
            View.CooldownShare = static_cast<float>(Ready - Now) / Potion->LockMs;
            View.CooldownSeconds = SecondsLeft(Ready, Now);
        }
    }
    else if (Content == SitAction)
    {
        View.bActive = Self->bSeated;
    }
    return View;
}

void SCombatHud::PaintSlot(FCombatHudPainter& Paint, FVector2D Position, const float Size, const FName Content, const FText& Key,
    const bool bTransparent) const
{
    const float U = Paint.U;
    if (Content.IsNone())
    {
        Paint.Box(Position, FVector2D(Size), FLinearColor(0.0f, 0.0f, 0.0f, bTransparent ? 0.1f : 0.3f));
        Paint.Frame(Position, FVector2D(Size), Paper.CopyWithNewOpacity(0.45f), 1.5f * U, true);
        Paint.Text(Position + FVector2D(4.0f * U, 2.0f * U), Key, 10.0f, Paper.CopyWithNewOpacity(0.6f));
        return;
    }
    const int64 Now = NowMs();
    if (Content == ShakeContent && Now - ShakeStartMs < ShakeMs)
    {
        Position.X += FMath::Sin((Now - ShakeStartMs) * 0.06f) * 4.0f * U;
    }
    const FSlotView View = ViewOf(Content);
    const bool bFaded = View.bLowFocus || View.bFar || View.Count == 0;
    const float Alpha = bFaded ? 0.35f : 1.0f;
    Paint.Box(Position, FVector2D(Size), FLinearColor(0.10f, 0.16f, 0.14f, bTransparent ? 0.5f : 0.95f));
    Paint.Text(Position + FVector2D(Size * 0.5f, Size * 0.42f), ShortOf(Content), 12.0f * Size / (MainSlotPx * U), Paper.CopyWithNewOpacity(Alpha), 0.5f, true);
    if (View.CooldownShare > 0.0f)
    {
        // The dark sweep shrinks from the bottom; only an own cooldown shows its seconds.
        const float Height = Size * FMath::Clamp(View.CooldownShare, 0.0f, 1.0f);
        Paint.Box(Position + FVector2D(0.0f, Size - Height), FVector2D(Size, Height), FLinearColor(0.0f, 0.0f, 0.0f, 0.65f));
        if (View.CooldownSeconds > 0)
        {
            Paint.Text(Position + FVector2D(Size * 0.5f, Size * 0.3f), FText::AsNumber(View.CooldownSeconds), 18.0f, Paper, 0.5f, true);
        }
    }
    const FVector2D Corner = Position + FVector2D(Size - 12.0f * U, 12.0f * U);
    if (View.bLowFocus)
    {
        // A drop, crossed out.
        Paint.Circle(Corner + FVector2D(0.0f, 2.0f * U), 5.0f * U, FocusBlue, 2.0f * U);
        Paint.Line({ FVector2f(Corner + FVector2D(0.0f, -8.0f * U)), FVector2f(Corner + FVector2D(-4.0f * U, -1.0f * U)) }, FocusBlue, 2.0f * U);
        Paint.Line({ FVector2f(Corner + FVector2D(0.0f, -8.0f * U)), FVector2f(Corner + FVector2D(4.0f * U, -1.0f * U)) }, FocusBlue, 2.0f * U);
        Paint.Segment(Corner + FVector2D(-7.0f * U, 8.0f * U), Corner + FVector2D(7.0f * U, -8.0f * U), Paper, 2.0f * U);
    }
    else if (View.bFar)
    {
        // A double arrow: the target is beyond this ability's range.
        for (const float Offset : { -4.0f, 3.0f })
        {
            const FVector2D Tip = Corner + FVector2D(Offset * U + 4.0f * U, 0.0f);
            Paint.Line({ FVector2f(Tip + FVector2D(-5.0f * U, -6.0f * U)), FVector2f(Tip), FVector2f(Tip + FVector2D(-5.0f * U, 6.0f * U)) }, Danger, 2.5f * U);
        }
    }
    if (View.Count != INDEX_NONE)
    {
        Paint.Text(Position + FVector2D(Size - 4.0f * U, Size - 18.0f * U), FText::AsNumber(View.Count), 11.0f, Paper, 1.0f, true);
    }
    Paint.Text(Position + FVector2D(4.0f * U, 2.0f * U), Key, 10.0f, Paper.CopyWithNewOpacity(0.85f));
    const FLinearColor Edge = View.bGuardCue ? Amber : View.bActive ? Jade : Ink;
    Paint.Frame(Position, FVector2D(Size), Edge, (View.bGuardCue ? 4.0f : View.bActive ? 3.0f : 1.5f) * U);
}

void SCombatHud::PaintFrames(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const FCombatant* Self = Player();
    if (!Self)
    {
        return;
    }
    const FCombatRules& Rules = GetBaseCombatRules();
    const int64 Now = NowMs();

    // Own frame: name, level, health, focus, the cord and the unleashing line.
    const FVector2D Own(MarginPx * U, MarginPx * U);
    const float Width = FrameWidthPx * U;
    Paint.Box(Own, FVector2D(Width, 124.0f * U), Panel);
    Paint.Text(Own + FVector2D(10.0f * U, 6.0f * U), FText::Format(LOCTEXT("OwnName", "You, level {0}"), Self->Level), 14.0f, Paper, 0.0f, true);
    const FVector2D HealthAt = Own + FVector2D(10.0f * U, 30.0f * U);
    Paint.Bar(HealthAt, FVector2D(Width - 20.0f * U, 18.0f * U), static_cast<float>(Self->Health) / FMath::Max(1, Self->MaxHealth), HealthRed);
    Paint.Text(HealthAt + FVector2D((Width - 20.0f * U) * 0.5f, 1.0f * U),
        FText::Format(LOCTEXT("Health", "Health {0} / {1}"), Self->Health, Self->MaxHealth), 11.0f, Paper, 0.5f);
    const int32 Focus = DisplayFocus(*Self, Now);
    const FVector2D FocusAt = Own + FVector2D(10.0f * U, 52.0f * U);
    Paint.Bar(FocusAt, FVector2D(Width - 20.0f * U, 16.0f * U), static_cast<float>(Focus) / Rules.MaxFocus, FocusBlue);
    Paint.Text(FocusAt + FVector2D((Width - 20.0f * U) * 0.5f, 0.0f), FText::Format(LOCTEXT("Focus", "Focus {0}"), Focus), 10.0f, Paper, 0.5f);

    // The cord: beads fill with orbs; unleashed, the same beads drain as the clock, last bead first.
    const int32 MaxOrbs = Rules.Unleash.MaxOrbs;
    const int32 Shown = FMath::Max(0, Self->Orbs - Flights.Num());
    const bool bRunning = Self->UnleashState != EUnleashState::None;
    const bool bFull = Self->Orbs >= MaxOrbs || bRunning;
    const double Left = Self->UnleashState == EUnleashState::Active
        ? static_cast<double>(Self->UnleashEndsMs - Now) / Rules.Unleash.DurationMs * MaxOrbs : 0.0;
    const float Radius = 9.0f * U;
    const FVector2D CordAt = Own + FVector2D(24.0f * U, 88.0f * U);
    const float Step = 34.0f * U;
    Paint.Line({ FVector2f(CordAt - FVector2D(14.0f * U, 0.0f)), FVector2f(CordAt + FVector2D(Step * (MaxOrbs - 1) + 14.0f * U, 0.0f)) }, Cord, 3.0f * U);
    for (int32 Bead = 0; Bead < MaxOrbs; ++Bead)
    {
        const FVector2D Center = CordAt + FVector2D(Step * Bead, 0.0f);
        const double Fill = Self->UnleashState == EUnleashState::Active ? FMath::Clamp(Left - Bead, 0.0, 1.0)
            : Self->UnleashState == EUnleashState::Channel || Bead < Shown ? 1.0 : 0.0;
        if (bFull)
        {
            Paint.Circle(Center, Radius + 4.0f * U, Jade.CopyWithNewOpacity(0.45f), 2.0f * U);
        }
        Paint.Disc(Center, Radius, FLinearColor(0.05f, 0.08f, 0.07f));
        // Liquid level: horizontal chords from the bottom up to the fill.
        for (float Y = Radius; Y > Radius - 2.0f * Radius * Fill; Y -= 1.0f * U)
        {
            const float Half = FMath::Sqrt(FMath::Max(0.0f, Radius * Radius - Y * Y));
            Paint.Line({ FVector2f(Center + FVector2D(-Half, Y)), FVector2f(Center + FVector2D(Half, Y)) }, Jade, 1.5f * U);
        }
        Paint.Circle(Center, Radius, Ink, 1.5f * U);
    }
    FText Line;
    if (Self->UnleashState == EUnleashState::Channel)
    {
        Line = LOCTEXT("Channel", "Unleashing ...");
    }
    else if (Self->UnleashState == EUnleashState::Active)
    {
        Line = FText::Format(LOCTEXT("Unleashed", "Unleashed: {0} s"), SecondsLeft(Self->UnleashEndsMs, Now));
    }
    else if (bFull)
    {
        Line = LOCTEXT("TabUnleash", "Tab: unleash");
    }
    if (!Line.IsEmpty())
    {
        Paint.Text(Own + FVector2D(10.0f * U, 102.0f * U), Line, 13.0f, Jade, 0.0f, true);
    }

    // Target frame: name, tier, level, health and the announced attack below it.
    const FCombatant* Foe = Target();
    if (!Foe || Foe->Kind != ECombatantKind::Enemy)
    {
        return;
    }
    const FVector2D Other = Own + FVector2D(Width + MarginPx * U, 0.0f);
    Paint.Box(Other, FVector2D(Width, 70.0f * U), Panel);
    Paint.Text(Other + FVector2D(10.0f * U, 6.0f * U), NameOf(Foe->LootProfile), 14.0f, Paper, 0.0f, true);
    Paint.Text(Other + FVector2D(Width - 10.0f * U, 8.0f * U),
        FText::Format(LOCTEXT("TierLevel", "{0}, level {1}"), TierName(Foe->Tier), Foe->Level), 11.0f, Paper, 1.0f);
    const FVector2D FoeHealthAt = Other + FVector2D(10.0f * U, 32.0f * U);
    Paint.Bar(FoeHealthAt, FVector2D(Width - 20.0f * U, 18.0f * U), static_cast<float>(Foe->Health) / FMath::Max(1, Foe->MaxHealth), HealthRed);
    Paint.Text(FoeHealthAt + FVector2D((Width - 20.0f * U) * 0.5f, 1.0f * U),
        Foe->IsDefeated() ? LOCTEXT("FoeDefeated", "Defeated") : FText::Format(LOCTEXT("FoeHealth", "{0} / {1}"), Foe->Health, Foe->MaxHealth),
        11.0f, Paper, 0.5f);
    if (!Foe->bWindingUp)
    {
        return;
    }
    const bool bSkill = !Foe->WindUpSkill.IsNone();
    const int64 Start = WindUpStartMs.Contains(Foe->Id) ? WindUpStartMs[Foe->Id] : Now;
    const float Progress = Foe->WindUpEndsMs > Start ? static_cast<float>(Now - Start) / (Foe->WindUpEndsMs - Start) : 1.0f;
    const FVector2D AttackAt = Other + FVector2D(0.0f, 74.0f * U);
    Paint.Box(AttackAt, FVector2D(Width, 40.0f * U), Panel);
    Paint.Text(AttackAt + FVector2D(10.0f * U, 3.0f * U),
        bSkill ? FText::Format(LOCTEXT("SkillAnnounced", "Skill: {0}"), NameOf(Foe->WindUpSkill)) : LOCTEXT("StrikeAnnounced", "Strike"),
        12.0f, bSkill ? Amber : Paper, 0.0f, true);
    FNumberFormattingOptions Tenths;
    Tenths.MinimumFractionalDigits = 1;
    Tenths.MaximumFractionalDigits = 1;
    Paint.Text(AttackAt + FVector2D(Width - 10.0f * U, 3.0f * U),
        FText::Format(LOCTEXT("SecondsTenths", "{0} s"), FText::AsNumber(FMath::Max<int64>(0, Foe->WindUpEndsMs - Now) / 1000.0, &Tenths)),
        12.0f, Paper, 1.0f);
    const FVector2D BarAt = AttackAt + FVector2D(10.0f * U, 24.0f * U);
    const FVector2D BarSize(Width - 20.0f * U, 9.0f * U);
    Paint.Bar(BarAt, BarSize, Progress, bSkill ? Amber : Paper.CopyWithNewOpacity(0.8f));
    if (bSkill)
    {
        // Stripes mark a skill apart from the basic strike without relying on colour.
        for (float X = 0.0f; X + BarSize.Y < BarSize.X; X += 8.0f * U)
        {
            Paint.Line({ FVector2f(BarAt + FVector2D(X, BarSize.Y)), FVector2f(BarAt + FVector2D(X + BarSize.Y, 0.0f)) }, Ink.CopyWithNewOpacity(0.6f), 2.0f * U);
        }
    }
}

void SCombatHud::PaintWorld(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const FCombatant* Self = Player();
    const FCombatEncounter* Fight = Encounter();
    const ACombatArenaController* Owner = Controller.Get();
    if (!Self || !Fight || !Owner)
    {
        return;
    }
    const int64 Now = NowMs();
    const FCombatant* Foe = Target();
    if (Foe && Foe->Kind == ECombatantKind::Enemy && !Foe->IsDefeated())
    {
        const FVector Base(Foe->PositionCm.X, Foe->PositionCm.Y, -88.0);
        // The ring is dashed while the target is beyond the reach of a targeted ability on the bars.
        bool bFar = false;
        for (int32 Key = 0; Key < FActionBars::SlotsPerPage; ++Key)
        {
            for (const EActionBar Bar : { EActionBar::Main, EActionBar::Own })
            {
                const FName Content = Owner->Bars.Get(Owner->Bars.KeySlot(Bar, Key));
                bFar |= !Content.IsNone() && Fight->GetTargetStatus(Self->Id, Content) == ECombatResult::TargetOutOfRange;
            }
        }
        TArray<FVector2D> Ring;
        for (int32 Step = 0; Step <= 32; ++Step)
        {
            const double Angle = 2.0 * PI * Step / 32;
            FVector2D Point;
            if (Project(Base + FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.0) * 110.0, Point))
            {
                Ring.Add(Point);
            }
        }
        for (int32 Index = 1; Index < Ring.Num(); ++Index)
        {
            if (!bFar || Index % 2 == 0)
            {
                Paint.Segment(Ring[Index - 1], Ring[Index], Danger, 3.0f * U);
            }
        }
        FVector2D Head;
        if (Project(Base + FVector(0.0, 0.0, 190.0), Head))
        {
            Paint.Text(Head, NameOf(Foe->LootProfile), 13.0f, Paper, 0.5f, true);
        }
        FVector2D Sign;
        if (Foe->bWindingUp && Project(Base + FVector(0.0, 0.0, 250.0), Sign))
        {
            const int64 Start = WindUpStartMs.Contains(Foe->Id) ? WindUpStartMs[Foe->Id] : Now;
            const float Progress = FMath::Clamp(Foe->WindUpEndsMs > Start ? static_cast<float>(Now - Start) / (Foe->WindUpEndsMs - Start) : 1.0f, 0.0f, 1.0f);
            if (Foe->WindUpSkill.IsNone())
            {
                // Basic strike: a ring closes on a dot.
                const float Radius = (26.0f - 17.0f * Progress) * U;
                Paint.Circle(Sign, Radius, Ink, 6.0f * U);
                Paint.Circle(Sign, Radius, Paper, 3.0f * U);
                Paint.Disc(Sign, 6.0f * U, Ink);
                Paint.Disc(Sign, 4.0f * U, Paper);
            }
            else
            {
                // Skill: two rows of teeth close, about twice the size of the ring.
                const float Gap = (34.0f * (1.0f - Progress) + 3.0f) * U;
                const float Half = 50.0f * U;
                const int32 Teeth = 6;
                for (const float Side : { -1.0f, 1.0f })
                {
                    TArray<FVector2f> Jaw;
                    const float BaseY = Sign.Y + Side * (Gap + 14.0f * U);
                    for (int32 Tooth = 0; Tooth < Teeth; ++Tooth)
                    {
                        const float X0 = Sign.X - Half + 2.0f * Half * Tooth / Teeth;
                        const float X1 = Sign.X - Half + 2.0f * Half * (Tooth + 1) / Teeth;
                        Jaw.Add(FVector2f(X0, BaseY));
                        Jaw.Add(FVector2f((X0 + X1) * 0.5f, Sign.Y + Side * Gap));
                    }
                    Jaw.Add(FVector2f(Sign.X + Half, BaseY));
                    Jaw.Add(FVector2f(Sign.X - Half, BaseY));
                    Paint.Line(Jaw, Ink, 7.0f * U);
                    Paint.Line(MoveTemp(Jaw), Amber, 3.5f * U);
                }
            }
        }
    }
    for (const FFloatingNumber& Number : Numbers)
    {
        const FCombatant* Hurt = Fight->Find(Number.CombatantId);
        FVector2D At;
        if (Hurt && Project(FVector(Hurt->PositionCm.X, Hurt->PositionCm.Y, 120.0), At))
        {
            const float Age = static_cast<float>(Now - Number.StartMs) / NumberMs;
            Paint.Text(At + FVector2D(Number.Jitter * U, -60.0f * U * Age), Number.Text, 18.0f, Number.Color.CopyWithNewOpacity(1.0f - Age * Age), 0.5f, true);
        }
    }
}

void SCombatHud::PaintMainBar(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const ACombatArenaController* Owner = Controller.Get();
    const FCombatant* Self = Player();
    if (!Owner || !Self)
    {
        return;
    }
    const FActionBars& Bars = Owner->Bars;
    const float Size = MainSlotPx * U;
    const float Gap = GapPx * U;
    const float Width = FActionBars::SlotsPerPage * Size + (FActionBars::SlotsPerPage - 1) * Gap;
    const FVector2D At((LocalSize.X - Width) * 0.5f, LocalSize.Y - Size - MarginPx * U);
    Paint.Box(At - FVector2D(6.0f * U), FVector2D(Width + 52.0f * U, Size + 12.0f * U), Panel);
    for (int32 Key = 0; Key < FActionBars::SlotsPerPage; ++Key)
    {
        const FActionSlotRef Slot = Bars.KeySlot(EActionBar::Main, Key);
        const FVector2D Position = At + FVector2D(Key * (Size + Gap), 0.0f);
        PaintSlot(Paint, Position, Size, Bars.Get(Slot), Digit(Key), false);
        Hits.Add({ FBox2D(Position, Position + FVector2D(Size)), EHit::Slot, Slot });
    }
    // Page buttons F1 to F4 on the right of the bar.
    const float ButtonHeight = (Size - 3.0f * 2.0f * U) / FActionBars::Pages;
    for (int32 Page = 0; Page < FActionBars::Pages; ++Page)
    {
        const FVector2D Position = At + FVector2D(Width + 8.0f * U, Page * (ButtonHeight + 2.0f * U));
        const FVector2D ButtonSize(34.0f * U, ButtonHeight);
        const bool bShown = Page == Bars.GetPage();
        Paint.Box(Position, ButtonSize, bShown ? Jade : FLinearColor(0.12f, 0.14f, 0.13f));
        Paint.Text(Position + FVector2D(ButtonSize.X * 0.5f, -1.0f * U), FText::Format(LOCTEXT("PageKey", "F{0}"), Page + 1), 9.0f,
            bShown ? Ink : Paper, 0.5f, bShown);
        Hits.Add({ FBox2D(Position, Position + ButtonSize), EHit::Page, {}, Page });
    }

    // Above the bar: the own cast or channel, active buffs with seconds and one line for a refused action.
    const int64 Now = NowMs();
    const FCombatRules& Rules = GetBaseCombatRules();
    const float CastWidth = 320.0f * U;
    const FVector2D CastAt((LocalSize.X - CastWidth) * 0.5f, At.Y - 36.0f * U);
    const FCombatAbility* Cast = Self->bCasting ? Rules.FindAbility(Self->CastAbility) : nullptr;
    if (Cast || Self->UnleashState == EUnleashState::Channel)
    {
        const int64 Length = Cast ? Cast->CastMs : Rules.Unleash.ChannelMs;
        const int64 Ends = Cast ? Self->CastEndsMs : Self->UnleashEndsMs;
        Paint.Bar(CastAt, FVector2D(CastWidth, 16.0f * U), 1.0f - static_cast<float>(Ends - Now) / FMath::Max<int64>(1, Length),
            Cast ? Paper.CopyWithNewOpacity(0.85f) : Jade);
        Paint.Text(CastAt + FVector2D(CastWidth * 0.5f, 0.0f), Cast ? NameOf(Cast->Id) : LOCTEXT("ChannelName", "Unleashing"), 11.0f,
            Ink.CopyWithNewOpacity(1.0f), 0.5f, true);
    }
    TArray<TPair<FText, int32>> Buffs;
    if (Self->ActiveBuff.IsSet() && Self->ActiveBuff->EndsMs > Now)
    {
        Buffs.Add({ ShortOf(Self->ActiveBuff->AbilityId), SecondsLeft(Self->ActiveBuff->EndsMs, Now) });
    }
    if (Self->RegenBonusEndsMs > Now)
    {
        Buffs.Add({ ShortOf(TEXT("RegenerationPotion")), SecondsLeft(Self->RegenBonusEndsMs, Now) });
    }
    const float BuffWidth = 70.0f * U;
    FVector2D BuffAt((LocalSize.X - Buffs.Num() * (BuffWidth + Gap)) * 0.5f, At.Y - 66.0f * U);
    for (const TPair<FText, int32>& Buff : Buffs)
    {
        Paint.Box(BuffAt, FVector2D(BuffWidth, 24.0f * U), Panel);
        Paint.Frame(BuffAt, FVector2D(BuffWidth, 24.0f * U), Jade, 1.5f * U);
        Paint.Text(BuffAt + FVector2D(BuffWidth * 0.5f, 3.0f * U), FText::Format(LOCTEXT("BuffSeconds", "{0} {1}"), Buff.Key, Buff.Value),
            11.0f, Paper, 0.5f, true);
        BuffAt.X += BuffWidth + Gap;
    }
    if (Now < NoticeUntilMs)
    {
        Paint.Text(FVector2D(LocalSize.X * 0.5f, At.Y - 100.0f * U), NoticeText, 16.0f, FLinearColor(1.0f, 0.86f, 0.62f), 0.5f, true);
    }
}

void SCombatHud::PaintOwnBar(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const ACombatArenaController* Owner = Controller.Get();
    if (!Owner)
    {
        return;
    }
    const FActionBars& Bars = Owner->Bars;
    const FOwnBarOptions& Options = Bars.Options;
    const FVector2D At = Bars.GetOwnBarPosition(LocalSize, U);
    const FVector2D Size = Bars.GetOwnBarSize(U);
    const float Grip = FActionBars::OwnGripPx * U;
    Paint.Box(At, Size, Panel.CopyWithNewOpacity(Options.bTransparent ? 0.12f : Panel.A));

    // The grip carries the fold arrow and the options; the rest of it drags the bar.
    const FVector2D GripSize = Options.bVertical ? FVector2D(Size.X, Grip) : FVector2D(Grip, Size.Y);
    Paint.Box(At, GripSize, FLinearColor(0.2f, 0.22f, 0.2f, Options.bTransparent ? 0.3f : 0.9f));
    Hits.Add({ FBox2D(At, At + GripSize), EHit::Grip });
    const FVector2D Fold = At;
    const FVector2D Gear = Options.bVertical ? At + FVector2D(Grip, 0.0f) : At + FVector2D(0.0f, Grip);
    const FVector2D Mid = Fold + FVector2D(Grip * 0.5f);
    const float Arrow = 5.0f * U;
    // The arrow points where the bar goes when clicked.
    const FVector2D Direction = Options.bVertical ? FVector2D(0.0, Options.bFolded ? 1.0 : -1.0) : FVector2D(Options.bFolded ? 1.0 : -1.0, 0.0);
    const FVector2D Across(-Direction.Y, Direction.X);
    Paint.Line({ FVector2f(Mid - Direction * Arrow + Across * Arrow), FVector2f(Mid + Direction * Arrow), FVector2f(Mid - Direction * Arrow - Across * Arrow) },
        Paper, 2.0f * U);
    Hits.Add({ FBox2D(Fold, Fold + FVector2D(Grip)), EHit::Fold });
    Paint.Circle(Gear + FVector2D(Grip * 0.5f), 5.0f * U, Paper, 2.0f * U);
    Paint.Disc(Gear + FVector2D(Grip * 0.5f), 2.0f * U, Paper);
    Hits.Add({ FBox2D(Gear, Gear + FVector2D(Grip)), EHit::Gear });
    if (Options.bLockBar || Options.bLockSlots)
    {
        const FVector2D Lock = Options.bVertical ? At + FVector2D(Size.X - Grip, 0.0f) : At + FVector2D(0.0f, Size.Y - Grip);
        Paint.Frame(Lock + FVector2D(Grip * 0.3f, Grip * 0.45f), FVector2D(Grip * 0.4f, Grip * 0.35f), Amber, 2.0f * U);
        Paint.Circle(Lock + FVector2D(Grip * 0.5f, Grip * 0.42f), Grip * 0.13f, Amber, 2.0f * U);
    }
    if (Options.bFolded)
    {
        return;
    }
    const float Slot = FActionBars::OwnSlotPx * Options.SizePercent / 100.0f * U;
    const float Gap = FActionBars::OwnGapPx * U;
    const int32 PerLine = FActionBars::OwnSlots / (Options.bTwoLines ? 2 : 1);
    for (int32 Key = 0; Key < FActionBars::OwnSlots; ++Key)
    {
        const float Along = Grip + Gap + (Key % PerLine) * (Slot + Gap);
        const float Line = Gap + (Key / PerLine) * (Slot + Gap);
        const FVector2D Position = At + (Options.bVertical ? FVector2D(Line, Along) : FVector2D(Along, Line));
        const FActionSlotRef Ref{ EActionBar::Own, Key };
        PaintSlot(Paint, Position, Slot, Bars.Get(Ref), FText::Format(LOCTEXT("OwnKey", "Alt {0}"), Digit(Key)), Options.bTransparent);
        Hits.Add({ FBox2D(Position, Position + FVector2D(Slot)), EHit::Slot, Ref });
    }
}

void SCombatHud::PaintWindows(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const ACombatArenaController* Owner = Controller.Get();
    if (!Owner)
    {
        return;
    }
    const FActionBars& Bars = Owner->Bars;
    if (bOptionsOpen)
    {
        const FOwnBarOptions& Options = Bars.Options;
        const auto OnOff = [](const bool bOn) { return bOn ? LOCTEXT("On", "On") : LOCTEXT("Off", "Off"); };
        const TPair<FText, FText> Rows[OptionCount] = {
            { LOCTEXT("Orientation", "Orientation"), Options.bVertical ? LOCTEXT("Vertical", "Vertical") : LOCTEXT("Horizontal", "Horizontal") },
            { LOCTEXT("Lines", "Lines"), Options.bTwoLines ? LOCTEXT("TwoLines", "Two") : LOCTEXT("OneLine", "One") },
            { LOCTEXT("Size", "Size"), FText::Format(LOCTEXT("Percent", "{0} %"), Options.SizePercent) },
            { LOCTEXT("Transparent", "Transparent"), OnOff(Options.bTransparent) },
            { LOCTEXT("LockSlots", "Lock slots"), OnOff(Options.bLockSlots) },
            { LOCTEXT("LockBar", "Lock bar"), OnOff(Options.bLockBar) },
            { LOCTEXT("HudSize", "HUD size"), FText::Format(LOCTEXT("Percent", "{0} %"), Bars.HudPercent) },
        };
        const FVector2D BarAt = Bars.GetOwnBarPosition(LocalSize, U);
        const FVector2D BarSize = Bars.GetOwnBarSize(U);
        const FVector2D Size(260.0f * U, (32.0f + OptionCount * 28.0f) * U);
        const bool bLeft = BarAt.X + BarSize.X * 0.5f > LocalSize.X * 0.5f;
        FVector2D At(bLeft ? BarAt.X - Size.X - 8.0f * U : BarAt.X + BarSize.X + 8.0f * U, BarAt.Y);
        At.X = FMath::Clamp<double>(At.X, 4.0, LocalSize.X - Size.X - 4.0);
        At.Y = FMath::Clamp<double>(At.Y, 4.0, LocalSize.Y - Size.Y - 4.0);
        Paint.Box(At, Size, FLinearColor(0.04f, 0.05f, 0.05f, 0.95f));
        Paint.Frame(At, Size, Jade, 1.5f * U);
        Paint.Text(At + FVector2D(10.0f * U, 6.0f * U), LOCTEXT("OwnBarOptions", "Own bar"), 13.0f, Paper, 0.0f, true);
        for (int32 Row = 0; Row < OptionCount; ++Row)
        {
            const FVector2D RowAt = At + FVector2D(6.0f * U, (32.0f + Row * 28.0f) * U);
            const FVector2D RowSize(Size.X - 12.0f * U, 24.0f * U);
            Paint.Box(RowAt, RowSize, FLinearColor(0.12f, 0.14f, 0.13f));
            Paint.Text(RowAt + FVector2D(6.0f * U, 4.0f * U), Rows[Row].Key, 11.0f, Paper);
            Paint.Text(RowAt + FVector2D(RowSize.X - 6.0f * U, 4.0f * U), Rows[Row].Value, 11.0f, Jade, 1.0f, true);
            Hits.Add({ FBox2D(RowAt, RowAt + RowSize), EHit::Option, {}, Row });
        }
    }
    if (bWindowOpen)
    {
        const ACombatArenaMode* Arena = Owner->GetArena();
        const TArray<FName> Content = Arena ? Arena->GetWindowContent() : TArray<FName>();
        const float Row = 52.0f * U;
        const FVector2D At(MarginPx * U, 220.0f * U);
        const FVector2D Size(330.0f * U, (34.0f * U) + Content.Num() * Row);
        Paint.Box(At, Size, FLinearColor(0.04f, 0.05f, 0.05f, 0.95f));
        Paint.Frame(At, Size, Jade, 1.5f * U);
        Paint.Text(At + FVector2D(10.0f * U, 6.0f * U), LOCTEXT("AbilityWindow", "Abilities and supplies (K)"), 13.0f, Paper, 0.0f, true);
        for (int32 Index = 0; Index < Content.Num(); ++Index)
        {
            const FVector2D SlotAt = At + FVector2D(10.0f * U, 32.0f * U + Index * Row);
            const float SlotSize = Row - 6.0f * U;
            PaintSlot(Paint, SlotAt, SlotSize, Content[Index], FText::GetEmpty(), false);
            Paint.Text(SlotAt + FVector2D(SlotSize + 10.0f * U, SlotSize * 0.3f), NameOf(Content[Index]), 12.0f, Paper);
            Hits.Add({ FBox2D(SlotAt, SlotAt + FVector2D(SlotSize)), EHit::WindowItem, {}, 0, Content[Index] });
        }
    }
}

int32 SCombatHud::OnPaint(const FPaintArgs& Args, const FGeometry& Geometry, const FSlateRect& CullingRect,
    FSlateWindowElementList& OutDrawElements, const int32 LayerId, const FWidgetStyle& Style, const bool bParentEnabled) const
{
    Hits.Reset();
    FCombatHudPainter Paint{ Geometry, OutDrawElements, LayerId, Unit() };
    PaintWorld(Paint);
    PaintFrames(Paint);
    PaintMainBar(Paint);
    PaintOwnBar(Paint);
    PaintWindows(Paint);

    const float U = Paint.U;
    const int64 Now = NowMs();
    // Orbs fly from the enemy to the next empty bead.
    for (const FOrbFlight& Flight : Flights)
    {
        const float Progress = FMath::Clamp(static_cast<float>(Now - Flight.StartMs) / FlightMs, 0.0f, 1.0f);
        FVector2D From;
        if (Progress <= 0.0f || !Project(Flight.From, From))
        {
            continue;
        }
        const FVector2D To = FVector2D(MarginPx * U, MarginPx * U) + FVector2D((24.0f + 34.0f * Flight.Bead) * U, 88.0f * U);
        const float Eased = Progress * Progress * (3.0f - 2.0f * Progress);
        const FVector2D Point = FMath::Lerp(From, To, Eased) - FVector2D(0.0, FMath::Sin(Progress * PI) * 160.0f * U);
        Paint.Disc(Point, 12.0f * U, Jade.CopyWithNewOpacity(0.35f));
        Paint.Disc(Point, 7.0f * U, Jade);
    }
    if (Drag.bActive && !Drag.bMoveBar)
    {
        if (const FHit* Over = HitAt(Drag.Now); Over && Over->Kind == EHit::Slot)
        {
            Paint.Frame(Over->Rect.Min, Over->Rect.GetSize(), Paper, 3.0f * U);
        }
        const float Size = MainSlotPx * 0.8f * U;
        PaintSlot(Paint, Drag.Now - FVector2D(Size * 0.5f), Size, Drag.Content, FText::GetEmpty(), true);
    }
    return Paint.Layer;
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
    ACombatArenaController* Owner = Controller.Get();
    if (!Owner)
    {
        return;
    }
    FActionBars& Bars = Owner->Bars;
    FOwnBarOptions& Options = Bars.Options;
    switch (Option)
    {
    case 0: Options.bVertical = !Options.bVertical; break;
    case 1: Options.bTwoLines = !Options.bTwoLines; break;
    case 2: Options.SizePercent = Options.SizePercent == 100 ? 120 : Options.SizePercent == 120 ? 80 : 100; break;
    case 3: Options.bTransparent = !Options.bTransparent; break;
    case 4: Options.bLockSlots = !Options.bLockSlots; break;
    case 5: Options.bLockBar = !Options.bLockBar; break;
    default: Bars.HudPercent = Bars.HudPercent == 100 ? 125 : 100; break;
    }
    Save();
}

FReply SCombatHud::OnMouseButtonDown(const FGeometry& Geometry, const FPointerEvent& Event)
{
    ACombatArenaController* Owner = Controller.Get();
    const FVector2D Local = Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition());
    const FHit* Hit = Event.GetEffectingButton() == EKeys::LeftMouseButton ? HitAt(Local) : nullptr;
    if (!Owner || !Hit)
    {
        return FReply::Unhandled();
    }
    FActionBars& Bars = Owner->Bars;
    Drag = FDrag();
    Drag.Start = Drag.Now = Local;
    switch (Hit->Kind)
    {
    case EHit::Slot:
        if (Bars.Get(Hit->Slot).IsNone())
        {
            return FReply::Handled();
        }
        Drag.bFromSlot = true;
        Drag.Source = Hit->Slot;
        Drag.Content = Bars.Get(Hit->Slot);
        break;
    case EHit::WindowItem:
        Drag.Content = Hit->Content;
        break;
    case EHit::Grip:
        if (Bars.Options.bLockBar)
        {
            Notice(LOCTEXT("BarLocked", "The bar is locked"), NAME_None);
            return FReply::Handled();
        }
        Drag.bMoveBar = true;
        Drag.Grab = Local - Bars.GetOwnBarPosition(LocalSize, Unit());
        break;
    case EHit::Fold:
        Bars.Options.bFolded = !Bars.Options.bFolded;
        Save();
        return FReply::Handled();
    case EHit::Gear:
        bOptionsOpen = !bOptionsOpen;
        return FReply::Handled();
    case EHit::Option:
        ToggleOption(Hit->Value);
        return FReply::Handled();
    case EHit::Page:
        Bars.SetPage(Hit->Value);
        Save();
        return FReply::Handled();
    }
    bPressed = true;
    return FReply::Handled().CaptureMouse(SharedThis(this));
}

FReply SCombatHud::OnMouseMove(const FGeometry& Geometry, const FPointerEvent& Event)
{
    ACombatArenaController* Owner = Controller.Get();
    if (!bPressed || !Owner)
    {
        return FReply::Unhandled();
    }
    Drag.Now = Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition());
    if (Drag.bMoveBar)
    {
        Owner->Bars.MoveOwnBar(Drag.Now - Drag.Grab, LocalSize, Unit());
        return FReply::Handled();
    }
    // Clicking and dragging are told apart by a distance of 6 pixels.
    if (!Drag.bActive && !Drag.bRefused && FVector2D::Distance(Drag.Now, Drag.Start) * ViewScale >= DragThresholdPx)
    {
        if (Owner->Bars.Options.bLockSlots)
        {
            Drag.bRefused = true;
            Notice(LOCTEXT("SlotsLocked", "The slots are locked"), NAME_None);
        }
        else
        {
            Drag.bActive = true;
        }
    }
    return FReply::Handled();
}

void SCombatHud::OnMouseCaptureLost(const FCaptureLostEvent& Event)
{
    // Alt+Tab or a focus change mid-drag: end it, keeping a bar move that already happened.
    if (bPressed && Drag.bMoveBar)
    {
        Save();
    }
    bPressed = false;
    Drag = FDrag();
}

FReply SCombatHud::OnMouseButtonUp(const FGeometry& Geometry, const FPointerEvent& Event)
{
    ACombatArenaController* Owner = Controller.Get();
    if (!bPressed || !Owner)
    {
        return FReply::Unhandled();
    }
    bPressed = false;
    const FDrag Done = Drag;
    Drag = FDrag();
    FActionBars& Bars = Owner->Bars;
    if (Done.bMoveBar)
    {
        Save();
    }
    else if (!Done.bActive)
    {
        if (Done.bFromSlot && !Done.bRefused)
        {
            Owner->UseSlot(Done.Source);
        }
    }
    else
    {
        const FHit* Over = HitAt(Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition()));
        if (Over && Over->Kind == EHit::Slot)
        {
            Done.bFromSlot ? Bars.Move(Done.Source, Over->Slot) : Bars.Assign(Over->Slot, Done.Content);
        }
        else if (Done.bFromSlot)
        {
            Bars.Clear(Done.Source);
            Notice(LOCTEXT("SlotCleared", "Slot cleared"), NAME_None);
        }
        Save();
    }
    return FReply::Handled().ReleaseMouseCapture();
}

#undef LOCTEXT_NAMESPACE
