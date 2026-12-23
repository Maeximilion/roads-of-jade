#pragma once

#include "CoreMinimal.h"
#include "Fonts/FontMeasure.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"

// Immediate drawing in a widget's local space without assets: filled shapes with colour gradients, lines and text.
// shortcut: every call gets its own layer so later calls draw on top; batch them when the HUD's cost is measured.
struct FCombatHudPainter
{
    const FGeometry& Geometry;
    FSlateWindowElementList& Out;
    int32 Layer;
    // Template pixels per local unit at the player's HUD size, and for signs in the world without it.
    float U;
    float W;
    const FSlateBrush* White = FCoreStyle::Get().GetBrush("WhiteBrush");
    FSlateResourceHandle Resource = FSlateApplication::Get().GetRenderer()->GetResourceHandle(*White);

    static FLinearColor Fade(const FLinearColor& Color, const float Share)
    {
        return Color.CopyWithNewOpacity(Color.A * Share);
    }

    // Light adds to what is beneath it instead of covering it.
    void Mesh(const TArray<FVector2D>& Points, const TArray<FLinearColor>& Colors, const TArray<SlateIndex>& Indices, const bool bLight = false)
    {
        TArray<FSlateVertex> Vertices;
        Vertices.Reserve(Points.Num());
        for (int32 Index = 0; Index < Points.Num(); ++Index)
        {
            Vertices.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(Geometry.GetAccumulatedRenderTransform(),
                FVector2f(Points[Index]), FVector2f::ZeroVector, (bLight ? Fade(Colors[Index] * Colors[Index].A, 0.0f) : Colors[Index]).ToFColorSRGB()));
        }
        FSlateDrawElement::MakeCustomVerts(Out, ++Layer, Resource, Vertices, Indices, nullptr, 0, 0, bLight ? ESlateDrawEffect::PreMultipliedAlpha : ESlateDrawEffect::None);
    }

    // Colours from the inside out, blended from one radius to the next.
    struct FStop
    {
        double Radius;
        FLinearColor Color;
    };
    // Core moves the innermost stop, for the highlight of a ball.
    void Stops(const FVector2D Centre, const TArray<FStop>& Of, const FVector2D Core = FVector2D::ZeroVector, const bool bLight = false)
    {
        // A spark needs fewer corners than the portrait.
        const int32 Steps = FMath::Clamp(FMath::CeilToInt32(Of.Last().Radius * 2.0), 12, 64);
        TArray<FVector2D> Points;
        TArray<FLinearColor> Colors;
        TArray<SlateIndex> Indices;
        Points.Reserve(Of.Num() * Steps);
        Colors.Reserve(Of.Num() * Steps);
        Indices.Reserve(Of.Num() * Steps * 6);
        for (int32 Stop = 0; Stop < Of.Num(); ++Stop)
        {
            Points.Append(Ellipse(Stop == 0 ? Centre + Core : Centre, Of[Stop].Radius, Of[Stop].Radius, Steps));
            for (int32 Step = 0; Step < Steps; ++Step)
            {
                Colors.Add(Of[Stop].Color);
                if (Stop > 0)
                {
                    const int32 Next = (Step + 1) % Steps;
                    for (const int32 Index : { Step - Steps, Next - Steps, Next, Step - Steps, Next, Step })
                    {
                        Indices.Add(static_cast<SlateIndex>(Stop * Steps + Index));
                    }
                }
            }
        }
        Mesh(Points, Colors, Indices, bLight);
    }

    // How far an edge fades so that it looks smooth and not cut.
    double Feather() const { return FMath::Max(0.8 * U, 1.0 / Geometry.Scale); }

    void Ring(const FVector2D Centre, const double Radius, const double Width, const FLinearColor& Color)
    {
        const double Half = 0.5 * Width;
        Stops(Centre, { { Radius - Half - Feather(), Fade(Color, 0.0f) }, { Radius - Half, Color }, { Radius + Half, Color }, { Radius + Half + Feather(), Fade(Color, 0.0f) } });
    }

    // Light around a ring that dies away inwards and outwards.
    void Halo(const FVector2D Centre, const double Radius, const double Inwards, const double Outwards, const FLinearColor& Color)
    {
        TArray<FStop> Of;
        for (int32 Step = -5; Step <= 8; ++Step)
        {
            const double Share = Step < 0 ? Step / 5.0 : Step / 8.0;
            const double Strength = FMath::Square(1.0 - FMath::Abs(Share)) * (1.0 - 0.6 * FMath::Abs(Share));
            Of.Add({ Radius + Share * (Step < 0 ? Inwards : Outwards), Fade(Color, static_cast<float>(Strength)) });
        }
        Stops(Centre, Of, FVector2D::ZeroVector, true);
    }

    // Light from a point: strong in the middle and long in dying away.
    void SoftGlow(const FVector2D Centre, const double Radius, const FLinearColor& Color)
    {
        if (Color.A <= 0.0f)
        {
            return;
        }
        TArray<FStop> Of;
        const int32 Rings = Radius < 8.0 * U ? 3 : 8;
        for (int32 Step = 0; Step <= Rings; ++Step)
        {
            const double Share = static_cast<double>(Step) / Rings;
            Of.Add({ Radius * Share, Fade(Color, static_cast<float>(FMath::Square(1.0 - Share) * (1.0 - 0.4 * Share))) });
        }
        Stops(Centre, Of, FVector2D::ZeroVector, true);
    }

    // A round body with its highlight at Core and a smooth edge.
    void Ball(const FVector2D Centre, const double Radius, const FLinearColor& Inner, const FLinearColor& Outer, const FVector2D Core)
    {
        Stops(Centre, { { 0.0, Inner }, { Radius * 0.6, FMath::Lerp(Inner, Outer, 0.5f) }, { Radius, Outer }, { Radius + Feather(), Fade(Outer, 0.0f) } }, Core);
    }

    // A band along a path that is soft across. Along runs from 0 to 1; Of gives the middle, half the width and the colour.
    struct FRibbonPoint
    {
        FVector2D Middle;
        FVector2D Half;
        FLinearColor Color;
    };
    void Ribbon(const int32 Steps, TFunctionRef<FRibbonPoint(double)> Of, const bool bLight = false)
    {
        constexpr float Across[] = { 0.0f, 0.3f, 0.8f, 1.0f, 0.8f, 0.3f, 0.0f };
        constexpr int32 Columns = UE_ARRAY_COUNT(Across);
        TArray<FVector2D> Points;
        TArray<FLinearColor> Colors;
        TArray<SlateIndex> Indices;
        for (int32 Step = 0; Step <= Steps; ++Step)
        {
            const FRibbonPoint Point = Of(static_cast<double>(Step) / Steps);
            for (int32 Column = 0; Column < Columns; ++Column)
            {
                const int32 Index = Points.Add(Point.Middle + Point.Half * (2.0 * Column / (Columns - 1) - 1.0));
                Colors.Add(Fade(Point.Color, Across[Column]));
                if (Step > 0 && Column > 0)
                {
                    for (const int32 Corner : { Index - Columns - 1, Index - Columns, Index, Index - Columns - 1, Index, Index - 1 })
                    {
                        Indices.Add(static_cast<SlateIndex>(Corner));
                    }
                }
            }
        }
        Mesh(Points, Colors, Indices, bLight);
    }

    // A filled shape from a centre to its edge; the edge must be visible from the centre.
    void Fan(const FVector2D Centre, const FLinearColor& Inner, const TArray<FVector2D>& Edge, const FLinearColor& Outer, const bool bClosed = true)
    {
        TArray<FVector2D> Points{ Centre };
        Points.Append(Edge);
        TArray<FLinearColor> Colors;
        Colors.Init(Outer, Points.Num());
        Colors[0] = Inner;
        TArray<SlateIndex> Indices;
        for (int32 Index = 1; Index < Points.Num() - (bClosed ? 0 : 1); ++Index)
        {
            Indices.Append({ 0, static_cast<SlateIndex>(Index), static_cast<SlateIndex>(Index + 1 < Points.Num() ? Index + 1 : 1) });
        }
        Mesh(Points, Colors, Indices);
    }

    static TArray<FVector2D> Ellipse(const FVector2D Centre, const double RadiusX, const double RadiusY, const int32 Steps = 32)
    {
        TArray<FVector2D> Points;
        for (int32 Step = 0; Step < Steps; ++Step)
        {
            const double Angle = UE_DOUBLE_TWO_PI * Step / Steps;
            Points.Add(Centre + FVector2D(FMath::Cos(Angle) * RadiusX, FMath::Sin(Angle) * RadiusY));
        }
        return Points;
    }

    static TArray<FVector2D> RoundedBox(const FVector2D Position, const FVector2D Size, const double Radius)
    {
        TArray<FVector2D> Points;
        for (int32 Step = 0; Step < 20; ++Step)
        {
            // Five points per corner, starting at the lower right one.
            const int32 Corner = Step / 5;
            const double Angle = UE_DOUBLE_HALF_PI * (Corner + (Step % 5) / 4.0);
            const FVector2D Pivot(Corner == 0 || Corner == 3 ? Size.X - Radius : Radius, Corner < 2 ? Size.Y - Radius : Radius);
            Points.Add(Position + Pivot + FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * Radius);
        }
        return Points;
    }

    void Disc(const FVector2D Centre, const double Radius, const FLinearColor& Color)
    {
        Fan(Centre, Color, Ellipse(Centre, Radius, Radius), Color);
    }

    // A square picture cut to a disc.
    void Picture(const FVector2D Centre, const double Radius, const FSlateBrush& Brush, const float Opacity = 1.0f)
    {
        constexpr int32 Steps = 64;
        TArray<FSlateVertex> Vertices;
        TArray<SlateIndex> Indices;
        const auto Add = [&](const FVector2D Place, const float Share)
        {
            Vertices.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(Geometry.GetAccumulatedRenderTransform(),
                FVector2f(Centre + (Place * 2.0 - FVector2D(1.0)) * Radius), FVector2f(Place), FColor(255, 255, 255, static_cast<uint8>(FMath::RoundToInt32(255.0f * Opacity * Share)))));
        };
        Add(FVector2D(0.5), 1.0f);
        // The last pixel fades, so the edge is as smooth as the ring around it.
        for (const double Reach : { 0.5 * (1.0 - Feather() / Radius), 0.5 })
        {
            for (const FVector2D& Place : Ellipse(FVector2D(0.5), Reach, Reach, Steps))
            {
                Add(Place, Reach < 0.5 ? 1.0f : 0.0f);
            }
        }
        for (int32 Step = 0; Step < Steps; ++Step)
        {
            const int32 Next = (Step + 1) % Steps;
            for (const int32 Index : { 0, 1 + Step, 1 + Next, 1 + Step, 1 + Steps + Step, 1 + Steps + Next, 1 + Step, 1 + Steps + Next, 1 + Next })
            {
                Indices.Add(static_cast<SlateIndex>(Index));
            }
        }
        FSlateDrawElement::MakeCustomVerts(Out, ++Layer, FSlateApplication::Get().GetRenderer()->GetResourceHandle(Brush), Vertices, Indices, nullptr, 0, 0);
    }

    // Soft light or shade that fades out to its edge.
    void Glow(const FVector2D Centre, const double RadiusX, const double RadiusY, const FLinearColor& Color)
    {
        Fan(Centre, Color, Ellipse(Centre, RadiusX, RadiusY), Fade(Color, 0.0f));
    }

    void Box(const FVector2D Position, const FVector2D Size, const FLinearColor& Color)
    {
        FSlateDrawElement::MakeBox(Out, ++Layer, Geometry.ToPaintGeometry(FVector2f(Size), FSlateLayoutTransform(FVector2f(Position))),
            White, ESlateDrawEffect::None, Color);
    }

    // Colours of the corners: top left, top right, bottom right, bottom left.
    void Gradient(const FVector2D Position, const FVector2D Size, const TArray<FLinearColor>& Corners)
    {
        Mesh({ Position, Position + FVector2D(Size.X, 0.0), Position + Size, Position + FVector2D(0.0, Size.Y) }, Corners, { 0, 1, 2, 0, 2, 3 });
    }

    // A field whose opacity is given for every place in it, X and Y from 0 to 1.
    void Field(const FVector2D Position, const FVector2D Size, const FLinearColor& Color, TFunctionRef<double(double, double)> Share)
    {
        constexpr int32 Columns = 24;
        constexpr int32 Rows = 8;
        TArray<FVector2D> Points;
        TArray<FLinearColor> Colors;
        TArray<SlateIndex> Indices;
        for (int32 Row = 0; Row <= Rows; ++Row)
        {
            for (int32 Column = 0; Column <= Columns; ++Column)
            {
                const FVector2D Place(static_cast<double>(Column) / Columns, static_cast<double>(Row) / Rows);
                const int32 Index = Points.Add(Position + Size * Place);
                Colors.Add(Fade(Color, static_cast<float>(Share(Place.X, Place.Y))));
                if (Row > 0 && Column > 0)
                {
                    const int32 Above = Index - Columns - 1;
                    for (const int32 Corner : { Above - 1, Above, Index, Above - 1, Index, Index - 1 })
                    {
                        Indices.Add(static_cast<SlateIndex>(Corner));
                    }
                }
            }
        }
        Mesh(Points, Colors, Indices);
    }

    void Lines(const TArray<FVector2D>& Points, const FLinearColor& Color, const float Thickness, const bool bClosed = false)
    {
        TArray<FVector2f> Path;
        for (int32 Index = bClosed ? 1 : 0; Index < Points.Num(); ++Index)
        {
            Path.Add(FVector2f(Points[Index]));
        }
        if (bClosed)
        {
            // Start and end meet in the middle of the first side, so every corner is joined and nothing overlaps.
            const FVector2f Seam((Points[0] + Points[1]) * 0.5);
            Path.Insert(Seam, 0);
            Path.Append({ FVector2f(Points[0]), Seam });
        }
        FSlateDrawElement::MakeLines(Out, ++Layer, Geometry.ToPaintGeometry(), MoveTemp(Path), ESlateDrawEffect::None, Color, true, Thickness);
    }

    void Circle(const FVector2D Centre, const double Radius, const FLinearColor& Color, const float Thickness, const bool bDashed = false)
    {
        const TArray<FVector2D> Points = Ellipse(Centre, Radius, Radius);
        if (!bDashed)
        {
            Lines(Points, Color, Thickness, true);
            return;
        }
        for (int32 Index = 0; Index < Points.Num(); Index += 4)
        {
            Lines({ Points[Index], Points[Index + 1], Points[Index + 2] }, Color, Thickness);
        }
    }

    void Frame(const FVector2D Position, const FVector2D Size, const FLinearColor& Color, const float Thickness)
    {
        Lines({ Position, Position + FVector2D(Size.X, 0.0), Position + Size, Position + FVector2D(0.0, Size.Y) }, Color, Thickness, true);
    }

    void DashedFrame(const FVector2D Position, const FVector2D Size, const FLinearColor& Color, const float Thickness)
    {
        const FVector2D Corners[] = { Position, Position + FVector2D(Size.X, 0.0), Position + Size, Position + FVector2D(0.0, Size.Y) };
        for (int32 Side = 0; Side < 4; ++Side)
        {
            const FVector2D From = Corners[Side];
            const FVector2D To = Corners[(Side + 1) % 4];
            const int32 Dashes = FMath::Max(2, FMath::RoundToInt32(FVector2D::Distance(From, To) / (6.0 * U)));
            for (int32 Dash = 0; Dash < Dashes; ++Dash)
            {
                Lines({ FMath::Lerp(From, To, (Dash + 0.25) / Dashes), FMath::Lerp(From, To, (Dash + 0.75) / Dashes) }, Color, Thickness);
            }
        }
    }

    // Px is the height of the type in template pixels; at 100% nothing is smaller than 12.
    FVector2D Text(const FVector2D Anchor, const FText& Text, const float Px, const FLinearColor& Color, const FVector2D Align = FVector2D::ZeroVector,
        const bool bBold = false, const bool bInWorld = false)
    {
        ensureMsgf(Px >= 12.0f, TEXT("HUD text below 12 pixels"));
        // Slate measures type in points at 96 dots per inch.
        const FSlateFontInfo Font = FCoreStyle::GetDefaultFontStyle(bBold ? "Bold" : "Regular", Px * 0.75f * (bInWorld ? W : U),
            FFontOutlineSettings(1, FLinearColor(0.0f, 0.0f, 0.0f, 0.75f * Color.A)));
        const FVector2D Size = FSlateApplication::Get().GetRenderer()->GetFontMeasureService()->Measure(Text, Font);
        FSlateDrawElement::MakeText(Out, ++Layer, Geometry.ToPaintGeometry(FVector2f(Size), FSlateLayoutTransform(FVector2f(Anchor - Size * Align))),
            Text, Font, ESlateDrawEffect::None, Color);
        return Size;
    }
};
