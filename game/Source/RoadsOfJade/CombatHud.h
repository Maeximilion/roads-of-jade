#pragma once

#include "CoreMinimal.h"
#include "ActionBars.h"
#include "CombatRules.h"
#include "HudMotion.h"
#include "Widgets/SLeafWidget.h"

class ACombatArenaController;
struct FCombatHudPainter;

namespace RoadsOfJade
{
// Whose number rises over the figure hit or healed by this event.
enum class ECombatNumber : uint8
{
    // Not to be shown: a hidden player is part of it.
    None,
    Own,
    Others,
};
ECombatNumber NumberOf(const FCombatEvent& Event, const FCombatEncounter& Fight, int32 OwnId);
}

// The combat HUD of docs/design/combat-hud.md in one painted Slate widget. It reads the server's encounter and sends
// IDs through the controller; it predicts nothing the server has not decided. Placeholder art: shapes, lines and text.
class SCombatHud : public SLeafWidget
{
public:
    enum class EWindow : uint8
    {
        Abilities,
        Settings,
        Count,
    };

    SLATE_BEGIN_ARGS(SCombatHud) {}
        SLATE_ARGUMENT(ACombatArenaController*, Controller)
    SLATE_END_ARGS()

    void Construct(const FArguments& Args);
    void Notice(const FText& Text, FName RefusedContent);
    void Refused(FName Content, RoadsOfJade::ECombatResult Reason);
    // The slot sinks for a moment under a key or a click.
    void Pressed(FName Content);
    void ToggleWindow(EWindow Window);
    void ToggleMenu() { bMenuOpen = !bMenuOpen; }
    // Owner decisions 65 and 87: only a Unique's heavy attacks are announced, by the HUD and on the ground.
    static bool IsAnnounced(const RoadsOfJade::FCombatant& Foe);
    // Whether the announced attack would hit someone who stays at this point.
    static bool Threatens(const RoadsOfJade::FCombatant& Foe, FIntPoint PointCm);
    // Filling slots by keyboard, while the ability window is open: Step chooses the next entry, one column and one row
    // at a time; the empty choice clears a slot. The next slot key places it.
    void Pick(FIntPoint Step);
    void PickEmpty() { SetPicked(NAME_None); }
    // False when nothing is chosen: then the key uses its slot as always.
    bool PlacePicked(RoadsOfJade::FActionSlotRef Slot);
    // Esc: the menu first, then the choice, then the top-most window; false when nothing was open.
    bool CloseTop();

    virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(1920.0, 1080.0); }
    virtual void Tick(const FGeometry& Geometry, double CurrentTime, float DeltaTime) override;
    virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& Geometry, const FSlateRect& CullingRect,
        FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& Style, bool bParentEnabled) const override;
    virtual FReply OnMouseButtonDown(const FGeometry& Geometry, const FPointerEvent& Event) override;
    virtual FReply OnMouseMove(const FGeometry& Geometry, const FPointerEvent& Event) override;
    virtual FReply OnMouseButtonUp(const FGeometry& Geometry, const FPointerEvent& Event) override;
    virtual FReply OnMouseWheel(const FGeometry& Geometry, const FPointerEvent& Event) override;
    virtual void OnMouseCaptureLost(const FCaptureLostEvent& Event) override;

    // What a slot shows about its content.
    struct FSlotView
    {
        float CooldownShare = 0.0f;
        int32 CooldownSeconds = 0;
        bool bLowFocus = false;
        bool bFar = false;
        // The selected target cannot be struck: defeated, gone, out of sight or not hostile.
        bool bInvalidTarget = false;
        bool bGuardCue = false;
        bool bActive = false;
        // Starts next.
        bool bQueued = false;
        int32 Count = INDEX_NONE;
    };
    FSlotView ViewOf(FName Content) const;
    double GetMapMetres() const { return MapMetres; }
    // The cast whose interruption is on screen, none if there is none.
    FName GetInterruptedCast() const;
    // Damage and healing numbers on screen; one that still waits for its blade does not count.
    int32 CountNumbers() const { return Numbers.FilterByPredicate([](const FFloatingNumber& Number) { return Number.Offset.IsSet(); }).Num(); }

private:
    static constexpr int32 AbilityColumns = 2;

    enum class EHit : uint8
    {
        Slot,
        // Value is the step, -1 or 1.
        Page,
        Unleash,
        Grip,
        Fold,
        // Value is the window.
        ToggleWindow,
        Menu,
        WindowBody,
        WindowTitle,
        WindowClose,
        WindowItem,
        SizeTrack,
        SizeReset,
        SlotsReset,
        // Value is the EHudArrangement.
        Arrangement,
        // Value is the row of ToggleOption.
        Option,
        // The minimap; a click on it does nothing and does not reach the world.
        Map,
        // Value is the step, -1 or 1.
        MapZoom,
        // The targeted enemy in the world, beneath everything else.
        Target,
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
        bool bOthers;
        int32 SourceId = 0;
        bool bWeapon = false;
        // From the combatant's place, where the hit met the body; unset until the number begins, with the blade.
        TOptional<FVector> Offset;
    };

    static constexpr int64 FlightMs = 750;

    struct FOrbFlight
    {
        FVector From;
        int32 Bead;
        int64 StartMs;
    };

    enum class EDrag : uint8
    {
        None,
        Slot,
        OwnBar,
        Window,
        HudSize,
    };

    struct FDrag
    {
        EDrag Kind = EDrag::None;
        // A slot drag starts after six pixels; before that it is a click.
        bool bActive = false;
        bool bFromSlot = false;
        bool bRefused = false;
        RoadsOfJade::FActionSlotRef Source;
        FName Content;
        FVector2D Start = FVector2D::ZeroVector;
        FVector2D Grab = FVector2D::ZeroVector;
        FVector2D Now = FVector2D::ZeroVector;
        int32 Window = 0;
        // The size applies on release; a track that grows under the mouse could not be aimed at.
        FBox2D Track = FBox2D(ForceInit);
        int32 HudPercent = 100;
    };

    // Pixels of the template per local unit, with and without the player's HUD size.
    float Unit() const;
    float WorldUnit() const;
    bool IsCentred() const;
    int64 NowMs() const;
    const RoadsOfJade::FCombatEncounter* Encounter() const;
    const RoadsOfJade::FCombatant* Player() const;
    const RoadsOfJade::FCombatant* Target() const;
    bool Project(const FVector& World, FVector2D& OutLocal) const;
    const FHit* HitAt(FVector2D Local) const;
    void Save() const;
    void ToggleOption(int32 Option);
    void SetPicked(FName Content);
    void NoticeSlotsLocked();
    void Click(const FHit& Hit);
    void DragTo(FVector2D Local);
    static int32 GetDisplayFocus(const RoadsOfJade::FCombatant& Self, int64 Now);

    FVector2D PortraitCentre() const;
    FVector2D BeadCentre(int32 Bead) const;
    FVector2D UnleashButtonCentre() const;
    // How far the announced attack has come, 0 to 1.
    float WindUpShare(const RoadsOfJade::FCombatant& Foe) const;
    // Orbs that have arrived at the cord.
    int32 ShownOrbs(const RoadsOfJade::FCombatant& Self) const;

    void PaintSlot(FCombatHudPainter& Paint, FVector2D Position, float Size, FName Content, const FText& Key,
        bool bTransparent) const;
    void PaintScreenEdge(FCombatHudPainter& Paint) const;
    void PaintOwnFrame(FCombatHudPainter& Paint) const;
    void PaintCord(FCombatHudPainter& Paint) const;
    void PaintTarget(FCombatHudPainter& Paint) const;
    void PaintMinimap(FCombatHudPainter& Paint) const;
    void PaintWorld(FCombatHudPainter& Paint) const;
    void PaintAttackSign(FCombatHudPainter& Paint, const RoadsOfJade::FCombatant& Foe, FVector2D Head) const;
    void PaintMainBar(FCombatHudPainter& Paint) const;
    void PaintAboveMainBar(FCombatHudPainter& Paint) const;
    void PaintOwnBar(FCombatHudPainter& Paint) const;
    void PaintMenu(FCombatHudPainter& Paint) const;
    // Draws the frame of a window and returns the top left corner of its content.
    FVector2D PaintWindowFrame(FCombatHudPainter& Paint, EWindow Window, const FText& Title, FVector2D SizePx, FVector2D Default) const;
    void PaintAbilities(FCombatHudPainter& Paint) const;
    void PaintSettings(FCombatHudPainter& Paint) const;
    void PaintOrbFlights(FCombatHudPainter& Paint) const;
    void PaintDrag(FCombatHudPainter& Paint) const;

    TWeakObjectPtr<ACombatArenaController> Controller;
    // The system setting for reduced motion: no flash and no pulsing.
    bool bReducedMotion = false;
    bool bMenuOpen = false;
    // Metres from the middle of the minimap to its edge: the reference's eleven steps, the middle one at first. The
    // shown value glides there.
    static double MapRadius(const int32 Step) { return 10080.0 / (64.0 + 19.2 * Step); }
    static constexpr int32 MapSteps = 11;
    int32 MapStep = MapSteps / 2;
    double MapMetres = MapRadius(MapSteps / 2);
    // Open windows, the top-most last.
    TArray<EWindow> OpenWindows;
    // The entry of the ability window chosen by keyboard, None to clear a slot.
    TOptional<FName> Picked;
    // Unset until the player moves the window by its title.
    TOptional<FVector2D> WindowPositions[static_cast<int32>(EWindow::Count)];
    FText NoticeText;
    int64 NoticeUntilMs = 0;
    FName RefusedContent;
    int64 RefusedMs = 0;
    FName PressedContent;
    int64 PressedMs = 0;
    // The player's cast that ended without its effect.
    FName InterruptedCast;
    int64 InterruptedMs = 0;
    // The first click on the reset of the slots asks, the second one does it.
    bool bSlotsResetAsked = false;
    int32 EventCursor = 0;
    // Orbs already shown or on their way, so a new count sends only the missing ones.
    int32 OrbsSeen = 0;
    const RoadsOfJade::FCombatEncounter* SeenEncounter = nullptr;
    TMap<int32, int64> WindUpStartMs;
    TArray<FFloatingNumber> Numbers;
    TArray<FOrbFlight> Flights;
    RoadsOfJade::FSlidingBar Health;
    RoadsOfJade::FSlidingBar Focus;
    RoadsOfJade::FSlidingBar TargetHealth;
    FDrag Drag;
    FVector2D LocalSize = FVector2D(1920.0, 1080.0);
    float ViewScale = 1.0f;
    mutable TArray<FHit> Hits;
};
