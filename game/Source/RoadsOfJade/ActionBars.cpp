#include "ActionBars.h"

#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

namespace RoadsOfJade
{
namespace
{
constexpr int32 SaveVersion = 1;
// In the order of EEffectSource.
const TCHAR* const EffectFields[] = { TEXT("effectsOwn"), TEXT("effectsGroup"), TEXT("effectsOthers") };
static_assert(UE_ARRAY_COUNT(EffectFields) == static_cast<int32>(EEffectSource::Count));
// The saved number of each EEffectLevel. 1 was Reduced until owner decision 130 and becomes Standard, so every save
// keeps its meaning.
constexpr int32 SavedLevels[] = { 0, 2, 3 };
static_assert(UE_ARRAY_COUNT(SavedLevels) == static_cast<int32>(EEffectLevel::Count));
constexpr double SavedReduced = 1.0;

TArray<TSharedPtr<FJsonValue>> SlotsToJson(const FName* Slots, const int32 Count)
{
    TArray<TSharedPtr<FJsonValue>> Values;
    for (int32 Index = 0; Index < Count; ++Index)
    {
        Values.Add(MakeShared<FJsonValueString>(Slots[Index].IsNone() ? FString() : Slots[Index].ToString()));
    }
    return Values;
}

// Takes the known IDs of a stored list; anything else leaves the slot empty.
bool SlotsFromJson(const TSharedPtr<FJsonObject>& Json, const TCHAR* Field, FName* Slots, const int32 Count,
    const TSet<FName>& Known)
{
    const TArray<TSharedPtr<FJsonValue>>* Values = nullptr;
    if (!Json->TryGetArrayField(Field, Values) || Values->Num() != Count)
    {
        return false;
    }
    bool bClean = true;
    for (int32 Index = 0; Index < Count; ++Index)
    {
        FString Id;
        if ((*Values)[Index]->Type != EJson::String || !(*Values)[Index]->TryGetString(Id))
        {
            bClean = false;
            continue;
        }
        const FName Content = Id.IsEmpty() ? NAME_None : FName(*Id);
        if (Content.IsNone() || Known.Contains(Content))
        {
            Slots[Index] = Content;
        }
        else
        {
            bClean = false;
        }
    }
    return bClean;
}

// Strict types: the JSON reader would otherwise turn a number into a flag or a string into a number.
bool ReadBool(const TSharedPtr<FJsonObject>& Json, const TCHAR* Field, bool& Value)
{
    const TSharedPtr<FJsonValue> Stored = Json->TryGetField(Field);
    if (!Stored.IsValid() || Stored->Type != EJson::Boolean)
    {
        return false;
    }
    Value = Stored->AsBool();
    return true;
}

template <typename T>
bool ReadNumber(const TSharedPtr<FJsonObject>& Json, const TCHAR* Field, T& Value)
{
    const TSharedPtr<FJsonValue> Stored = Json->TryGetField(Field);
    return Stored.IsValid() && Stored->Type == EJson::Number && Stored->TryGetNumber(Value);
}
}

const FName SitAction(TEXT("Sit"));
const FName AttackAction(TEXT("Attack"));

ECombatResult UseBarContent(FCombatEncounter& Encounter, const int32 PlayerId, const FName Content, const int64 NowMs)
{
    if (Content == SitAction)
    {
        const FCombatant* Player = Encounter.Find(PlayerId);
        return Player && Player->bSeated ? Encounter.Stand(PlayerId, NowMs) : Encounter.Sit(PlayerId, NowMs);
    }
    if (Content == AttackAction)
    {
        return Encounter.StartAttack(PlayerId, NowMs);
    }
    return GetBaseCombatRules().FindPotion(Content) ? Encounter.UsePotion(PlayerId, Content, NowMs)
        : Encounter.StartAbility(PlayerId, Content, NowMs);
}

bool FActionBars::SetPage(const int32 NewPage)
{
    if (NewPage < 0 || NewPage >= Pages)
    {
        return false;
    }
    Page = NewPage;
    return true;
}

FActionSlotRef FActionBars::KeySlot(const EActionBar Bar, const int32 Key) const
{
    return { Bar, Bar == EActionBar::Main ? Page * SlotsPerPage + Key : Key };
}

bool FActionBars::IsValid(const FActionSlotRef Slot) const
{
    return Slot.Index >= 0 && Slot.Index < (Slot.Bar == EActionBar::Main ? MainSlots : OwnSlots);
}

FName& FActionBars::At(const FActionSlotRef Slot)
{
    return Slot.Bar == EActionBar::Main ? Main[Slot.Index] : Own[Slot.Index];
}

FName FActionBars::Get(const FActionSlotRef Slot) const
{
    return !IsValid(Slot) ? NAME_None : Slot.Bar == EActionBar::Main ? Main[Slot.Index] : Own[Slot.Index];
}

EActionBarResult FActionBars::Assign(const FActionSlotRef To, const FName Content)
{
    if (!IsValid(To))
    {
        return EActionBarResult::InvalidSlot;
    }
    if (Content.IsNone())
    {
        return EActionBarResult::NoContent;
    }
    if (Options.bLockSlots)
    {
        return EActionBarResult::SlotsLocked;
    }
    At(To) = Content;
    return EActionBarResult::Accepted;
}

EActionBarResult FActionBars::Move(const FActionSlotRef From, const FActionSlotRef To)
{
    if (!IsValid(From) || !IsValid(To))
    {
        return EActionBarResult::InvalidSlot;
    }
    if (Options.bLockSlots)
    {
        return EActionBarResult::SlotsLocked;
    }
    Swap(At(From), At(To));
    return EActionBarResult::Accepted;
}

EActionBarResult FActionBars::Clear(const FActionSlotRef Slot)
{
    if (!IsValid(Slot))
    {
        return EActionBarResult::InvalidSlot;
    }
    if (Options.bLockSlots)
    {
        return EActionBarResult::SlotsLocked;
    }
    At(Slot) = NAME_None;
    return EActionBarResult::Accepted;
}

int32 FActionBars::SnapHudPercent(const double Percent)
{
    return FMath::RoundToInt32(FMath::Clamp<double>(Percent, MinHudPercent, MaxHudPercent) / HudPercentStep) * HudPercentStep;
}

FVector2D FActionBars::GetOwnBarSize(const float Scale) const
{
    const double Slot = OwnSlotPx * Options.SizePercent / 100.0 * Scale;
    const double Gap = OwnGapPx * Scale;
    const int32 Lines = Options.bTwoLines ? 2 : 1;
    const int32 PerLine = OwnSlots / Lines;
    const double Across = Lines * Slot + (Lines + 1) * Gap;
    const double Along = OwnGripPx * Scale + (Options.bFolded ? 0.0 : PerLine * Slot + (PerLine + 1) * Gap);
    return Options.bVertical ? FVector2D(Across, Along) : FVector2D(Along, Across);
}

FVector2D FActionBars::GetOwnBarPosition(const FVector2D Screen, const float Scale) const
{
    const FVector2D Size = GetOwnBarSize(Scale);
    const FVector2D Wanted = Options.Position.X < 0.0 || Options.Position.Y < 0.0
        ? FVector2D(Screen.X - Size.X - Screen.X * 0.0125, OwnTopPx * Scale)
        : Options.Position * Screen;
    return FVector2D(FMath::Clamp(Wanted.X, 0.0, FMath::Max(0.0, Screen.X - Size.X)),
        FMath::Clamp(Wanted.Y, 0.0, FMath::Max(0.0, Screen.Y - Size.Y)));
}

EActionBarResult FActionBars::MoveOwnBar(const FVector2D TopLeft, const FVector2D Screen, const float Scale)
{
    if (Options.bLockBar)
    {
        return EActionBarResult::BarLocked;
    }
    if (Screen.X <= 0.0 || Screen.Y <= 0.0)
    {
        return EActionBarResult::InvalidSlot;
    }
    const FVector2D Size = GetOwnBarSize(Scale);
    Options.Position = FVector2D(FMath::Clamp(TopLeft.X, 0.0, FMath::Max(0.0, Screen.X - Size.X)),
        FMath::Clamp(TopLeft.Y, 0.0, FMath::Max(0.0, Screen.Y - Size.Y))) / Screen;
    return EActionBarResult::Accepted;
}

FString FActionBars::Save() const
{
    const TSharedRef<FJsonObject> Json = MakeShared<FJsonObject>();
    Json->SetNumberField(TEXT("version"), SaveVersion);
    Json->SetNumberField(TEXT("page"), Page);
    Json->SetArrayField(TEXT("main"), SlotsToJson(Main, MainSlots));
    Json->SetArrayField(TEXT("own"), SlotsToJson(Own, OwnSlots));
    Json->SetBoolField(TEXT("vertical"), Options.bVertical);
    Json->SetBoolField(TEXT("twoLines"), Options.bTwoLines);
    Json->SetNumberField(TEXT("size"), Options.SizePercent);
    Json->SetBoolField(TEXT("transparent"), Options.bTransparent);
    Json->SetBoolField(TEXT("lockSlots"), Options.bLockSlots);
    Json->SetBoolField(TEXT("lockBar"), Options.bLockBar);
    Json->SetBoolField(TEXT("folded"), Options.bFolded);
    Json->SetNumberField(TEXT("x"), Options.Position.X);
    Json->SetNumberField(TEXT("y"), Options.Position.Y);
    Json->SetNumberField(TEXT("hud"), HudPercent);
    Json->SetStringField(TEXT("arrangement"), Arrangement == EHudArrangement::Classic ? TEXT("A") : TEXT("B"));
    Json->SetBoolField(TEXT("autoAttack"), bAutoAttack);
    Json->SetBoolField(TEXT("othersNumbers"), bOthersNumbers);
    for (int32 Source = 0; Source < UE_ARRAY_COUNT(EffectFields); ++Source)
    {
        Json->SetNumberField(EffectFields[Source], SavedLevels[static_cast<int32>(Effects.Levels[Source])]);
    }
    FString Text;
    FJsonSerializer::Serialize(Json, TJsonWriterFactory<>::Create(&Text));
    return Text;
}

FActionBars FActionBars::Load(const FString& Text, const TSet<FName>& Known, bool& bOutDamaged)
{
    FActionBars Bars;
    TSharedPtr<FJsonObject> Json;
    int32 Version = 0;
    if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Text), Json) || !Json.IsValid()
        || !ReadNumber(Json, TEXT("version"), Version) || Version != SaveVersion)
    {
        bOutDamaged = true;
        return Bars;
    }

    bool bClean = SlotsFromJson(Json, TEXT("main"), Bars.Main, MainSlots, Known);
    bClean &= SlotsFromJson(Json, TEXT("own"), Bars.Own, OwnSlots, Known);
    int32 StoredPage = 0;
    bClean &= ReadNumber(Json, TEXT("page"), StoredPage) && Bars.SetPage(StoredPage);

    FOwnBarOptions& Options = Bars.Options;
    bClean &= ReadBool(Json, TEXT("vertical"), Options.bVertical);
    bClean &= ReadBool(Json, TEXT("twoLines"), Options.bTwoLines);
    bClean &= ReadBool(Json, TEXT("transparent"), Options.bTransparent);
    bClean &= ReadBool(Json, TEXT("lockSlots"), Options.bLockSlots);
    bClean &= ReadBool(Json, TEXT("lockBar"), Options.bLockBar);
    bClean &= ReadBool(Json, TEXT("folded"), Options.bFolded);
    int32 Size = 0;
    if (ReadNumber(Json, TEXT("size"), Size) && (Size == 80 || Size == 100 || Size == 120))
    {
        Options.SizePercent = Size;
    }
    else
    {
        bClean = false;
    }
    double X = 0.0;
    double Y = 0.0;
    if (ReadNumber(Json, TEXT("x"), X) && ReadNumber(Json, TEXT("y"), Y)
        && ((X >= 0.0 && X <= 1.0 && Y >= 0.0 && Y <= 1.0) || (X == -1.0 && Y == -1.0)))
    {
        Options.Position = FVector2D(X, Y);
    }
    else
    {
        bClean = false;
    }
    double Hud = 0.0;
    if (ReadNumber(Json, TEXT("hud"), Hud) && Hud == SnapHudPercent(Hud))
    {
        Bars.HudPercent = SnapHudPercent(Hud);
    }
    else
    {
        bClean = false;
    }
    const TSharedPtr<FJsonValue> Arrangement = Json->TryGetField(TEXT("arrangement"));
    const FString Letter = Arrangement.IsValid() && Arrangement->Type == EJson::String ? Arrangement->AsString() : FString();
    Bars.Arrangement = Letter == TEXT("B") ? EHudArrangement::Centre : EHudArrangement::Classic;
    bClean &= Letter == TEXT("A") || Letter == TEXT("B");
    bClean &= ReadBool(Json, TEXT("autoAttack"), Bars.bAutoAttack);
    bClean &= ReadBool(Json, TEXT("othersNumbers"), Bars.bOthersNumbers);
    for (int32 Source = 0; Source < UE_ARRAY_COUNT(EffectFields); ++Source)
    {
        double Level = 0.0;
        const bool bRead = ReadNumber(Json, EffectFields[Source], Level);
        bool bKnown = bRead && Level == SavedReduced;
        for (int32 Index = 0; Index < UE_ARRAY_COUNT(SavedLevels); ++Index)
        {
            if (bRead && Level == SavedLevels[Index])
            {
                Bars.Effects.Levels[Source] = static_cast<EEffectLevel>(Index);
                bKnown = true;
            }
        }
        bClean &= bKnown;
    }
    bOutDamaged = !bClean;
    return Bars;
}
}
