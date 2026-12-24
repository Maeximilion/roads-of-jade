#include "CombatHud.h"

#include "CombatArena.h"
#include "CombatHudPainter.h"
#include "CombatHudText.h"
#include "Engine/TextureRenderTarget2D.h"

#define LOCTEXT_NAMESPACE "RoadsOfJadeHud"

using namespace RoadsOfJade;
using namespace CombatHudText;

// Drawing of the combat HUD. Sizes are template pixels at 1920x1080 and a HUD size of 100%.
namespace
{
constexpr float SlotPx = 50.0f;
constexpr float SlotGapPx = 4.5f;
constexpr float PortraitPx = 46.5f;
constexpr float BeadPx = 10.5f;
constexpr int64 RefusedShownMs = 480;
constexpr int64 PressedShownMs = 240;
constexpr int64 FlashMs = 340;
constexpr float LowShare = 0.3f;

const FVector2D Centred(0.5, 0.5);
const FVector2D LeftMiddle(0.0, 0.5);
const FVector2D RightMiddle(1.0, 0.5);

FLinearColor Rgb(const uint32 Hex, const float Alpha = 1.0f)
{
    FLinearColor Color(FColor((Hex >> 16) & 255, (Hex >> 8) & 255, Hex & 255));
    Color.A = Alpha;
    return Color;
}

const FLinearColor Ink = Rgb(0x050807);
const FLinearColor Paper = Rgb(0xece3cc);
const FLinearColor Dim = Rgb(0xb4ac97);
const FLinearColor Gold = Rgb(0xd6bf86);
const FLinearColor Jade = Rgb(0x5cc19c);
const FLinearColor JadeLight = Rgb(0xbdf2da);
const FLinearColor JadeDark = Rgb(0x1d6b52);
const FLinearColor Cinnabar = Rgb(0xc23b27);
const FLinearColor CinnabarLight = Rgb(0xee7052);
const FLinearColor Indigo = Rgb(0x8fb0e6);
const FLinearColor Amber = Rgb(0xffb02e);

FText Digit(const int32 Key)
{
    return FText::AsNumber((Key + 1) % 10);
}

FLinearColor AccentOf(const FName Content)
{
    const FCombatAbility* Ability = GetBaseCombatRules().FindAbility(Content);
    return GetBaseCombatRules().FindPotion(Content) ? Rgb(0xc2703a) : !Ability ? Rgb(0x8d877a)
        : Ability->IsSelfBuff() ? Jade : Ability->Element.IsNone() ? Rgb(0xc9b27a) : CinnabarLight;
}

// A thin bar with its ghost, label and numbers.
struct FVital
{
    const FSlidingBar& Bar;
    double Value;
    double Max;
    FLinearColor Light;
    FLinearColor Middle;
    FLinearColor Dark;
    FText Label;
    FText Numbers;
};

FVital HealthBar(const FSlidingBar& Bar, const FCombatant& Of)
{
    return { Bar, static_cast<double>(Of.Health), FMath::Max(1.0, static_cast<double>(Of.MaxHealth)), Rgb(0xf39a7c), Rgb(0xd04a31), Rgb(0x8a2213),
        Of.IsDefeated() ? LOCTEXT("DefeatedLabel", "Defeated") : LOCTEXT("HealthLabel", "Health"),
        Of.IsDefeated() ? FText() : FText::Format(LOCTEXT("CurrentOfMaximum", "{0} / {1}"), Of.Health, Of.MaxHealth) };
}

void PaintVital(FCombatHudPainter& Paint, const FVector2D Position, const FVector2D Size, const FVital& Vital, const float Pulse)
{
    const float U = Paint.U;
    const bool bLow = Vital.Value > 0.0 && Vital.Value / Vital.Max < LowShare;
    const auto Part = [&](const double From, const double To, const FLinearColor& Top, const FLinearColor& Bottom, const double Y0, const double Y1)
    {
        const double Left = Size.X * FMath::Clamp(From / Vital.Max, 0.0, 1.0);
        const double Right = Size.X * FMath::Clamp(To / Vital.Max, 0.0, 1.0);
        if (Right > Left)
        {
            Paint.Gradient(Position + FVector2D(Left, Size.Y * Y0), FVector2D(Right - Left, Size.Y * (Y1 - Y0)), { Top, Top, Bottom, Bottom });
        }
    };
    Paint.Box(Position, Size, Rgb(0x070a09, 0.8f));
    Part(0.0, Vital.Bar.Shown, Vital.Light, Vital.Middle, 0.0, 0.4);
    Part(0.0, Vital.Bar.Shown, Vital.Middle, Vital.Dark, 0.4, 1.0);
    // Translucent over the bar for a loss, ahead of it for a gain.
    const FLinearColor Ghost = FMath::Lerp(Vital.Light, FLinearColor::White, 0.4f).CopyWithNewOpacity(0.6f);
    Part(Vital.Bar.GhostLow(), Vital.Bar.GhostHigh(), Ghost, Ghost, 0.0, 1.0);
    Paint.Frame(Position, Size, bLow ? Amber.CopyWithNewOpacity(0.5f + 0.5f * Pulse) : Gold.CopyWithNewOpacity(0.35f), (bLow ? 2.0f : 1.0f) * U);
    double LabelX = 7.0 * U;
    if (bLow)
    {
        // The mark carries the meaning; the colour only supports it.
        const FVector2D Mark = Position + FVector2D(10.0 * U, Size.Y * 0.5);
        Paint.Disc(Mark, 6.5 * U, Amber);
        Paint.Box(Mark + FVector2D(-1.0, -4.5) * U, FVector2D(2.0, 5.5) * U, Ink);
        Paint.Box(Mark + FVector2D(-1.0, 2.5) * U, FVector2D(2.0, 2.0) * U, Ink);
        LabelX = 20.0 * U;
    }
    Paint.Text(Position + FVector2D(LabelX, Size.Y * 0.5), Vital.Label, 12.0f, Paper, LeftMiddle, true);
    Paint.Text(Position + FVector2D(Size.X - 7.0 * U, Size.Y * 0.5), Vital.Numbers, 12.0f, Paper, RightMiddle, true);
}

// A line that fades out at both ends, with a small knot in the middle.
void PaintDivider(FCombatHudPainter& Paint, const FVector2D Centre, const double HalfWidth)
{
    const FLinearColor Line = Gold.CopyWithNewOpacity(0.6f);
    const FLinearColor Clear = Gold.CopyWithNewOpacity(0.0f);
    const double Height = FMath::Max(1.0, 1.0 * Paint.U);
    Paint.Gradient(Centre - FVector2D(HalfWidth, 0.0), FVector2D(HalfWidth, Height), { Clear, Line, Line, Clear });
    Paint.Gradient(Centre, FVector2D(HalfWidth, Height), { Line, Clear, Clear, Line });
    const double R = 3.5 * Paint.U;
    Paint.Lines({ Centre - FVector2D(R, 0.0), Centre - FVector2D(0.0, R), Centre + FVector2D(R, 0.0), Centre + FVector2D(0.0, R) }, Gold, 1.2f * Paint.U, true);
}

void PaintButton(FCombatHudPainter& Paint, const FVector2D Position, const FVector2D Size, const FText& Label, const bool bOn)
{
    Paint.Box(Position, Size, bOn ? Jade.CopyWithNewOpacity(0.25f) : Paper.CopyWithNewOpacity(0.05f));
    Paint.Frame(Position, Size, bOn ? Jade : Gold.CopyWithNewOpacity(0.4f), 1.0f * Paint.U);
    if (bOn)
    {
        Paint.Box(Position + FVector2D(0.0, Size.Y - 2.0 * Paint.U), FVector2D(Size.X, 2.0 * Paint.U), Jade);
    }
    Paint.Text(Position + Size * 0.5, Label, 12.0f, Paper, Centred, bOn);
}

// One flame: a body that narrows to its tip and sways, a pale core and a few sparks. Level is 0 to 1.
void PaintFlame(FCombatHudPainter& Paint, const FVector2D Foot, const FVector2D Direction, const double Height, const double Width,
    const float Level, const double Seconds, const int32 Seed)
{
    const FVector2D Side(-Direction.Y, Direction.X);
    const double Flicker = 0.88 + 0.12 * FMath::Sin(Seconds * 12.0 + Seed * 2.1) * FMath::Sin(Seconds * 21.0 + Seed);
    const double Tall = Height * Flicker * (0.4 + 0.6 * Level);
    const auto Body = [&](const double Scale, const double Thick, const FLinearColor& Base, const FLinearColor& Tip, const bool bLight)
    {
        Paint.Ribbon(16, [&](const double Along)
        {
            const double High = Along * Scale;
            const double Sway = Width * 0.45 * High * High * FMath::Sin(Seconds * 7.0 - High * 3.5 + Seed * 1.7);
            const double Half = Width * Thick * FMath::Pow(1.0 - Along, 0.8) * (0.65 + 1.3 * Along);
            // It grows out of the bead and dies away at the tip.
            const float Ends = FMath::SmoothStep(0.0f, 0.12f, static_cast<float>(Along)) * (1.0f - FMath::Square(static_cast<float>(Along)));
            return FCombatHudPainter::FRibbonPoint{ Foot + Direction * Tall * High + Side * Sway, Side * Half,
                FCombatHudPainter::Fade(FMath::Lerp(Base, Tip, static_cast<float>(Along)), Level * Ends) };
        }, bLight);
    };
    // Shade behind the fire keeps it jade on a bright ground, light around it lets it glow on a dark one.
    Paint.Glow(Foot + Direction * Tall * 0.45, Width * 1.9, Tall * 0.8, Rgb(0x020907, 0.4f * Level));
    Paint.SoftGlow(Foot + Direction * Tall * 0.35, Width * 2.6, Rgb(0x1fa878, 0.16f * Level));
    Body(1.0, 1.5, Rgb(0x1fa878, 0.8f), Rgb(0x0f8a64, 0.3f), false);
    Body(0.85, 0.95, Rgb(0x2fc291, 0.4f), Rgb(0x1fa878, 0.3f), true);
    Body(0.5, 0.5, Rgb(0xd8ffef, 0.55f), Rgb(0x8df0cb, 0.35f), true);
    for (int32 Spark = 0; Spark < 4; ++Spark)
    {
        const double Age = FMath::Frac(Seconds * 0.9 + Spark * 0.27 + Seed * 0.37);
        const FVector2D At = Foot + Direction * Tall * (0.4 + 0.95 * Age) + Side * Width * 0.8 * FMath::Sin(Age * 9.0 + Spark * 2.4 + Seed);
        Paint.SoftGlow(At, (3.4 - 1.6 * Age) * Paint.U, Rgb(0xc8ffe8, FMath::Square(1.0f - static_cast<float>(Age)) * Level));
    }
}

// Vapour of the unleashing inside the ring of the portrait: it rises along both sides and leaves the face free.
void PaintVapour(FCombatHudPainter& Paint, const FVector2D Portrait, const double R, const float Level, const double Seconds)
{
    constexpr int32 Wisps = 8;
    for (int32 Wisp = 0; Wisp < Wisps; ++Wisp)
    {
        const double Life = FMath::Frac(Seconds * (0.16 + 0.03 * (Wisp % 3)) + Wisp * 0.37);
        const double Lean = (Wisp % 2 == 0 ? -1.0 : 1.0) * (0.5 + 0.09 * (Wisp % 4));
        const float Strength = Level * 0.2f * FMath::Sin(static_cast<float>(UE_DOUBLE_PI * Life));
        Paint.Ribbon(14, [&](const double Along)
        {
            const double Y = 0.95 - 1.5 * Life - 0.75 * Along;
            const double X = Lean + 0.1 * FMath::Sin(Seconds * 1.7 + Along * 4.0 + Wisp * 1.9);
            const double Out = FMath::Sqrt(X * X + Y * Y);
            const float Inside = 1.0f - FMath::SmoothStep(0.72f, 0.97f, static_cast<float>(Out));
            return FCombatHudPainter::FRibbonPoint{ Portrait + FVector2D(X, Y) * R, FVector2D(0.13 * R * (0.5 + Along), 0.0),
                Rgb(0x7fe8c2, Strength * Inside * FMath::Sin(static_cast<float>(UE_DOUBLE_PI * Along))) };
        }, true);
    }
}

FText JobName(const ECharacterJob Job)
{
    return Job == ECharacterJob::Trader ? LOCTEXT("Trader", "Trader") : Job == ECharacterJob::Hunter ? LOCTEXT("Hunter", "Hunter") : LOCTEXT("Thief", "Thief");
}

// The sign of a job, told apart by its shape: a coin with its square hole, an arrowhead, a dagger.
// shortcut: drawn shapes until there are icons with a provenance record.
void PaintJobSign(FCombatHudPainter& Paint, const FVector2D At, const ECharacterJob Job, const double Px)
{
    if (Job == ECharacterJob::Trader)
    {
        Paint.Ball(At, 0.5 * Px, Rgb(0xf0d79a), Rgb(0xb98a34), FVector2D(-0.12, -0.15) * Px);
        Paint.Box(At - FVector2D(0.15 * Px), FVector2D(0.3 * Px), Ink);
        return;
    }
    const bool bHunter = Job == ECharacterJob::Hunter;
    const FLinearColor Color = bHunter ? Rgb(0x8fc0f0) : Rgb(0xe0705c);
    const double Wide = bHunter ? 0.42 : 0.2;
    const FVector2D Tip = At - FVector2D(0.0, 0.55 * Px);
    const FVector2D Notch = At + FVector2D(0.0, (bHunter ? 0.15 : 0.55) * Px);
    for (const double Side : { -1.0, 1.0 })
    {
        const FLinearColor Half = Side < 0.0 ? Color : FMath::Lerp(Color, Ink, 0.35f);
        Paint.Mesh({ Tip, At + FVector2D(Side * Wide, bHunter ? 0.45 : 0.1) * Px, Notch }, { Half, Half, Half }, { 0, 1, 2 });
    }
    if (!bHunter)
    {
        Paint.Box(At + FVector2D(-0.3, 0.16) * Px, FVector2D(0.6, 0.1) * Px, Paper);
    }
}

// A head and shoulders, for a figure without a model.
void PaintNoFace(FCombatHudPainter& Paint, const FVector2D Portrait, const double R)
{
    const FLinearColor Hair = Rgb(0x0c0d0d);
    Paint.Fan(Portrait - FVector2D(0.0, R * 0.4), Rgb(0x2c4239), FCombatHudPainter::Ellipse(Portrait, R, R), Rgb(0x070a09));
    TArray<FVector2D> Shoulders;
    TArray<FVector2D> HairLine;
    for (int32 Step = 0; Step <= 12; ++Step)
    {
        const double Low = FMath::DegreesToRadians(25.0 + 130.0 * Step / 12);
        Shoulders.Add(Portrait + FVector2D(FMath::Cos(Low), FMath::Sin(Low)) * R);
        const double High = FMath::DegreesToRadians(180.0 + 180.0 * Step / 12);
        HairLine.Add(Portrait + FVector2D(FMath::Cos(High) * 0.34, FMath::Sin(High) * 0.36 - 0.18) * R);
    }
    Shoulders.Append({ Portrait + FVector2D(-0.3, 0.3) * R, Portrait + FVector2D(0.3, 0.3) * R });
    Paint.Fan(Portrait + FVector2D(0.0, 0.7) * R, Rgb(0x2f8f6f), Shoulders, Rgb(0x154536));
    Paint.Fan(Portrait - FVector2D(0.0, 0.2) * R, Rgb(0xc9a27c), FCombatHudPainter::Ellipse(Portrait - FVector2D(0.0, 0.12) * R, 0.3 * R, 0.38 * R), Rgb(0x8f6a4b));
    Paint.Fan(Portrait - FVector2D(0.0, 0.2) * R, Hair, HairLine, Hair);
    Paint.Disc(Portrait - FVector2D(0.0, 0.6) * R, 0.12 * R, Hair);
}
}

FVector2D SCombatHud::PortraitCentre() const
{
    return (IsCentred() ? FVector2D(76.5, 64.5) : FVector2D(103.5, 99.0)) * Unit();
}

FVector2D SCombatHud::BeadCentre(const int32 Bead) const
{
    const float U = Unit();
    if (IsCentred())
    {
        return FVector2D(LocalSize.X * 0.5 + (Bead - 2) * 34.0 * U, LocalSize.Y - 122.0 * U);
    }
    // An arc along the portrait's left edge, the first bead at the bottom.
    const double Angle = FMath::DegreesToRadians(140.0 + 25.0 * Bead);
    return PortraitCentre() + FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * 72.0 * U;
}

FVector2D SCombatHud::UnleashButtonCentre() const
{
    return IsCentred() ? FVector2D(LocalSize.X * 0.5, LocalSize.Y - 160.0 * Unit()) : PortraitCentre() + FVector2D(4.0, -76.0) * Unit();
}

float SCombatHud::WindUpShare(const FCombatant& Foe) const
{
    const int64* Start = WindUpStartMs.Find(Foe.Id);
    return Start && Foe.WindUpEndsMs > *Start
        ? FMath::Clamp(static_cast<float>(NowMs() - *Start) / (Foe.WindUpEndsMs - *Start), 0.0f, 1.0f) : 0.0f;
}

int32 SCombatHud::OnPaint(const FPaintArgs& Args, const FGeometry& Geometry, const FSlateRect& CullingRect,
    FSlateWindowElementList& OutDrawElements, const int32 LayerId, const FWidgetStyle& Style, const bool bParentEnabled) const
{
    Hits.Reset();
    if (!Player() || !Controller.IsValid())
    {
        return LayerId;
    }
    FCombatHudPainter Paint{ Geometry, OutDrawElements, LayerId, Unit(), WorldUnit() };
    PaintWorld(Paint);
    PaintScreenEdge(Paint);
    PaintOwnFrame(Paint);
    PaintTarget(Paint);
    PaintMinimap(Paint);
    PaintMainBar(Paint);
    PaintCord(Paint);
    PaintAboveMainBar(Paint);
    PaintOwnBar(Paint);
    PaintOrbFlights(Paint);
    for (const EWindow Window : OpenWindows)
    {
        Window == EWindow::Abilities ? PaintAbilities(Paint) : PaintSettings(Paint);
    }
    PaintMenu(Paint);
    PaintDrag(Paint);
    return Paint.Layer;
}

// Tint while unleashed, red pulse at low health and the short flash at the start of the unleashing.
void SCombatHud::PaintScreenEdge(FCombatHudPainter& Paint) const
{
    const FCombatant* Self = Player();
    const int64 Now = NowMs();
    const auto Edge = [&](const FLinearColor& Color)
    {
        constexpr int32 Steps = 48;
        TArray<FVector2D> Points = FCombatHudPainter::Ellipse(LocalSize * 0.5, LocalSize.X * 0.42, LocalSize.Y * 0.4, Steps);
        Points.Append(FCombatHudPainter::Ellipse(LocalSize * 0.5, LocalSize.X * 0.75, LocalSize.Y * 0.75, Steps));
        TArray<FLinearColor> Colors;
        TArray<SlateIndex> Indices;
        for (int32 Index = 0; Index < 2 * Steps; ++Index)
        {
            Colors.Add(Index < Steps ? FCombatHudPainter::Fade(Color, 0.0f) : Color);
        }
        for (int32 Step = 0; Step < Steps; ++Step)
        {
            const int32 Next = (Step + 1) % Steps;
            for (const int32 Index : { Step, Next, Next + Steps, Step, Next + Steps, Step + Steps })
            {
                Indices.Add(static_cast<SlateIndex>(Index));
            }
        }
        Paint.Mesh(Points, Colors, Indices);
    };
    if (Self->UnleashState == EUnleashState::Active)
    {
        const float Age = static_cast<float>(Now - (Self->UnleashEndsMs - GetBaseCombatRules().Unleash.DurationMs));
        Edge(Rgb(0x0a3b2b, 0.6f * FMath::Clamp(Age / 1200.0f, 0.0f, 1.0f)));
        // The flash over the whole screen is decoration; the cord and the ring show the start at every level.
        const bool bFlash = ShowEffectLayer(EEffectLayer::Decor, EEffectSource::Own, Controller->Bars.Effects, 0.0, 0);
        if (Age < FlashMs && !bReducedMotion && bFlash)
        {
            const float Share = Age / FlashMs;
            Paint.Box(FVector2D::ZeroVector, LocalSize, FLinearColor(1.0f, 1.0f, 1.0f, 0.7f * (Share < 0.12f ? Share / 0.12f : (1.0f - Share) / 0.88f)));
        }
    }
    if (!Self->IsDefeated() && Self->Health < Self->MaxHealth * LowShare)
    {
        const float Pulse = bReducedMotion ? 1.0f : 0.775f + 0.225f * static_cast<float>(FMath::Cos(Now / 1400.0 * UE_DOUBLE_PI));
        Edge(Rgb(0x96160a, 0.65f * Pulse));
    }
}

void SCombatHud::PaintOwnFrame(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const FCombatant* Self = Player();
    const FCombatRules& Rules = GetBaseCombatRules();
    const int64 Now = NowMs();
    const bool bCentre = IsCentred();
    const FVector2D Portrait = PortraitCentre();
    Paint.Glow(Portrait + FVector2D(bCentre ? 40.0 : 100.0, 0.0) * U, (bCentre ? 170.0 : 240.0) * U, 105.0 * U, Rgb(0x030504, 0.6f));

    const double R = PortraitPx * U;
    Paint.Ball(Portrait, R, Ink, Ink, FVector2D::ZeroVector);
    // A defeat ends the unleashing at once, and its light with it.
    const float Lit = Self->UnleashState == EUnleashState::Active
        ? GetUnleashLight(Self->UnleashEndsMs - Now, Rules.Unleash.DurationMs) : 0.0f;
    const double Seconds = bReducedMotion ? 0.0 : Now / 1000.0;
    const float Breath = bReducedMotion ? 1.0f : 0.8f + 0.2f * static_cast<float>(FMath::Sin(Seconds * UE_DOUBLE_TWO_PI / 3.6));
    const auto Face = [&](const bool bUnleashed, const float Opacity)
    {
        UTextureRenderTarget2D* Picture = Controller->GetPortrait(bUnleashed);
        if (Picture && Opacity > 0.0f)
        {
            FSlateBrush Brush;
            Brush.SetResourceObject(Picture);
            Brush.ImageSize = FVector2D(Picture->SizeX, Picture->SizeY);
            Paint.Picture(Portrait, R + 1.4 * U, Brush, Opacity);
        }
        return Picture != nullptr;
    };
    if (!Face(false, 1.0f))
    {
        PaintNoFace(Paint, Portrait, R);
    }
    Face(true, Lit);
    // Vapour and glow are decoration; the picture and the bright ring show the unleashing at every level.
    if (Lit > 0.0f && ShowEffectLayer(EEffectLayer::Decor, EEffectSource::Own, Controller->Bars.Effects, 0.0, 0))
    {
        PaintVapour(Paint, Portrait, R, Lit, Seconds);
        Paint.Halo(Portrait, R + 1.0 * U, 13.0 * U, 26.0 * U, Rgb(0x3fd6a2, 0.3f * Lit * Breath));
        Paint.Halo(Portrait, R + 1.0 * U, 4.0 * U, 6.0 * U, Rgb(0xbdf2da, 0.28f * Lit * Breath));
    }
    // One fine ring; the dark edge beneath it lifts it from a bright ground.
    Paint.Ring(Portrait, R + 1.0 * U, 3.0 * U, Ink.CopyWithNewOpacity(0.55f - 0.3f * Lit));
    Paint.Ring(Portrait, R + 1.0 * U, 0.6 * U, FMath::Lerp(Gold.CopyWithNewOpacity(0.85f), Rgb(0xe6fff5), Lit));
    const FVector2D Badge = Portrait + FVector2D(0.0, 44.0) * U;
    Paint.Ball(Badge, 12.5 * U, Rgb(0x26332e), Rgb(0x050706), FVector2D(-3.0, -4.0) * U);
    Paint.Ring(Badge, 12.5 * U, 0.6 * U, FMath::Lerp(Gold.CopyWithNewOpacity(0.85f), JadeLight, Lit));
    Paint.Text(Badge, FText::AsNumber(Self->Level), 14.0f, Paper, Centred, true);

    // Name and, in arrangement A, the two bars beside the portrait; B has them above the main bar.
    const FVector2D Info = Portrait + FVector2D(64.0, bCentre ? -24.0 : -63.0) * U;
    const double Width = 206.0 * U;
    const FVector2D Name = Info + FVector2D(0.0, 13.0 * U);
    // In a job suit the frame goes by the alias, with the sign of the job and its level, which only the player sees.
    const TOptional<FShownName> Shown = Controller->GetArena()->GetShownName(Self->Id, Self->Id);
    const bool bSuit = Shown && Shown->Job != ECharacterJob::None;
    if (bSuit)
    {
        PaintJobSign(Paint, Name + FVector2D(8.0 * U, 0.0), Shown->Job, 16.0 * U);
    }
    const double SignWidth = bSuit ? 21.0 * U : 0.0;
    const FVector2D NameSize = Paint.Text(Name + FVector2D(SignWidth, 0.0), Shown ? FText::FromString(Shown->Name) : LOCTEXT("OwnName", "You"), 21.0f, Paper, LeftMiddle);
    // The character's own level stands at the portrait anyway.
    Paint.Text(Name + FVector2D(bCentre ? SignWidth + NameSize.X + 10.0 * U : Width, 2.0 * U),
        bSuit ? FText::Format(LOCTEXT("JobAndLevel", "{0} {1}"), JobName(Shown->Job), Shown->JobLevel.Get(0)) : FText::Format(LOCTEXT("Level", "Level {0}"), Self->Level),
        12.0f, Dim, bCentre ? LeftMiddle : RightMiddle);

    const float Pulse = bReducedMotion ? 1.0f : 0.5f + 0.5f * static_cast<float>(FMath::Sin(Now / 220.0));
    const int32 FocusNow = GetDisplayFocus(*Self, Now);
    const FVital FocusBar{ Focus, static_cast<double>(FocusNow), static_cast<double>(Rules.MaxFocus), Rgb(0xa9c4f0), Rgb(0x4c71b6), Rgb(0x223a72),
        LOCTEXT("FocusLabel", "Focus"), FText::Format(LOCTEXT("CurrentOfMaximum", "{0} / {1}"), FocusNow, Rules.MaxFocus) };
    if (bCentre)
    {
        const FVector2D Size(214.0 * U, 18.0 * U);
        const FVector2D Middle(LocalSize.X * 0.5, BeadCentre(0).Y);
        Paint.Glow(Middle, 380.0 * U, 60.0 * U, Rgb(0x030504, 0.6f));
        PaintVital(Paint, Middle - FVector2D(95.0 * U + Size.X, Size.Y * 0.5), Size, HealthBar(Health, *Self), Pulse);
        PaintVital(Paint, Middle + FVector2D(95.0 * U, -Size.Y * 0.5), Size, FocusBar, Pulse);
    }
    else
    {
        PaintVital(Paint, Info + FVector2D(0.0, 29.0 * U), FVector2D(Width, 19.0 * U), HealthBar(Health, *Self), Pulse);
        PaintVital(Paint, Info + FVector2D(0.0, 53.0 * U), FVector2D(Width, 17.0 * U), FocusBar, Pulse);
    }

    // Only the hint at a full cord; the burning cord alone shows the running unleashing (owner decision 63).
    if (Self->UnleashState == EUnleashState::None && ShownOrbs(*Self) >= Rules.Unleash.MaxOrbs)
    {
        const FVector2D Size(122.0 * U, 21.0 * U);
        const FVector2D At = bCentre ? FVector2D((LocalSize.X - Size.X) * 0.5, LocalSize.Y - 106.0 * U) : Info + FVector2D(0.0, 76.0 * U);
        Paint.Box(At, Size, Ink.CopyWithNewOpacity(0.75f));
        Paint.Frame(At, Size, Jade.CopyWithNewOpacity(0.8f), 1.0f * U);
        Paint.Text(At + Size * 0.5, LOCTEXT("TabUnleash", "Tab: unleash"), 12.0f, Paper, Centred, true);
    }
}

void SCombatHud::PaintCord(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const FCombatant* Self = Player();
    const FUnleashRules& Unleash = GetBaseCombatRules().Unleash;
    const int64 Now = NowMs();
    const double Seconds = bReducedMotion ? 0.0 : Now / 1000.0;
    const bool bCentre = IsCentred();
    const bool bActive = Self->UnleashState == EUnleashState::Active;
    const bool bChannel = Self->UnleashState == EUnleashState::Channel;
    const bool bReady = !bActive && !bChannel && ShownOrbs(*Self) >= Unleash.MaxOrbs;
    const float Build = bChannel ? 1.0f - FMath::Clamp(static_cast<float>(Self->UnleashEndsMs - Now) / Unleash.ChannelMs, 0.0f, 1.0f) : 0.0f;

    // Silk between two knots, with a tassel at the lower end of the arc.
    TArray<FVector2D> Silk;
    if (bCentre)
    {
        Silk = { BeadCentre(0) - FVector2D(26.0 * U, 0.0), BeadCentre(4) + FVector2D(26.0 * U, 0.0) };
    }
    else
    {
        for (int32 Step = 0; Step <= 20; ++Step)
        {
            const double Angle = FMath::DegreesToRadians(128.0 + 124.0 * Step / 20);
            Silk.Add(PortraitCentre() + FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * 72.0 * U);
        }
        for (const double Thread : { -2.0, 0.0, 2.0 })
        {
            Paint.Lines({ Silk[0] + FVector2D(0.0, 4.0 * U), Silk[0] + FVector2D(Thread, 14.0) * U }, Cinnabar, 1.3f * U);
        }
    }
    Paint.Lines(Silk, Ink.CopyWithNewOpacity(0.7f), 5.0f * U);
    Paint.Lines(Silk, Cinnabar, 3.2f * U);
    Paint.Lines(Silk, CinnabarLight.CopyWithNewOpacity(0.7f), 1.0f * U);
    for (const FVector2D& Knot : { Silk[0], Silk.Last() })
    {
        Paint.Ball(Knot, 3.8 * U, CinnabarLight, Rgb(0x7a2013), FVector2D(-1.0, -1.2) * U);
    }

    for (int32 Bead = 0; Bead < Unleash.MaxOrbs; ++Bead)
    {
        const FVector2D Centre = BeadCentre(Bead);
        const double R = BeadPx * U;
        const float Burn = bActive ? GetBeadBurn(Bead, Unleash.MaxOrbs, Self->UnleashEndsMs - Now, Unleash.DurationMs) : 0.0f;
        const float Filled = bActive ? Burn : bChannel || Bead < ShownOrbs(*Self) ? 1.0f : 0.0f;
        const float Flame = bActive ? Burn : bChannel ? 0.3f + 0.5f * Build : 0.0f;
        if (Flame > 0.0f)
        {
            // In the arc the flames lean away from the portrait; in the row they rise straight up.
            const FVector2D Away = (Centre - PortraitCentre()).GetSafeNormal();
            const FVector2D Up = bCentre ? FVector2D(0.0, -1.0) : FVector2D(Away.X * 0.55, -1.0 + Away.Y * 0.15).GetSafeNormal();
            PaintFlame(Paint, Centre - FVector2D(0.0, 3.0 * U), Up, (bCentre ? 62.0 : 40.0) * U, 10.0 * U, Flame, Seconds, Bead);
        }
        // An empty socket is dark with a dashed ring.
        Paint.Ball(Centre, R, Rgb(0x030504), Rgb(0x2d1d17), FVector2D(0.0, R * 0.25));
        Paint.Circle(Centre, R * 0.45, Gold.CopyWithNewOpacity(0.5f * (1.0f - Filled)), 1.0f * U, true);
        if (Filled > 0.0f)
        {
            Paint.Ball(Centre, R, Rgb(0xa8ecd0, Filled), Rgb(0x1d7c5d, Filled), FVector2D(-0.2, -0.25) * R);
            Paint.SoftGlow(Centre + FVector2D(0.15, 0.4) * R, R * 0.75, Rgb(0x9fe9cb, 0.25f * Filled));
        }
        if (bReady || bChannel)
        {
            // A small ember in every bead of a full cord.
            const float Breath = bReducedMotion ? 0.8f : 0.7f + 0.3f * static_cast<float>(FMath::Sin(Seconds * 2.6 + Bead * 0.8));
            Paint.SoftGlow(Centre, R * (2.2 + 0.5 * Breath), Rgb(0x55e0ad, 0.2f * Breath));
            Paint.SoftGlow(Centre + FVector2D(0.0, 0.1) * R, R * 1.1 * Breath, Rgb(0xfff3c4, 0.22f));
        }
        Paint.SoftGlow(Centre + FVector2D(-0.35, -0.42) * R, R * 0.36, FLinearColor(1.0f, 1.0f, 1.0f, 0.9f * Filled));
        if (Burn > 0.0f && ShowEffectLayer(EEffectLayer::Decor, EEffectSource::Own, Controller->Bars.Effects, 0.0, 0))
        {
            Paint.Halo(Centre, R, R * 0.5, R * 1.1, Rgb(0x3fd6a2, 0.25f * Burn));
        }
        Paint.Ring(Centre, R, 0.5 * U, FMath::Lerp(Gold.CopyWithNewOpacity(0.55f), JadeLight, Filled));
    }

    if (bReady)
    {
        // The round button: a click does the same as Tab.
        const FVector2D Centre = UnleashButtonCentre();
        const double R = 18.5 * U;
        const double Wave = bReducedMotion ? 0.0 : FMath::Frac(Seconds / 1.6);
        Paint.Halo(Centre, R * (1.0 + 0.45 * Wave), 5.0 * U, 7.0 * U, Jade.CopyWithNewOpacity(0.45f * static_cast<float>(1.0 - Wave)));
        Paint.Ball(Centre, R, Rgb(0x2f6f59), Rgb(0x050807), FVector2D(-0.2, -0.3) * R);
        Paint.Ring(Centre, R, 0.6 * U, JadeLight);
        PaintFlame(Paint, Centre + FVector2D(0.0, 9.0 * U), FVector2D(0.0, -1.0), 24.0 * U, 6.5 * U, 1.0f, Seconds, 7);
        const FVector2D Key = Centre + FVector2D(24.0, 13.0) * U;
        Paint.Box(Key - FVector2D(14.0, 8.0) * U, FVector2D(28.0, 16.0) * U, Ink);
        Paint.Frame(Key - FVector2D(14.0, 8.0) * U, FVector2D(28.0, 16.0) * U, Paper, 1.0f * U);
        Paint.Text(Key, LOCTEXT("TabKey", "Tab"), 12.0f, Paper, Centred, true);
        Hits.Add({ FBox2D(Centre - FVector2D(R), Centre + FVector2D(R)), EHit::Unleash });
    }
}

void SCombatHud::PaintTarget(FCombatHudPainter& Paint) const
{
    const FCombatant* Foe = Target();
    if (!Foe || Foe->Kind != ECombatantKind::Enemy)
    {
        return;
    }
    const float U = Paint.U;
    const int64 Now = NowMs();
    const bool bSpecial = Foe->Tier != EEncounterTier::Normal;
    const double Width = 390.0 * U;
    const FVector2D At((LocalSize.X - Width) * 0.5, 10.0 * U);
    Paint.Glow(At + FVector2D(Width * 0.5, 34.0 * U), Width * 0.68, 62.0 * U, Rgb(0x030504, 0.6f));
    if (bSpecial)
    {
        // The mark of a special enemy: a four-pointed star.
        const FVector2D Star = At + FVector2D(8.0, 14.0) * U;
        TArray<FVector2D> Points;
        for (int32 Step = 0; Step < 8; ++Step)
        {
            const double Angle = UE_DOUBLE_PI * Step / 4.0;
            Points.Add(Star + FVector2D(FMath::Sin(Angle), -FMath::Cos(Angle)) * (Step % 2 == 0 ? 8.0 : 3.0) * U);
        }
        Paint.Fan(Star, Amber, Points, CinnabarLight);
        Paint.Lines(Points, Gold, 1.0f * U, true);
    }
    Paint.Text(At + FVector2D(bSpecial ? 22.0 : 0.0, 14.0) * U, NameOf(Foe->Family), 22.0f, Paper, LeftMiddle);
    Paint.Text(At + FVector2D(Width, 17.0 * U), FText::Format(LOCTEXT("TierLevel", "{0}, level {1}"), TierName(Foe->Tier), Foe->Level), 12.0f, Dim, RightMiddle);
    const float Pulse = bReducedMotion ? 1.0f : 0.5f + 0.5f * static_cast<float>(FMath::Sin(Now / 220.0));
    PaintVital(Paint, At + FVector2D(0.0, 30.0 * U), FVector2D(Width, 17.0 * U), HealthBar(TargetHealth, *Foe), Pulse);
    if (bSpecial)
    {
        PaintDivider(Paint, At + FVector2D(Width * 0.5, 53.0 * U), Width * 0.5);
    }
    if (!IsAnnounced(*Foe))
    {
        return;
    }

    const FVector2D CastAt = At + FVector2D(0.0, 60.0 * U);
    const FVector2D Size(Width, 24.0 * U);
    const double Filled = Size.X * WindUpShare(*Foe);
    Paint.Box(CastAt, Size, Rgb(0x040605, 0.8f));
    Paint.Box(CastAt, FVector2D(Filled, Size.Y), Rgb(0xb76c08));
    const FLinearColor Stripe = Rgb(0xe09a26);
    for (double X = 8.0 * U; X + 9.0 * U < Filled; X += 18.0 * U)
    {
        Paint.Mesh({ CastAt + FVector2D(X, 0.0), CastAt + FVector2D(X + 9.0 * U, 0.0), CastAt + FVector2D(X + 1.0 * U, Size.Y),
            CastAt + FVector2D(X - 8.0 * U, Size.Y) }, { Stripe, Stripe, Stripe, Stripe }, { 0, 1, 2, 0, 2, 3 });
    }
    Paint.Frame(CastAt, Size, Amber, 2.0f * U);
    Paint.Text(CastAt + FVector2D(8.0 * U, Size.Y * 0.5),
        FText::Format(LOCTEXT("SkillAnnounced", "Skill: {0}"), NameOf(Foe->WindUpSkill)), 12.0f, Paper, LeftMiddle, true);
    FNumberFormattingOptions Tenths;
    Tenths.MinimumFractionalDigits = 1;
    Tenths.MaximumFractionalDigits = 1;
    Paint.Text(CastAt + FVector2D(Size.X - 8.0 * U, Size.Y * 0.5),
        FText::Format(LOCTEXT("SecondsTenths", "{0} s"), FText::AsNumber(FMath::Max<int64>(0, Foe->WindUpEndsMs - Now) / 1000.0, &Tenths)),
        12.0f, Paper, RightMiddle, true);
}

void SCombatHud::PaintWorld(FCombatHudPainter& Paint) const
{
    const float W = Paint.W;
    const FCombatant* Self = Player();
    const FCombatEncounter* Fight = Encounter();
    const FActionBars& Bars = Controller->Bars;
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
                const FName Content = Bars.Get(Bars.KeySlot(Bar, Key));
                const ECombatResult Status = Content == AttackAction ? Fight->GetAttackStatus(Self->Id) : Fight->GetTargetStatus(Self->Id, Content);
                bFar |= !Content.IsNone() && Status == ECombatResult::TargetOutOfRange;
            }
        }
        TArray<FVector2D> Ring;
        for (int32 Step = 0; Step <= 48; ++Step)
        {
            const double Angle = UE_DOUBLE_TWO_PI * Step / 48;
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
                Paint.Lines({ Ring[Index - 1], Ring[Index] }, bFar ? Paper : CinnabarLight, 3.0f * W);
            }
        }
        FVector2D Head;
        if (Project(Base + FVector(0.0, 0.0, 190.0), Head))
        {
            FBox2D Figure(Ring);
            Figure += Head;
            Hits.Add({ Figure, EHit::Target });
            Paint.Text(Head, NameOf(Foe->Family), 20.0f, Paper, FVector2D(0.5, 1.0), false, true);
            if (IsAnnounced(*Foe))
            {
                PaintAttackSign(Paint, *Foe, Head);
            }
        }
    }
    // Over the head of everybody in a job suit, as all others see it: the sign of the job and the alias behind a star.
    const ACombatArenaMode* Arena = Controller->GetArena();
    const auto Nameplate = [&](const int32 Id)
    {
        const TOptional<FShownName> Shown = Arena->GetShownName(Id, 0);
        const FCombatant* Who = Fight->Find(Id);
        FVector2D Head;
        if (Shown && Shown->Job != ECharacterJob::None && Who && !Who->bGone && (!Who->bHidden || Id == Self->Id)
            && Project(FVector(Who->PositionCm.X, Who->PositionCm.Y, 125.0), Head))
        {
            const FVector2D Size = Paint.Text(Head, FText::Format(LOCTEXT("Alias", "*{0}"), FText::FromString(Shown->Name)), 17.0f, Paper, FVector2D(0.5, 1.0), false, true);
            PaintJobSign(Paint, Head - FVector2D(Size.X * 0.5 + 13.0 * W, Size.Y * 0.5), Shown->Job, 15.0 * W);
        }
    };
    for (const FArenaOthers::FOther& Other : Arena->GetOthers())
    {
        Nameplate(Other.PlayerId);
    }
    Nameplate(Self->Id);
    const int64 Now = NowMs();
    for (const FFloatingNumber& Number : Numbers)
    {
        const FCombatant* Hurt = Fight->Find(Number.CombatantId);
        FVector2D At;
        if (Hurt && Number.Offset && (!Number.bOthers || Controller->Bars.bOthersNumbers) && Project(FVector(Hurt->PositionCm.X, Hurt->PositionCm.Y, 0.0) + *Number.Offset, At))
        {
            const float Age = static_cast<float>(Now - Number.StartMs) / 1000.0f;
            Paint.Text(At + FVector2D(40.0 + Number.Jitter, -60.0 * Age) * W, Number.Text, Number.bOthers ? 20.0f : 30.0f,
                Number.Color.CopyWithNewOpacity(FMath::Max(0.0f, 1.0f - Age * Age)), Centred, true, true);
        }
    }
}

void SCombatHud::PaintAttackSign(FCombatHudPainter& Paint, const FCombatant& Foe, const FVector2D Head) const
{
    const float W = Paint.W;
    const float Share = WindUpShare(Foe);
    // Two rows of teeth close.
    const FVector2D Centre = Head - FVector2D(0.0, 130.0 * W);
    const double Gap = 58.0 * (1.0 - Share);
    const double Teeth[] = { 34.0, 17.0, 22.0, 17.0, 34.0 };
    constexpr int32 Count = UE_ARRAY_COUNT(Teeth);
    constexpr double Half = 74.0;
    constexpr double Gum = 14.0;
    for (const double Side : { -1.0, 1.0 })
    {
        // The long outer teeth of both rows meet when the strike lands.
        const auto At = [&](const double X, const double Y) { return Centre + FVector2D(X, Side * (Gap + 34.0 - Y)) * W; };
        TArray<FVector2D> Outline{ At(-Half - 5.0, -Gum), At(Half + 5.0, -Gum) };
        TArray<FVector2D> Points{ Outline[0], Outline[1], At(Half, 0.0), At(-Half, 0.0) };
        TArray<SlateIndex> Indices{ 0, 1, 2, 0, 2, 3 };
        for (int32 Tooth = Count - 1; Tooth >= 0; --Tooth)
        {
            const double Left = -Half + 2.0 * Half * Tooth / Count;
            const double Right = Left + 2.0 * Half / Count;
            for (const FVector2D& Point : { At(Right, 0.0), At((Left + Right) * 0.5, Teeth[Tooth]), At(Left, 0.0) })
            {
                Indices.Add(static_cast<SlateIndex>(Points.Add(Point)));
            }
            Outline.Append({ At(Right, 0.0), At((Left + Right) * 0.5, Teeth[Tooth]) });
        }
        Outline.Add(At(-Half, 0.0));
        TArray<FLinearColor> Colors;
        Colors.Init(Amber, Points.Num());
        // Single segments with round joints; one path would break at the sharp tips.
        for (int32 Index = 0; Index < Outline.Num(); ++Index)
        {
            Paint.Lines({ Outline[Index], Outline[(Index + 1) % Outline.Num()] }, Ink, 8.0f * W);
            Paint.Disc(Outline[Index], 4.0 * W, Ink);
        }
        Paint.Mesh(Points, Colors, Indices);
    }
}

void SCombatHud::PaintSlot(FCombatHudPainter& Paint, FVector2D Position, float Size, const FName Content, const FText& Key, const bool bTransparent) const
{
    const float U = Paint.U;
    const FVector2D KeyAt = FVector2D(4.0, 1.0) * U;
    if (Content.IsNone())
    {
        Paint.Box(Position, FVector2D(Size), Rgb(0x050706, bTransparent ? 0.12f : 0.4f));
        Paint.DashedFrame(Position, FVector2D(Size), Gold.CopyWithNewOpacity(bTransparent ? 0.25f : 0.45f), 1.0f * U);
        Paint.Text(Position + KeyAt, Key, 12.0f, Dim.CopyWithNewOpacity(bTransparent ? 0.5f : 1.0f));
        return;
    }
    const int64 Now = NowMs();
    if (Content == PressedContent && Now - PressedMs < PressedShownMs)
    {
        // The slot sinks under the key or the click.
        const double Sink = 0.05 * Size * FMath::Sin(UE_DOUBLE_PI * (Now - PressedMs) / PressedShownMs);
        Position += FVector2D(Sink);
        Size -= static_cast<float>(2.0 * Sink);
    }
    const bool bRefused = Content == RefusedContent && Now - RefusedMs < RefusedShownMs;
    if (bRefused && !bReducedMotion)
    {
        Position.X += FMath::Sin((Now - RefusedMs) * 0.052) * 0.05 * Size;
    }
    const FSlotView View = ViewOf(Content);
    const bool bFaded = View.bLowFocus || View.bFar || View.bInvalidTarget || View.Count == 0;
    const float Alpha = bTransparent && !View.bGuardCue ? 0.45f : 1.0f;
    const TArray<FVector2D> Shape = FCombatHudPainter::RoundedBox(Position, FVector2D(Size), 5.0 * U);
    Paint.Fan(Position + FVector2D(0.35, 0.28) * Size, FMath::Lerp(Rgb(0x191412), AccentOf(Content), bFaded ? 0.08f : 0.3f).CopyWithNewOpacity(Alpha),
        Shape, Rgb(0x0a0908, Alpha));
    // shortcut: a word instead of an icon; replace with the approved icons once they have a provenance record.
    Paint.Text(Position + FVector2D(0.5, 0.56) * Size, ShortOf(Content), 12.0f, Paper.CopyWithNewOpacity(Alpha * (bFaded ? 0.35f : 1.0f)), Centred, true);
    if (View.CooldownShare > 0.0f)
    {
        // A dark sweep runs clockwise behind a bright edge; only an own cooldown shows its seconds.
        const double From = 360.0 * (1.0 - FMath::Clamp(View.CooldownShare, 0.0f, 1.0f));
        const FVector2D Centre = Position + FVector2D(Size * 0.5);
        const auto OnEdge = [&](const double Degrees)
        {
            const double Angle = FMath::DegreesToRadians(Degrees);
            const FVector2D Direction(FMath::Sin(Angle), -FMath::Cos(Angle));
            return Centre + Direction * (Size * 0.5 / FMath::Max(FMath::Abs(Direction.X), FMath::Abs(Direction.Y)));
        };
        TArray<FVector2D> Sweep{ OnEdge(From) };
        // Steps of 15 degrees pass through every corner.
        for (double Degrees = (FMath::FloorToDouble(From / 15.0) + 1.0) * 15.0; Degrees < 360.0; Degrees += 15.0)
        {
            Sweep.Add(OnEdge(Degrees));
        }
        Sweep.Add(OnEdge(360.0));
        Paint.Fan(Centre, Rgb(0x020303, 0.8f), Sweep, Rgb(0x020303, 0.8f), false);
        Paint.Lines({ Centre, Sweep[0] }, Gold, 1.5f * U);
        if (View.CooldownSeconds > 0)
        {
            Paint.Text(Centre, FText::AsNumber(View.CooldownSeconds), 20.0f, Paper, Centred, true);
        }
    }
    const FVector2D Corner = Position + FVector2D(Size - 10.0 * U, 10.0 * U);
    if (View.bInvalidTarget)
    {
        // The target ring, crossed out.
        const FVector2D Slash = FVector2D(5.0, -5.0) * U;
        Paint.Circle(Corner, 6.0 * U, CinnabarLight, 2.0f * U);
        Paint.Lines({ Corner - Slash, Corner + Slash }, CinnabarLight, 2.0f * U);
    }
    else if (View.bFar)
    {
        // A double arrow: the target is beyond this ability's range.
        for (const double Offset : { -3.0, 3.0 })
        {
            Paint.Lines({ Corner + FVector2D(Offset - 2.5, -5.0) * U, Corner + FVector2D(Offset + 2.5, 0.0) * U, Corner + FVector2D(Offset - 2.5, 5.0) * U },
                CinnabarLight, 2.2f * U);
        }
    }
    else if (View.bLowFocus)
    {
        // A drop, crossed out.
        Paint.Fan(Corner + FVector2D(0.0, 2.0) * U, Indigo, { Corner + FVector2D(0.0, -7.0) * U, Corner + FVector2D(4.0, 0.0) * U, Corner + FVector2D(4.0, 3.5) * U,
            Corner + FVector2D(0.0, 6.5) * U, Corner + FVector2D(-4.0, 3.5) * U, Corner + FVector2D(-4.0, 0.0) * U }, Indigo);
        Paint.Lines({ Corner + FVector2D(-7.0, 7.0) * U, Corner + FVector2D(7.0, -7.0) * U }, Ink, 4.0f * U);
        Paint.Lines({ Corner + FVector2D(-7.0, 7.0) * U, Corner + FVector2D(7.0, -7.0) * U }, Paper, 1.8f * U);
    }
    if (View.Count != INDEX_NONE)
    {
        Paint.Text(Position + FVector2D(Size - 4.0 * U, Size), FText::AsNumber(View.Count), 12.0f, Paper.CopyWithNewOpacity(Alpha), FVector2D(1.0, 1.0), true);
    }
    Paint.Text(Position + KeyAt, Key, 12.0f, Paper.CopyWithNewOpacity(Alpha), FVector2D::ZeroVector, true);
    const FLinearColor Edge = bRefused ? Cinnabar : View.bGuardCue ? Amber : View.bActive ? Jade : Gold.CopyWithNewOpacity(0.45f * Alpha);
    Paint.Lines(Shape, Edge, (bRefused || View.bGuardCue ? 3.0f : View.bActive ? 2.5f : 1.0f) * U, true);
    if (View.bQueued)
    {
        // Dashes around the slot and a triangle in its lower corner: this one starts next.
        Paint.DashedFrame(Position, FVector2D(Size), Paper, 3.0f * U);
        const FVector2D Mark = Position + FVector2D(11.0 * U, Size - 11.0 * U);
        Paint.Disc(Mark, 8.5 * U, Ink);
        Paint.Fan(Mark, Paper, { Mark + FVector2D(-3.5, -5.0) * U, Mark + FVector2D(5.5, 0.0) * U, Mark + FVector2D(-3.5, 5.0) * U }, Paper);
    }
}

// Owner's choice of 2026-12-23: a fine round frame, north always up, one dot per kind in the colours of the reference.
void SCombatHud::PaintMinimap(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const FCombatant* Self = Player();
    const double R = 74.0 * U;
    const FVector2D Centre(LocalSize.X - 98.0 * U, 112.0 * U);
    const double PerCm = R / (MapMetres * 100.0);
    // North is +X of the world and east +Y.
    const auto Place = [&](const FVector2D WorldCm) { return Centre + FVector2D(WorldCm.Y - Self->PositionCm.Y, Self->PositionCm.X - WorldCm.X) * PerCm; };
    Hits.Add({ FBox2D(Centre - FVector2D(R), Centre + FVector2D(R)), EHit::Map });

    // shortcut: bare ground with a line every 10 m and the floor of the arena, 60 m wide, a little lighter; the terrain
    // comes with the map of #26.
    constexpr double HalfFloorCm = 3000.0;
    Paint.Ball(Centre, R, Rgb(0x3b463a), Rgb(0x262f27), FVector2D::ZeroVector);
    const FBox2D Floor(Place(FVector2D(HalfFloorCm, -HalfFloorCm)), Place(FVector2D(-HalfFloorCm, HalfFloorCm)));
    if (Floor.IsInside(Centre))
    {
        TArray<FVector2D> Ground;
        for (const FVector2D& Edge : FCombatHudPainter::Ellipse(Centre, R - U, R - U, 96))
        {
            Ground.Add(Floor.GetClosestPointTo(Edge));
        }
        Paint.Fan(Centre, Rgb(0x6b785e), Ground, Rgb(0x566349));
    }
    const double LineCm = MapMetres > 90.0 ? 5000.0 : 1000.0;
    const int32 Lines = FMath::CeilToInt32(MapMetres * 100.0 / LineCm);
    const FVector2D Nearest(FMath::GridSnap(static_cast<double>(Self->PositionCm.X), LineCm), FMath::GridSnap(static_cast<double>(Self->PositionCm.Y), LineCm));
    for (int32 Line = -Lines; Line <= Lines; ++Line)
    {
        const FVector2D Off = Place(Nearest + FVector2D(Line * LineCm)) - Centre;
        const FVector2D Half(FMath::Sqrt(FMath::Max(0.0, FMath::Square(R) - FMath::Square(Off.Y))), FMath::Sqrt(FMath::Max(0.0, FMath::Square(R) - FMath::Square(Off.X))));
        if (Half.Y > 0.0)
        {
            Paint.Lines({ Centre + FVector2D(Off.X, -Half.Y), Centre + FVector2D(Off.X, Half.Y) }, Paper.CopyWithNewOpacity(0.1f), 1.0f * U);
        }
        if (Half.X > 0.0)
        {
            Paint.Lines({ Centre + FVector2D(-Half.X, Off.Y), Centre + FVector2D(Half.X, Off.Y) }, Paper.CopyWithNewOpacity(0.1f), 1.0f * U);
        }
    }
    Paint.Stops(Centre, { { R * 0.75, Ink.CopyWithNewOpacity(0.0f) }, { R, Ink.CopyWithNewOpacity(0.55f) } });

    // Only what the server gives this player; near the edge a sign vanishes and is not held there.
    for (const FMapSign& Sign : Encounter()->GetMapSigns(Self->Id))
    {
        const FVector2D At = Place(FVector2D(Sign.PositionCm));
        if (FVector2D::Distance(At, Centre) < R * 0.85)
        {
            const FLinearColor Color = Rgb(Sign.Sign == EMapSign::Enemy ? 0xe8372c : Sign.Sign == EMapSign::Unique ? 0xb04df5 : Sign.Sign == EMapSign::Npc ? 0x4b93ff : 0xcbe83a);
            Paint.Ball(At, 4.6 * U, Ink, Ink, FVector2D::ZeroVector);
            Paint.Ball(At, 3.4 * U, FMath::Lerp(Color, FLinearColor::White, 0.35f), Color, FVector2D(-0.8, -0.8) * U);
        }
    }
    // The own arrow turns with the figure and lies above everything.
    const double Yaw = FMath::DegreesToRadians(Controller->GetFacing());
    const FVector2D Ahead(FMath::Sin(Yaw), -FMath::Cos(Yaw));
    const FVector2D Aside(-Ahead.Y, Ahead.X);
    for (const double Size : { 11.5, 9.0 })
    {
        const FLinearColor Color = Size > 10.0 ? Ink : Paper;
        const FVector2D Notch = Centre - Ahead * 0.35 * Size * U;
        for (const double Side : { -1.0, 1.0 })
        {
            Paint.Mesh({ Centre + Ahead * Size * U, Centre + (Aside * Side * 0.72 - Ahead * 0.8) * Size * U, Notch }, { Color, Color, Color }, { 0, 1, 2 });
        }
    }

    Paint.Ring(Centre, R + 1.0 * U, 3.0 * U, Ink.CopyWithNewOpacity(0.6f));
    Paint.Ring(Centre, R + 1.0 * U, 0.6 * U, Gold.CopyWithNewOpacity(0.85f));
    Paint.Text(Centre - FVector2D(0.0, R + 12.0 * U), LOCTEXT("ArenaRegion", "Combat arena"), 15.0f, Paper, Centred);
    // Metres to the east and to the north.
    Paint.Text(Centre + FVector2D(0.0, R + 13.0 * U), FText::Format(LOCTEXT("MapPlace", "X: {0}  Y: {1}"), Self->PositionCm.Y / 100, Self->PositionCm.X / 100), 12.0f, Dim, Centred);
    for (const int32 Step : { 1, -1 })
    {
        const double Angle = FMath::DegreesToRadians(Step > 0 ? 28.0 : 54.0);
        const FVector2D At = Centre + FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * (R + 3.0 * U);
        const bool bLast = MapStep == (Step > 0 ? MapSteps - 1 : 0);
        const FLinearColor Mark = bLast ? Dim.CopyWithNewOpacity(0.5f) : Paper;
        Paint.Ball(At, 9.5 * U, Rgb(0x26332e), Rgb(0x050706), FVector2D(-2.0, -3.0) * U);
        Paint.Ring(At, 9.5 * U, 0.6 * U, Gold.CopyWithNewOpacity(bLast ? 0.4f : 0.85f));
        Paint.Box(At - FVector2D(4.0, 0.8) * U, FVector2D(8.0, 1.6) * U, Mark);
        if (Step > 0)
        {
            Paint.Box(At - FVector2D(0.8, 4.0) * U, FVector2D(1.6, 8.0) * U, Mark);
        }
        Hits.Add({ FBox2D(At - FVector2D(11.0 * U), At + FVector2D(11.0 * U)), EHit::MapZoom, {}, Step });
    }
}

void SCombatHud::PaintMainBar(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const FCombatant* Self = Player();
    const FActionBars& Bars = Controller->Bars;
    const double CentreX = LocalSize.X * 0.5;
    const double Bottom = LocalSize.Y;

    // A soft band that is flush with the edge and fades out to its sides, with one hairline.
    const double Half = 400.0 * U;
    const FVector2D Band(1240.0 * U, 96.0 * U);
    Paint.Field(FVector2D(CentreX - Band.X * 0.5, Bottom - Band.Y), Band, Rgb(0x040605, 0.9f), [](const double X, const double Y)
    {
        return FMath::SmoothStep(0.0, 0.2, FMath::Min(X, 1.0 - X)) * FMath::SmoothStep(0.0, 0.45, Y);
    });
    PaintDivider(Paint, FVector2D(CentreX, Bottom - 81.0 * U), 410.0 * U);

    // Experience in ten segments. They stay empty until a rule says how much a level needs; the sum is what the server granted.
    int32 Experience = 0;
    for (const FExperienceGrant& Grant : Encounter()->GetExperienceGrants())
    {
        Experience += Grant.PlayerId == Self->Id ? Grant.Amount : 0;
    }
    const FVector2D Label = Paint.Text(FVector2D(CentreX + Half, Bottom - 69.0 * U), FText::Format(LOCTEXT("Experience", "Experience +{0}"), Experience),
        12.0f, Dim, RightMiddle);
    const double Segment = (2.0 * Half - Label.X - 12.0 * U) / 10.0;
    for (int32 Index = 0; Index < 10; ++Index)
    {
        const FVector2D At(CentreX - Half + Index * Segment, Bottom - 71.0 * U);
        Paint.Box(At, FVector2D(Segment - 2.5 * U, 4.0 * U), Ink.CopyWithNewOpacity(0.8f));
        Paint.Frame(At, FVector2D(Segment - 2.5 * U, 4.0 * U), Gold.CopyWithNewOpacity(0.35f), 1.0f);
    }
    Paint.Text(FVector2D(CentreX - Half, Bottom - 33.0 * U), FText::Format(LOCTEXT("Level", "Level {0}"), Self->Level), 20.0f, Paper, LeftMiddle);

    const float Size = SlotPx * U;
    const double SlotTop = Bottom - 58.0 * U;
    for (int32 Key = 0; Key < FActionBars::SlotsPerPage; ++Key)
    {
        const FActionSlotRef Slot = Bars.KeySlot(EActionBar::Main, Key);
        const FVector2D Position(CentreX + (-270.0 + Key * (SlotPx + SlotGapPx)) * U, SlotTop);
        PaintSlot(Paint, Position, Size, Bars.Get(Slot), Digit(Key), false);
        Hits.Add({ FBox2D(Position, Position + FVector2D(Size)), EHit::Slot, Slot });
    }

    // The page between its two arrows.
    const FVector2D Page(CentreX + 293.0 * U, SlotTop + Size * 0.5);
    for (const int32 Step : { -1, 1 })
    {
        const FVector2D Button = Page + FVector2D(0.0, Step * 18.0 * U);
        const FVector2D Reach = FVector2D(12.0, 7.5) * U;
        Paint.Frame(Button - Reach, Reach * 2.0, Gold.CopyWithNewOpacity(0.45f), 1.0f * U);
        Paint.Lines({ Button + FVector2D(-4.0, -Step * 2.0) * U, Button + FVector2D(0.0, Step * 2.0) * U, Button + FVector2D(4.0, -Step * 2.0) * U }, Paper, 1.6f * U);
        Hits.Add({ FBox2D(Button - Reach, Button + Reach), EHit::Page, {}, Step });
    }
    Paint.Text(Page, FText::Format(LOCTEXT("PageKey", "F{0}"), Bars.GetPage() + 1), 13.0f, Paper, Centred, true);

    // Abilities (K) and the menu; character, inventory and shop follow with their packages.
    const FVector2D Reach = FVector2D(17.0, 12.5) * U;
    const FVector2D Book(CentreX + 334.0 * U, SlotTop + 12.0 * U);
    for (const double Leaf : { -8.0, 8.0 })
    {
        Paint.Lines({ Book + FVector2D(-4.0, -6.0) * U, Book + FVector2D(Leaf - 4.0, -8.0) * U, Book + FVector2D(Leaf - 4.0, 5.0) * U, Book + FVector2D(-4.0, 7.0) * U },
            Paper, 1.6f * U, true);
    }
    Paint.Text(Book + FVector2D(12.0, 6.0) * U, LOCTEXT("AbilitiesKey", "K"), 12.0f, Gold, Centred, true);
    Hits.Add({ FBox2D(Book - Reach, Book + Reach), EHit::ToggleWindow, {}, static_cast<int32>(EWindow::Abilities) });
    const FVector2D Menu = Book + FVector2D(0.0, 27.0 * U);
    for (const double Line : { -5.0, 0.0, 5.0 })
    {
        Paint.Lines({ Menu + FVector2D(-11.0, Line) * U, Menu + FVector2D(4.0, Line) * U }, Paper, 1.8f * U);
    }
    Hits.Add({ FBox2D(Menu - Reach, Menu + Reach), EHit::Menu });
}

// The own cast or channel, active buffs with seconds and one line for a refused action.
void SCombatHud::PaintAboveMainBar(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    if (Controller->IsAskingOwnHit())
    {
        // Only in the run "Crowd" of the readability test; high enough to leave the bars and the fight free.
        const FVector2D Size(330.0 * U, 34.0 * U);
        const FVector2D At((LocalSize.X - Size.X) * 0.5, LocalSize.Y * 0.68);
        Paint.Box(At, Size, Ink.CopyWithNewOpacity(0.85f));
        Paint.Frame(At, Size, Gold, 1.2f * U);
        Paint.Text(At + Size * 0.5, LOCTEXT("OwnHitQuestion", "Was this hit yours?   Y yes   N no"), 16.0f, Paper, Centred, true);
    }
    const FCombatant* Self = Player();
    const FCombatRules& Rules = GetBaseCombatRules();
    const int64 Now = NowMs();
    const double CentreX = LocalSize.X * 0.5;
    const double Bottom = LocalSize.Y - (IsCentred() ? 190.0 : 95.0) * U;
    const FCombatAbility* Cast = Self->bCasting ? Rules.FindAbility(Self->CastAbility) : nullptr;
    if (Cast || Self->UnleashState == EUnleashState::Channel)
    {
        const int64 Length = Cast ? Cast->CastMs : Rules.Unleash.ChannelMs;
        const int64 Ends = Cast ? Self->CastEndsMs : Self->UnleashEndsMs;
        const double Share = FMath::Clamp(1.0 - static_cast<double>(Ends - Now) / FMath::Max<int64>(1, Length), 0.0, 1.0);
        const FVector2D Size(225.0 * U, 21.0 * U);
        const FVector2D At(CentreX - Size.X * 0.5, Bottom - Size.Y);
        const FLinearColor Light = Cast ? Rgb(0x9c9480) : Rgb(0x3f9e7f);
        const FLinearColor Dark = Cast ? Rgb(0x5d5748) : Rgb(0x1a5a45);
        Paint.Box(At, Size, Rgb(0x040605, 0.8f));
        Paint.Gradient(At, FVector2D(Size.X * Share, Size.Y), { Light, Light, Dark, Dark });
        Paint.Frame(At, Size, Gold.CopyWithNewOpacity(0.5f), 1.0f * U);
        Paint.Text(At + Size * 0.5, Cast ? NameOf(Cast->Id) : LOCTEXT("ChannelName", "Unleashing"), 12.0f, Paper, Centred, true);
    }
    else if (const FName Lost = GetInterruptedCast(); !Lost.IsNone())
    {
        // The bar breaks in the middle, so the end without an effect does not look like a finished cast.
        const FVector2D Size(225.0 * U, 21.0 * U);
        const FVector2D At(CentreX - Size.X * 0.5, Bottom - Size.Y);
        const FVector2D Half(Size.X * 0.5 - 3.0 * U, Size.Y);
        for (const double Side : { 0.0, Size.X - Half.X })
        {
            Paint.Box(At + FVector2D(Side, 0.0), Half, Rgb(0x040605, 0.8f));
            Paint.Frame(At + FVector2D(Side, 0.0), Half, CinnabarLight, 2.0f * U);
        }
        Paint.Text(At + Size * 0.5, FText::Format(LOCTEXT("Interrupted", "{0} interrupted"), NameOf(Lost)), 12.0f, Paper, Centred, true);
    }
    TArray<TPair<FText, int32>> Buffs;
    if (Self->ActiveBuff.IsSet() && Self->ActiveBuff->EndsMs > Now)
    {
        Buffs.Emplace(ShortOf(Self->ActiveBuff->AbilityId), SecondsLeft(Self->ActiveBuff->EndsMs, Now));
    }
    if (Self->RegenBonusEndsMs > Now)
    {
        Buffs.Emplace(ShortOf(TEXT("RegenerationPotion")), SecondsLeft(Self->RegenBonusEndsMs, Now));
    }
    const FVector2D BuffSize(64.0 * U, 22.0 * U);
    for (int32 Index = 0; Index < Buffs.Num(); ++Index)
    {
        const FVector2D At(CentreX + ((Index - Buffs.Num() * 0.5) * 70.0 + 3.0) * U, Bottom - 50.0 * U);
        Paint.Box(At, BuffSize, Ink.CopyWithNewOpacity(0.8f));
        Paint.Frame(At, BuffSize, Jade, 1.2f * U);
        Paint.Text(At + BuffSize * 0.5, FText::Format(LOCTEXT("BuffSeconds", "{0} {1}"), Buffs[Index].Key, Buffs[Index].Value), 12.0f, Paper, Centred, true);
    }
    if (Now < NoticeUntilMs)
    {
        Paint.Text(FVector2D(CentreX, Bottom - 64.0 * U), NoticeText, 16.0f, Paper, Centred, true);
    }
}

void SCombatHud::PaintOwnBar(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const FActionBars& Bars = Controller->Bars;
    const FOwnBarOptions& Options = Bars.Options;
    const FVector2D At = Bars.GetOwnBarPosition(LocalSize, U);
    const FVector2D Size = Bars.GetOwnBarSize(U);
    const double Grip = FActionBars::OwnGripPx * U;

    // The grip: fold and settings in its first row, the rest drags the bar.
    const FVector2D GripSize = Options.bVertical ? FVector2D(Size.X, Grip) : FVector2D(Grip, Size.Y);
    const FVector2D Middle = At + GripSize * 0.5;
    const FLinearColor Line = Gold.CopyWithNewOpacity(0.35f);
    Paint.Box(At, GripSize, Ink.CopyWithNewOpacity(Options.bTransparent ? 0.25f : 0.65f));
    Paint.Frame(At, GripSize, Line, 1.0f * U);
    Hits.Add({ FBox2D(At, At + GripSize), EHit::Grip });
    const FVector2D Half = FVector2D(9.0, 8.5) * U;
    const FVector2D Fold = Middle + FVector2D(-9.5, -10.0) * U;
    const FVector2D Gear = Middle + FVector2D(9.5, -10.0) * U;
    // The arrow points where the bar goes.
    const double Way = (Options.bFolded ? 4.0 : -4.0) * U;
    const FVector2D Tip = Options.bVertical ? FVector2D(0.0, Way) : FVector2D(Way, 0.0);
    const FVector2D Across(Tip.Y, Tip.X);
    Paint.Fan(Fold, Paper, { Fold + Tip, Fold - Tip + Across, Fold - Tip - Across }, Paper);
    Paint.Frame(Fold - Half, Half * 2.0, Line, 1.0f * U);
    Hits.Add({ FBox2D(Fold - Half, Fold + Half), EHit::Fold });
    for (int32 Tooth = 0; Tooth < 8; ++Tooth)
    {
        const double Angle = UE_DOUBLE_PI * Tooth / 4.0;
        const FVector2D Out(FMath::Cos(Angle), FMath::Sin(Angle));
        Paint.Lines({ Gear + Out * 4.0 * U, Gear + Out * 6.5 * U }, Paper, 2.0f * U);
    }
    Paint.Circle(Gear, 3.6 * U, Paper, 1.8f * U);
    Paint.Frame(Gear - Half, Half * 2.0, Line, 1.0f * U);
    Hits.Add({ FBox2D(Gear - Half, Gear + Half), EHit::ToggleWindow, {}, static_cast<int32>(EWindow::Settings) });
    Paint.Text(Middle + FVector2D(0.0, 9.0 * U), LOCTEXT("OwnKeys", "Alt +"), 12.0f, Dim.CopyWithNewOpacity(Options.bLockBar ? 0.5f : 1.0f), Centred);
    if (Options.bFolded)
    {
        return;
    }
    const float Slot = FActionBars::OwnSlotPx * Options.SizePercent / 100.0f * U;
    const double Gap = FActionBars::OwnGapPx * U;
    const int32 PerLine = FActionBars::OwnSlots / (Options.bTwoLines ? 2 : 1);
    for (int32 Key = 0; Key < FActionBars::OwnSlots; ++Key)
    {
        const double Along = Grip + Gap + (Key % PerLine) * (Slot + Gap);
        const double Row = Gap + (Key / PerLine) * (Slot + Gap);
        const FVector2D Position = At + (Options.bVertical ? FVector2D(Row, Along) : FVector2D(Along, Row));
        const FActionSlotRef Ref{ EActionBar::Own, Key };
        PaintSlot(Paint, Position, Slot, Bars.Get(Ref), Digit(Key), Options.bTransparent);
        Hits.Add({ FBox2D(Position, Position + FVector2D(Slot)), EHit::Slot, Ref });
    }
}

void SCombatHud::PaintMenu(FCombatHudPainter& Paint) const
{
    if (!bMenuOpen)
    {
        return;
    }
    const float U = Paint.U;
    const FVector2D Size(170.0 * U, 62.0 * U);
    const FVector2D At(LocalSize.X * 0.5 + 320.0 * U, LocalSize.Y - 92.0 * U - Size.Y);
    Paint.Box(At, Size, Rgb(0x090c0b, 0.92f));
    Paint.Frame(At, Size, Gold.CopyWithNewOpacity(0.4f), 1.0f * U);
    const TPair<FText, EWindow> Rows[] = { { LOCTEXT("HudSettings", "HUD settings"), EWindow::Settings },
        { LOCTEXT("AbilitiesMenu", "Abilities (K)"), EWindow::Abilities } };
    for (int32 Row = 0; Row < UE_ARRAY_COUNT(Rows); ++Row)
    {
        const FVector2D RowAt = At + FVector2D(0.0, (3.0 + 28.0 * Row) * U);
        Paint.Text(RowAt + FVector2D(12.0, 14.0) * U, Rows[Row].Key, 13.0f, Paper, LeftMiddle);
        Hits.Add({ FBox2D(RowAt, RowAt + FVector2D(Size.X, 28.0 * U)), EHit::ToggleWindow, {}, static_cast<int32>(Rows[Row].Value) });
    }
}

FVector2D SCombatHud::PaintWindowFrame(FCombatHudPainter& Paint, const EWindow Window, const FText& Title, const FVector2D SizePx, const FVector2D Default) const
{
    const float U = Paint.U;
    const int32 Index = static_cast<int32>(Window);
    const FVector2D Size = SizePx * U;
    // Always inside the screen and clear of the main bar.
    const FVector2D Room(LocalSize.X - Size.X, LocalSize.Y - 92.0 * U - Size.Y);
    const FVector2D At = FVector2D::Max(FVector2D::Min(WindowPositions[Index].Get(Default), Room), FVector2D::ZeroVector);
    Paint.Gradient(At, Size, { Rgb(0x121816, 0.88f), Rgb(0x121816, 0.88f), Rgb(0x070a09, 0.94f), Rgb(0x070a09, 0.94f) });
    Paint.Frame(At, Size, Gold.CopyWithNewOpacity(0.35f), 1.0f * U);
    for (const FVector2D& Corner : { FVector2D(0.0, 0.0), FVector2D(1.0, 0.0), FVector2D(1.0, 1.0), FVector2D(0.0, 1.0) })
    {
        const FVector2D Point = At + Size * Corner;
        const FVector2D In = (Centred - Corner) * 18.0 * U;
        Paint.Lines({ Point + FVector2D(In.X, 0.0), Point, Point + FVector2D(0.0, In.Y) }, Gold, 1.8f * U);
    }
    Hits.Add({ FBox2D(At, At + Size), EHit::WindowBody, {}, Index });
    Hits.Add({ FBox2D(At, At + FVector2D(Size.X, 34.0 * U)), EHit::WindowTitle, {}, Index });
    Paint.Text(At + FVector2D(15.0, 19.0) * U, Title, 18.0f, Paper, LeftMiddle);
    PaintDivider(Paint, At + FVector2D(Size.X * 0.5, 35.0 * U), Size.X * 0.5 - 12.0 * U);
    const FVector2D Close = At + FVector2D(Size.X - 19.0 * U, 18.0 * U);
    for (const double Side : { -4.5, 4.5 })
    {
        Paint.Lines({ Close + FVector2D(-4.5, -Side) * U, Close + FVector2D(4.5, Side) * U }, Dim, 1.8f * U);
    }
    Hits.Add({ FBox2D(Close - FVector2D(11.0 * U), Close + FVector2D(11.0 * U)), EHit::WindowClose, {}, Index });
    return At + FVector2D(15.0, 46.0) * U;
}

void SCombatHud::PaintAbilities(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const TArray<FName> Content = Controller->GetArena()->GetWindowContent();
    const int32 Rows = FMath::DivideAndRoundUp(Content.Num(), AbilityColumns);
    const FVector2D At = PaintWindowFrame(Paint, EWindow::Abilities, LOCTEXT("AbilityWindow", "Abilities and supplies"),
        FVector2D(350.0, 76.0 + Rows * 46.0), FVector2D(30.0, 202.0) * U);
    const float Size = 40.0f * U;
    for (int32 Index = 0; Index < Content.Num(); ++Index)
    {
        const FVector2D SlotAt = At + FVector2D((Index % AbilityColumns) * 165.0, (Index / AbilityColumns) * 46.0) * U;
        if (Picked == Content[Index])
        {
            Paint.Box(SlotAt - FVector2D(4.0, 3.0) * U, FVector2D(162.0 * U, Size + 6.0 * U), Gold.CopyWithNewOpacity(0.22f));
            Paint.Frame(SlotAt - FVector2D(4.0, 3.0) * U, FVector2D(162.0 * U, Size + 6.0 * U), Gold, 1.5f * U);
        }
        PaintSlot(Paint, SlotAt, Size, Content[Index], FText::GetEmpty(), false);
        Paint.Text(SlotAt + FVector2D(Size + 8.0 * U, Size * 0.5), NameOf(Content[Index]), 12.0f, Paper, LeftMiddle);
        Hits.Add({ FBox2D(SlotAt, SlotAt + FVector2D(160.0 * U, Size)), EHit::WindowItem, {}, 0, Content[Index] });
    }
    // The only words that tell of the keyboard.
    const FText Help = !Picked ? LOCTEXT("PickHelp", "Arrow keys: choose   Del: empty a slot")
        : Picked->IsNone() ? LOCTEXT("PickClear", "Empty which slot? 1 to 0, own bar with Alt")
        : LOCTEXT("PickPlace", "Place it where? 1 to 0, own bar with Alt");
    Paint.Text(At + FVector2D(0.0, Rows * 46.0 + 8.0) * U, Help, 12.0f, Picked ? Paper : Dim, LeftMiddle);
}

void SCombatHud::PaintSettings(FCombatHudPainter& Paint) const
{
    const float U = Paint.U;
    const FActionBars& Bars = Controller->Bars;
    const FOwnBarOptions& Options = Bars.Options;
    constexpr double WidthPx = 370.0;
    // Beside the own bar, on the side with more room.
    const FVector2D BarAt = Bars.GetOwnBarPosition(LocalSize, U);
    const double BarWidth = Bars.GetOwnBarSize(U).X;
    const bool bLeft = BarAt.X + BarWidth * 0.5 > LocalSize.X * 0.5;
    const FVector2D At = PaintWindowFrame(Paint, EWindow::Settings, LOCTEXT("HudSettings", "HUD settings"), FVector2D(WidthPx, 415.0),
        FVector2D(bLeft ? BarAt.X - (WidthPx + 8.0) * U : BarAt.X + BarWidth + 8.0 * U, BarAt.Y));
    const double Width = (WidthPx - 30.0) * U;

    Paint.Text(At, LOCTEXT("HudSize", "Size of HUD and windows"), 13.0f, Dim);
    const int32 Percent = Drag.Kind == EDrag::HudSize ? Drag.HudPercent : Bars.HudPercent;
    const FVector2D Track = At + FVector2D(8.0, 33.0) * U;
    const double Length = 180.0 * U;
    const double Knob = Length * (Percent - FActionBars::MinHudPercent) / (FActionBars::MaxHudPercent - FActionBars::MinHudPercent);
    Paint.Box(Track - FVector2D(0.0, 2.0 * U), FVector2D(Length, 4.0 * U), Paper.CopyWithNewOpacity(0.2f));
    Paint.Box(Track - FVector2D(0.0, 2.0 * U), FVector2D(Knob, 4.0 * U), Jade);
    Paint.Disc(Track + FVector2D(Knob, 0.0), 7.5 * U, JadeLight);
    Paint.Circle(Track + FVector2D(Knob, 0.0), 7.5 * U, JadeDark, 1.5f * U);
    Hits.Add({ FBox2D(Track - FVector2D(0.0, 11.0 * U), Track + FVector2D(Length, 11.0 * U)), EHit::SizeTrack });
    Paint.Text(Track + FVector2D(Length + 54.0 * U, 0.0), FText::Format(LOCTEXT("Percent", "{0} %"), Percent), 14.0f, Paper, RightMiddle, true);
    const FVector2D Reset = At + FVector2D(256.0, 22.0) * U;
    const FVector2D ResetSize(Width - 256.0 * U, 22.0 * U);
    PaintButton(Paint, Reset, ResetSize, LOCTEXT("Reset", "Reset"), false);
    Hits.Add({ FBox2D(Reset, Reset + ResetSize), EHit::SizeReset });

    Paint.Text(At + FVector2D(0.0, 56.0 * U), LOCTEXT("ArrangementTitle", "Arrangement"), 13.0f, Dim);
    const FVector2D Choice((Width - 8.0 * U) * 0.5, 24.0 * U);
    const TPair<FText, EHudArrangement> Choices[] = { { LOCTEXT("ArrangementA", "A classic"), EHudArrangement::Classic },
        { LOCTEXT("ArrangementB", "B centre"), EHudArrangement::Centre } };
    for (int32 Index = 0; Index < UE_ARRAY_COUNT(Choices); ++Index)
    {
        const FVector2D ChoiceAt = At + FVector2D(Index * (Choice.X + 8.0 * U), 76.0 * U);
        PaintButton(Paint, ChoiceAt, Choice, Choices[Index].Key, Bars.Arrangement == Choices[Index].Value);
        Hits.Add({ FBox2D(ChoiceAt, ChoiceAt + Choice), EHit::Arrangement, {}, static_cast<int32>(Choices[Index].Value) });
    }

    Paint.Text(At + FVector2D(0.0, 112.0 * U), LOCTEXT("OwnBarOptions", "Own bar"), 13.0f, Dim);
    const auto OnOff = [](const bool bOn) { return bOn ? LOCTEXT("On", "On") : LOCTEXT("Off", "Off"); };
    // In the order of ToggleOption.
    const TPair<FText, FText> Rows[] = {
        { LOCTEXT("Orientation", "Orientation"), Options.bVertical ? LOCTEXT("Vertical", "Vertical") : LOCTEXT("Horizontal", "Horizontal") },
        { LOCTEXT("Lines", "Lines"), Options.bTwoLines ? LOCTEXT("TwoLines", "Two") : LOCTEXT("OneLine", "One") },
        { LOCTEXT("Transparent", "Transparent"), OnOff(Options.bTransparent) },
        { LOCTEXT("LockSlots", "Lock slots"), OnOff(Options.bLockSlots) },
        { LOCTEXT("LockBar", "Lock bar"), OnOff(Options.bLockBar) },
        { LOCTEXT("OwnBarSize", "Size of the bar"), FText::Format(LOCTEXT("Percent", "{0} %"), Options.SizePercent) },
    };
    for (int32 Row = 0; Row < UE_ARRAY_COUNT(Rows); ++Row)
    {
        const FVector2D RowAt = At + FVector2D((Row % 2) * (Choice.X + 8.0 * U), (132.0 + (Row / 2) * 25.0) * U);
        const FVector2D ButtonSize(70.0 * U, 21.0 * U);
        const FVector2D Button = RowAt + FVector2D(Choice.X - ButtonSize.X, 0.0);
        Paint.Text(RowAt + FVector2D(0.0, ButtonSize.Y * 0.5), Rows[Row].Key, 12.0f, Paper, LeftMiddle);
        PaintButton(Paint, Button, ButtonSize, Rows[Row].Value, false);
        Hits.Add({ FBox2D(Button, Button + ButtonSize), EHit::Option, {}, Row });
    }

    const FVector2D AutoSize(70.0 * U, 21.0 * U);
    const FVector2D Auto = At + FVector2D(Width - AutoSize.X, 217.0 * U);
    Paint.Text(At + FVector2D(0.0, 227.5 * U), LOCTEXT("AutoAttack", "Auto attack"), 13.0f, Dim, LeftMiddle);
    PaintButton(Paint, Auto, AutoSize, OnOff(Bars.bAutoAttack), Bars.bAutoAttack);
    Hits.Add({ FBox2D(Auto, Auto + AutoSize), EHit::Option, {}, 6 });

    // One click goes to the next level; the three follow EEffectSource.
    Paint.Text(At + FVector2D(0.0, 248.0 * U), LOCTEXT("EffectLevels", "Effects"), 13.0f, Dim);
    const FText Sources[] = { LOCTEXT("EffectsOwn", "Own"), LOCTEXT("EffectsGroup", "Group"), LOCTEXT("EffectsOthers", "Others") };
    const FText Levels[] = { LOCTEXT("EffectSignals", "Signals only"), LOCTEXT("EffectStandard", "Standard"), LOCTEXT("EffectUltra", "Ultra") };
    static_assert(UE_ARRAY_COUNT(Levels) == static_cast<int32>(EEffectLevel::Count));
    const FVector2D LevelSize((Width - 16.0 * U) / 3.0, 21.0 * U);
    for (int32 Source = 0; Source < UE_ARRAY_COUNT(Sources); ++Source)
    {
        const FVector2D Button = At + FVector2D(Source * (LevelSize.X + 8.0 * U), 283.0 * U);
        Paint.Text(Button - FVector2D(0.0, 16.0 * U), Sources[Source], 12.0f, Paper);
        PaintButton(Paint, Button, LevelSize, Levels[static_cast<int32>(Bars.Effects.Levels[Source])], false);
        Hits.Add({ FBox2D(Button, Button + LevelSize), EHit::Option, {}, 7 + Source });
    }

    const FVector2D OthersNumbers = At + FVector2D(Width - AutoSize.X, 312.0 * U);
    Paint.Text(At + FVector2D(0.0, 322.5 * U), LOCTEXT("OthersNumbers", "Damage numbers of others"), 13.0f, Dim, LeftMiddle);
    PaintButton(Paint, OthersNumbers, AutoSize, OnOff(Bars.bOthersNumbers), Bars.bOthersNumbers);
    Hits.Add({ FBox2D(OthersNumbers, OthersNumbers + AutoSize), EHit::Option, {}, 10 });

    // It empties and fills both bars, so it asks once.
    const FVector2D SlotsSize(130.0 * U, AutoSize.Y);
    const FVector2D Slots = At + FVector2D(Width - SlotsSize.X, 341.0 * U);
    Paint.Text(At + FVector2D(0.0, 351.5 * U), LOCTEXT("SlotContent", "Content of the slots"), 13.0f, Dim, LeftMiddle);
    PaintButton(Paint, Slots, SlotsSize, Options.bLockSlots ? LOCTEXT("SlotsResetLocked", "Locked") : bSlotsResetAsked ? LOCTEXT("SlotsResetSure", "Really reset?")
        : LOCTEXT("SlotsReset", "First layout"), bSlotsResetAsked);
    Hits.Add({ FBox2D(Slots, Slots + SlotsSize), EHit::SlotsReset });
}

void SCombatHud::PaintOrbFlights(FCombatHudPainter& Paint) const
{
    const int64 Now = NowMs();
    const float W = Paint.W;
    for (const FOrbFlight& Flight : Flights)
    {
        const double Share = FMath::Clamp(static_cast<double>(Now - Flight.StartMs) / FlightMs, 0.0, 1.0);
        FVector2D From;
        if (Share <= 0.0 || !Project(Flight.From, From))
        {
            continue;
        }
        const double Eased = Share * Share * (3.0 - 2.0 * Share);
        const FVector2D At = FMath::Lerp(From, BeadCentre(Flight.Bead), Eased) - FVector2D(0.0, FMath::Sin(Share * UE_DOUBLE_PI) * 170.0 * W);
        Paint.SoftGlow(At, 34.0 * W, Jade.CopyWithNewOpacity(0.9f));
        Paint.Ball(At, 11.0 * W, FLinearColor::White, Rgb(0x2f9a77), FVector2D(-3.0, -4.0) * W);
    }
}

void SCombatHud::PaintDrag(FCombatHudPainter& Paint) const
{
    if (Drag.Kind != EDrag::Slot || !Drag.bActive)
    {
        return;
    }
    if (const FHit* Over = HitAt(Drag.Now); Over && Over->Kind == EHit::Slot)
    {
        Paint.Frame(Over->Rect.Min, Over->Rect.GetSize(), JadeLight, 3.0f * Paint.U);
    }
    const float Size = SlotPx * 1.1f * Paint.U;
    PaintSlot(Paint, Drag.Now - FVector2D(0.5, 0.55) * Size, Size, Drag.Content, FText::GetEmpty(), false);
}

#undef LOCTEXT_NAMESPACE
