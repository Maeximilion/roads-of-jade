#pragma once

#include "CoreMinimal.h"
#include "CombatRules.h"
#include "EffectLevels.h"
#include "UObject/WeakObjectPtrTemplates.h"

class UCombatEffectSet;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UMeshComponent;
class USkeletalMeshComponent;

// The light on the body of who unleashes (docs/combat-effects.md, "The light on the body"). Show only.
namespace RoadsOfJade
{
// On the lit copy of strands: a part of the light, not of what the figure wears.
inline const FName UnleashLightTag(TEXT("UnleashLight"));

// Seconds since each part of an unleashing began, unset where it has not.
struct FUnleashTimes
{
    TOptional<double> Channel;
    TOptional<double> Success;
    TOptional<double> End;

    // Follows the state the server tells.
    void Advance(EUnleashState State, double DeltaSeconds);

private:
    EUnleashState Seen = EUnleashState::None;
};

// Values for the materials of the light, by the names the materials have for them.
struct FSkinLight
{
    // Lad: from the feet to the hands and the crown, 0 to 1.
    float Load = 0.0f;
    // Herz: the glow in the chest.
    float Heart = 0.0f;
    // Glimm: how bright what is loaded shines.
    float Glow = 1.0f;
    // An: the change that starts in the chest, 0 to 1.
    float On = 0.0f;
    // Rest: what is left of it at the end, 1 to 0.
    float Rest = 1.0f;

    bool IsSeen() const { return On > 0.001f || Load + Heart > 0.001f; }
};
FSkinLight GetSkinLight(const FUnleashTimes& Times);

// Who shows the light among those that unleash now, with their distance from the camera: the player always, and at Ultra
// the three nearest others.
TArray<int32> ChooseSkins(TArray<TPair<int32, double>> Unleashing, int32 OwnId, EEffectLevel OthersLevel);

// Which of the two is seen where hair of strands has a lit copy.
struct FHairView
{
    bool bOwn = true;
    bool bLit = false;

    // Once for every picture. bStrands is false while the figure wears other hair, as when it is far away.
    void Advance(const FSkinLight& Light, bool bStrands);

private:
    int32 LitPictures = 0;
};

// The light on one figure: an overlay on everything but the weapon, also on what is hidden now. All slots of a kind share one
// material, because each costs its values in every frame.
class FUnleashSkin
{
public:
    void PutOn(USkeletalMeshComponent& Figure, const UCombatEffectSet& Set);
    void Show(const FSkinLight& Light);
    void TakeOff();
    bool IsOn() const { return bOn; }

private:
    struct FHair
    {
        TWeakObjectPtr<UMeshComponent> Own;
        TWeakObjectPtr<UMeshComponent> Lit;
        FHairView View;
    };
    void LightStrands(FHair& Hair);

    TArray<TPair<TWeakObjectPtr<UMeshComponent>, int32>> Slots;
    TArray<TWeakObjectPtr<UMaterialInstanceDynamic>> Lights;
    TArray<FHair> Hairs;
    TWeakObjectPtr<UMaterialInterface> StrandsMaterial;
    TWeakObjectPtr<UMaterialInstanceDynamic> StrandsLight;
    bool bOn = false;
};
}
