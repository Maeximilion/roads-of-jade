#include "CharacterProfile.h"

#include "Math/UnrealMathUtility.h"

namespace RoadsOfJade
{
namespace
{
// Trial parameters for #23. Overlevels have a separate progression budget in #50.
constexpr int32 ChinaRegularLevelCap = 60;
constexpr int32 MasteryRanksPerLevel = 3;
constexpr int32 MaxWeaponLines = 1;
constexpr int32 MaxElements = 2;
}

int32 GetChinaMasteryBudget(const int32 Level)
{
    return FMath::Clamp(Level, 0, ChinaRegularLevelCap) * MasteryRanksPerLevel;
}

bool FCharacterProfile::AllowsChinaMasteries(
    const TMap<FName, int32>& WeaponMastery, const TMap<FName, int32>& Elements) const
{
    static const FName China(TEXT("China"));
    static const TArray<FName> ElementPool{ FName(TEXT("Fire")), FName(TEXT("Ice")), FName(TEXT("Lightning")) };
    if (Origin != China || Progress.Level < 1 || WeaponMastery.Num() > MaxWeaponLines || Elements.Num() > MaxElements)
    {
        return false;
    }

    const TArray<FName>& WeaponPool = GetLaunchCharacterRules().FindOrigin(China)->Weapons;
    int64 Spent = 0;
    for (const auto& Entry : WeaponMastery)
    {
        if (Entry.Value <= 0 || !WeaponPool.Contains(Entry.Key))
        {
            return false;
        }
        Spent += Entry.Value;
    }
    for (const auto& Entry : Elements)
    {
        if (Entry.Value <= 0 || !ElementPool.Contains(Entry.Key))
        {
            return false;
        }
        Spent += Entry.Value;
    }
    return Spent <= GetChinaMasteryBudget(Progress.Level);
}

bool FCharacterProfile::TrySetChinaMasteries(
    const TMap<FName, int32>& WeaponMastery, const TMap<FName, int32>& Elements)
{
    if (!AllowsChinaMasteries(WeaponMastery, Elements))
    {
        return false;
    }
    // Take both replacements before writing either map so callers can reuse the current allocation.
    TMap<FName, int32> NewWeaponMastery = WeaponMastery;
    TMap<FName, int32> NewElements = Elements;
    Progress.WeaponMastery = MoveTemp(NewWeaponMastery);
    Progress.Elements = MoveTemp(NewElements);
    return true;
}

bool FCharacterProfile::HasValidChinaMasteries() const
{
    return AllowsChinaMasteries(Progress.WeaponMastery, Progress.Elements);
}

TOptional<FCharacterProfile> FCharacterProfile::Create(const FName Origin, const FCharacterRules& Rules)
{
    const FOriginDefinition* Definition = Rules.FindOrigin(Origin);
    if (!Definition || !Definition->bPlayable)
    {
        return {};
    }
    return FCharacterProfile(Origin);
}

bool FCharacterProfile::TrySelectJob(const ECharacterJob NewJob, const FCharacterRules& Rules)
{
    if (Progress.Level < Rules.JobUnlockLevel || !Rules.SelectableJobs.Contains(NewJob))
    {
        return false;
    }

    Job = NewJob;
    return true;
}

bool FCharacterProfile::TryEquipWeapon(const FName NewWeapon, const FCharacterRules& Rules)
{
    const FOriginDefinition* Definition = Rules.FindOrigin(Origin);
    if (!Definition || !Definition->Weapons.Contains(NewWeapon))
    {
        return false;
    }

    Weapon = NewWeapon;
    return true;
}

bool FCharacterProfile::TryEquipArmor(const EArmorProtection NewArmor)
{
    switch (NewArmor)
    {
    case EArmorProtection::Light:
    case EArmorProtection::Medium:
    case EArmorProtection::Heavy:
        Armor = NewArmor;
        return true;
    default:
        return false;
    }
}
}
