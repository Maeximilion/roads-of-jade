#pragma once

#include "CharacterRules.h"
#include "Containers/Map.h"
#include "Misc/Optional.h"

namespace RoadsOfJade
{
enum class EArmorProtection : uint8
{
    Light,
    Medium,
    Heavy,
};

struct FCharacterProgress
{
    int32 Level = 1;
    int64 Experience = 0;
    TMap<FName, int32> Attributes;
    TMap<FName, int32> WeaponMastery;
    TMap<FName, int32> Elements;
};

int32 GetChinaMasteryBudget(int32 Level);

class FCharacterProfile
{
public:
    static TOptional<FCharacterProfile> Create(
        FName Origin, const FCharacterRules& Rules = GetLaunchCharacterRules());

    bool TrySelectJob(ECharacterJob NewJob, const FCharacterRules& Rules = GetLaunchCharacterRules());
    bool TryEquipWeapon(FName NewWeapon, const FCharacterRules& Rules = GetLaunchCharacterRules());
    bool TryEquipArmor(EArmorProtection NewArmor);
    bool TrySetChinaMasteries(const TMap<FName, int32>& WeaponMastery, const TMap<FName, int32>& Elements);
    bool HasValidChinaMasteries() const;

    FName GetOrigin() const { return Origin; }
    ECharacterJob GetJob() const { return Job; }
    FName GetWeapon() const { return Weapon; }
    TOptional<EArmorProtection> GetArmor() const { return Armor; }

    FCharacterProgress Progress;

private:
    explicit FCharacterProfile(FName InOrigin) : Origin(InOrigin) {}
    bool AllowsChinaMasteries(const TMap<FName, int32>& WeaponMastery, const TMap<FName, int32>& Elements) const;

    FName Origin;
    ECharacterJob Job = ECharacterJob::None;
    FName Weapon;
    TOptional<EArmorProtection> Armor;
};
}
