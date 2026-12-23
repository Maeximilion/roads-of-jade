#pragma once

#include "CombatRules.h"
#include "Containers/Set.h"
#include "Containers/UnrealString.h"
#include "EffectLevels.h"
#include "Math/Vector2D.h"
#include "UObject/NameTypes.h"

namespace RoadsOfJade
{
enum class EActionBar : uint8
{
    Main,
    Own,
};

// A slot by its place in the layout. Main slots count across all four pages, so a drag keeps the slot it started
// from when the page changes meanwhile.
struct FActionSlotRef
{
    EActionBar Bar = EActionBar::Main;
    int32 Index = 0;

    bool operator==(const FActionSlotRef& Other) const { return Bar == Other.Bar && Index == Other.Index; }
};

enum class EActionBarResult : uint8
{
    Accepted,
    InvalidSlot,
    // The ability window offers only content; an empty ID is a clear, not an assignment.
    NoContent,
    SlotsLocked,
    BarLocked,
};

// Options of the player's own bar (docs/design/combat-hud.md, "Bars").
struct FOwnBarOptions
{
    bool bVertical = true;
    bool bTwoLines = true;
    // 80, 100 or 120.
    int32 SizePercent = 100;
    bool bTransparent = false;
    // Covers both bars: nothing is dragged out of a slot or dropped into one.
    bool bLockSlots = false;
    bool bLockBar = false;
    bool bFolded = false;
    // Top left corner as a share of the screen; negative until the player moves the bar.
    FVector2D Position{ -1.0, -1.0 };
};

// Owner decision 58: A, with health, focus and the cord at the portrait, is the default; B puts them above the main bar.
enum class EHudArrangement : uint8
{
    Classic,
    Centre,
};

// The action that sits down or stands up, in a slot like an ability.
extern const FName SitAction;

// The action that attacks the target with the weapon's basic attack.
extern const FName AttackAction;

// Server side: decides what using a slot's content does. A potion ID drinks, sitting toggles, attacking starts the
// basic attack, anything else starts an ability; the encounter refuses unknown IDs and everything its rules forbid.
ECombatResult UseBarContent(FCombatEncounter& Encounter, int32 PlayerId, FName Content, int64 NowMs);

// The player's bars as plain data: four pages of ten main slots, ten own slots and the HUD settings. Content is a
// stable ID (ability, potion or action); the server decides what using it does.
class FActionBars
{
public:
    static constexpr int32 Pages = 4;
    static constexpr int32 SlotsPerPage = 10;
    static constexpr int32 MainSlots = Pages * SlotsPerPage;
    static constexpr int32 OwnSlots = 10;
    // Pixels at 1920x1080 and 100%.
    static constexpr int32 OwnSlotPx = 42;
    static constexpr int32 OwnGapPx = 4;
    static constexpr int32 OwnGripPx = 40;
    // Where the own bar starts: below the place of the minimap.
    static constexpr int32 OwnTopPx = 214;
    // One size for the whole HUD and its windows.
    static constexpr int32 MinHudPercent = 70;
    static constexpr int32 MaxHudPercent = 150;
    static constexpr int32 HudPercentStep = 5;

    int32 GetPage() const { return Page; }
    bool SetPage(int32 NewPage);
    // The slot under key 0 to 9 (1 to 0 on the keyboard) of the shown page or of the own bar.
    FActionSlotRef KeySlot(EActionBar Bar, int32 Key) const;
    FName Get(FActionSlotRef Slot) const;

    // Content from the ability window replaces what was there.
    EActionBarResult Assign(FActionSlotRef To, FName Content);
    // Dropping on a slot swaps the two, also between bars.
    EActionBarResult Move(FActionSlotRef From, FActionSlotRef To);
    // Dropping beside the bars empties the slot.
    EActionBarResult Clear(FActionSlotRef Slot);

    // Size of the own bar in pixels for a HUD scale; folded, only its grip remains.
    FVector2D GetOwnBarSize(float Scale) const;
    // Top left corner of the own bar, always fully inside the screen; at the right edge until moved.
    FVector2D GetOwnBarPosition(FVector2D Screen, float Scale) const;
    EActionBarResult MoveOwnBar(FVector2D TopLeft, FVector2D Screen, float Scale);

    FOwnBarOptions Options;
    int32 HudPercent = 100;
    EHudArrangement Arrangement = EHudArrangement::Classic;
    // Owner decision 62: on by default. Only the wish; the server repeats the attack or not.
    bool bAutoAttack = true;
    // Damage numbers of other players (owner decision 131).
    bool bOthersNumbers = true;
    FEffectLevels Effects;
    // The nearest size the HUD offers.
    static int32 SnapHudPercent(double Percent);

    FString Save() const;
    // Damaged or missing parts fall back to their defaults and content outside Known is dropped; bOutDamaged
    // reports that anything was replaced.
    static FActionBars Load(const FString& Text, const TSet<FName>& Known, bool& bOutDamaged);

private:
    bool IsValid(FActionSlotRef Slot) const;
    FName& At(FActionSlotRef Slot);

    FName Main[MainSlots];
    FName Own[OwnSlots];
    int32 Page = 0;
};
}
