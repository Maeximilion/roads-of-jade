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

    void Mesh(const TArray<FVector2D>& Points, const TArray<FLinearColor>& Colors, const TArray<SlateIndex>& Indices)
    {
        TArray<FSlateVertex> Vertices;
        Vertices.Reserve(Points.Num());
        for (int32 Index = 0; Index < Points.Num(); ++Index)
        {
            Vertices.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(Geometry.GetAccumulatedRenderTransform(),
                FVector2f(Points[Index]), FVector2f::ZeroVector, Colors[Index].ToFColorSRGB()));
        }
        FSlateDrawElement::MakeCustomVerts(Out, ++Layer, Resource, Vertices, Indices, nullptr, 0, 0);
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
    void Picture(const FVector2D Centre, const double Radius, const FSlateBrush& Brush)
    {
        const TArray<FVector2D> Edge = Ellipse(FVector2D(0.5), 0.5, 0.5, 48);
        TArray<FSlateVertex> Vertices;
        TArray<SlateIndex> Indices;
        const auto Add = [&](const FVector2D Place)
        {
            Vertices.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(Geometry.GetAccumulatedRenderTransform(),
                FVector2f(Centre + (Place * 2.0 - FVector2D(1.0)) * Radius), FVector2f(Place), FColor::White));
        };
        Add(FVector2D(0.5));
        for (int32 Index = 0; Index < Edge.Num(); ++Index)
        {
            Add(Edge[Index]);
            Indices.Append({ 0, static_cast<SlateIndex>(Index + 1), static_cast<SlateIndex>((Index + 1) % Edge.Num() + 1) });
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
