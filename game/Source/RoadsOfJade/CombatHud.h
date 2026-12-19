#pragma once

#include "CoreMinimal.h"
#include "ActionBars.h"
#include "CombatRules.h"
#include "Widgets/SLeafWidget.h"

class ACombatArenaController;
struct FCombatHudPainter;

namespace CombatHudText
{
FText EmptySlot();
// The reason of a refused command in words, with the seconds left where a lock blocks it.
FText Refusal(RoadsOfJade::ECombatResult Reason, FName Content, const RoadsOfJade::FCombatant* Player, int64 NowMs);
}

// The combat HUD of docs/design/combat-hud.md in one painted Slate widget. It reads the server's encounter and sends
// IDs through the controller; it predicts nothing the server has not decided. Placeholder art: boxes, lines and text.
class SCombatHud : public SLeafWidget
{
public:
    SLATE_BEGIN_ARGS(SCombatHud) {}
        SLATE_ARGUMENT(ACombatArenaController*, Controller)
    SLATE_END_ARGS()

    void Construct(const FArguments& Args);
    void Notice(const FText& Text, FName ShakeContent);
    void Refused(FName Content, RoadsOfJade::ECombatResult Reason);
    void ToggleAbilityWindow() { bWindowOpen = !bWindowOpen; }
    void ToggleOptions() { bOptionsOpen = !bOptionsOpen; }

    virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(1920.0, 1080.0); }
    virtual void Tick(const FGeometry& Geometry, double CurrentTime, float DeltaTime) override;
    virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& Geometry, const FSlateRect& CullingRect,
        FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& Style, bool bParentEnabled) const override;
    virtual FReply OnMouseButtonDown(const FGeometry& Geometry, const FPointerEvent& Event) override;
    virtual FReply OnMouseMove(const FGeometry& Geometry, const FPointerEvent& Event) override;
    virtual FReply OnMouseButtonUp(const FGeometry& Geometry, const FPointerEvent& Event) override;
    virtual void OnMouseCaptureLost(const FCaptureLostEvent& Event) override;

private:
    enum class EHit : uint8
    {
        Slot,
        Page,
        Grip,
        Fold,
        Gear,
        Option,
        WindowItem,
    };

    struct FHit
    {
        FBox2D Rect;
        EHit Kind;
        RoadsOfJade::FActionSlotRef Slot;
        int32 Value = 0;
        FName Content;
    };

    struct FFloatingNumber
    {
        int32 CombatantId;
        FText Text;
        FLinearColor Color;
        int64 StartMs;
        float Jitter;
    };

    struct FOrbFlight
    {
        FVector From;
        int32 Bead;
        int64 StartMs;
    };

    struct FDrag
    {
        bool bActive = false;
        bool bMoveBar = false;
        bool bFromSlot = false;
        bool bRefused = false;
        RoadsOfJade::FActionSlotRef Source;
        FName Content;
        FVector2D Start = FVector2D::ZeroVector;
        FVector2D Grab = FVector2D::ZeroVector;
        FVector2D Now = FVector2D::ZeroVector;
    };

    struct FSlotView
    {
        float CooldownShare = 0.0f;
        int32 CooldownSeconds = 0;
        bool bLowFocus = false;
        bool bFar = false;
        bool bGuardCue = false;
        bool bActive = false;
        int32 Count = INDEX_NONE;
    };

    float Unit() const;
    int64 NowMs() const;
    const RoadsOfJade::FCombatEncounter* Encounter() const;
    const RoadsOfJade::FCombatant* Player() const;
    const RoadsOfJade::FCombatant* Target() const;
    bool Project(const FVector& World, FVector2D& OutLocal) const;
    FSlotView ViewOf(FName Content) const;
    const FHit* HitAt(FVector2D Local) const;
    void Save() const;
    void ToggleOption(int32 Option);

    void PaintSlot(FCombatHudPainter& Paint, FVector2D Position, float Size, FName Content, const FText& Key,
        bool bTransparent) const;
    void PaintFrames(FCombatHudPainter& Paint) const;
    void PaintWorld(FCombatHudPainter& Paint) const;
    void PaintMainBar(FCombatHudPainter& Paint) const;
    void PaintOwnBar(FCombatHudPainter& Paint) const;
    void PaintWindows(FCombatHudPainter& Paint) const;

    TWeakObjectPtr<ACombatArenaController> Controller;
    bool bWindowOpen = false;
    bool bOptionsOpen = false;
    FText NoticeText;
    int64 NoticeUntilMs = 0;
    FName ShakeContent;
    int64 ShakeStartMs = 0;
    int32 EventCursor = 0;
    // Orbs already shown or on their way, so a new count sends only the missing ones.
    int32 OrbsSeen = 0;
    const RoadsOfJade::FCombatEncounter* SeenEncounter = nullptr;
    TMap<int32, int64> WindUpStartMs;
    TArray<FFloatingNumber> Numbers;
    TArray<FOrbFlight> Flights;
    FDrag Drag;
    bool bPressed = false;
    FVector2D LocalSize = FVector2D(1920.0, 1080.0);
    float ViewScale = 1.0f;
    mutable TArray<FHit> Hits;
};
