#include "UnleashSkin.h"

#include "CombatEffects.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace
{
constexpr int32 MostOthers = 3;
// Until the light has gone out after the end, and after an abort.
constexpr double EndSeconds = 0.8;
constexpr double AbortSeconds = 0.3;
// Strands that were hidden are drawn a picture later than they are shown; two more for safety.
constexpr int32 HairPictures = 3;
// From here on the light fades.
constexpr float FadingRest = 0.6f;

float Smooth(const double From, const double To, const double At)
{
    return static_cast<float>(FMath::SmoothStep(From, To, At));
}

// Known by name, so that the game needs no module for hair it does not have.
bool IsStrands(const UMeshComponent& Mesh)
{
    return Mesh.GetClass()->GetFName() == TEXT("GroomComponent");
}

// For the player's view alone. To switch the component itself builds the strands anew, which takes 25 ms each time.
void ShowStrands(UMeshComponent& Hair, const bool bShown)
{
    APlayerController* Viewer = Hair.GetWorld()->GetFirstPlayerController();
    if (!Viewer)
    {
        return;
    }
    if (bShown)
    {
        Viewer->HiddenPrimitiveComponents.Remove(&Hair);
    }
    else
    {
        Viewer->HiddenPrimitiveComponents.AddUnique(&Hair);
    }
}
}

void RoadsOfJade::FUnleashTimes::Advance(const EUnleashState State, const double DeltaSeconds)
{
    for (TOptional<double>* Time : { &Channel, &Success, &End })
    {
        if (Time->IsSet())
        {
            **Time += DeltaSeconds;
        }
    }
    if (State != Seen)
    {
        if (State == EUnleashState::None)
        {
            End = 0.0;
        }
        else if (State == EUnleashState::Channel)
        {
            Channel = 0.0;
            Success.Reset();
            End.Reset();
        }
        else
        {
            Channel = Channel.Get(0.0);
            Success = 0.0;
            End.Reset();
        }
        Seen = State;
    }
    if (End && *End > (Success ? EndSeconds : AbortSeconds))
    {
        *this = FUnleashTimes();
    }
}

RoadsOfJade::FSkinLight RoadsOfJade::GetSkinLight(const FUnleashTimes& Times)
{
    FSkinLight Light;
    if (Times.Success)
    {
        const double Since = *Times.Success;
        Light.On = Times.End ? 1.0f : FMath::Max(0.002f, Smooth(-0.05, 0.22, Since));
        Light.Load = !Times.End && Since < 0.3 ? 1.0f : 0.0f;
        Light.Heart = Times.End ? 0.0f : 2.2f * static_cast<float>(FMath::Exp(-Since / 0.12));
        Light.Glow = 1.25f;
        Light.Rest = Times.End ? 1.0f - Smooth(0.05, 0.75, *Times.End) : 1.0f;
    }
    else if (Times.Channel)
    {
        // Legs and trunk in 0.9 s, then arms and head, then stillness with the chest alone. An abort lets go of what is there.
        const double Since = *Times.Channel - Times.End.Get(0.0);
        const float Left = Times.End ? 1.0f - Smooth(0.0, AbortSeconds, *Times.End) : 1.0f;
        const float Hold = Smooth(1.16, 1.36, Since);
        const float Pulse = static_cast<float>(0.85 + 0.15 * FMath::Sin(Since * 26.0));
        Light.Load = Left * static_cast<float>(Since < 0.9 ? 0.56 * FMath::Clamp((Since - 0.1) / 0.8, 0.0, 1.0) : FMath::Min(0.56 + 0.44 * (Since - 0.9) / 0.26, 1.0));
        Light.Heart = Left * Smooth(0.62, 1.15, Since) * Pulse * FMath::Lerp(0.55f, 1.5f, Hold);
        Light.Glow = FMath::Lerp(1.0f, 0.3f, Hold);
    }
    return Light;
}

void RoadsOfJade::FHairView::Advance(const FSkinLight& Light, const bool bStrands)
{
    bLit = bStrands && Light.On > 0.001f;
    LitPictures = bLit ? LitPictures + 1 : 0;
    // Both at first, so that the figure is never bald, and while the light fades, so that the colour does not jump.
    bOwn = LitPictures <= HairPictures || Light.Rest < FadingRest;
}

TArray<int32> RoadsOfJade::ChooseSkins(TArray<TPair<int32, double>> Unleashing, const int32 OwnId, const EEffectLevel OthersLevel)
{
    Unleashing.StableSort([](const TPair<int32, double>& A, const TPair<int32, double>& B) { return A.Value < B.Value; });
    TArray<int32> Chosen;
    int32 Others = 0;
    for (const TPair<int32, double>& Player : Unleashing)
    {
        if (Player.Key == OwnId || (OthersLevel == EEffectLevel::Ultra && Others++ < MostOthers))
        {
            Chosen.Add(Player.Key);
        }
    }
    return Chosen;
}

void RoadsOfJade::FUnleashSkin::PutOn(USkeletalMeshComponent& Figure, const UCombatEffectSet& Set)
{
    TakeOff();
    bOn = true;
    TMap<UMaterialInterface*, UMaterialInstanceDynamic*> Shared;
    const auto Share = [&](UMaterialInterface* Material)
    {
        UMaterialInstanceDynamic*& Made = Shared.FindOrAdd(Material);
        if (!Made)
        {
            Made = UMaterialInstanceDynamic::Create(Material, &Figure);
            Lights.Add(Made);
        }
        return Made;
    };
    TArray<USceneComponent*> Parts;
    Figure.GetChildrenComponents(true, Parts);
    Parts.Insert(&Figure, 0);
    for (USceneComponent* Part : Parts)
    {
        UMeshComponent* Mesh = Cast<UMeshComponent>(Part);
        // What is hidden takes the light too: a figure may change to it before the light is gone, as to simpler hair far away.
        // The weapon belongs to the arena's figure and has its own glow.
        if (!Mesh || (Mesh->IsA<UStaticMeshComponent>() && Mesh->GetOwner() == Figure.GetOwner()))
        {
            continue;
        }
        if (IsStrands(*Mesh))
        {
            if (Set.SkinHair)
            {
                StrandsMaterial = Set.SkinHair;
                Hairs.Add({ Mesh, nullptr, {} });
            }
            continue;
        }
        const TArray<FName> Names = Mesh->GetMaterialSlotNames();
        for (int32 Slot = 0; Slot < Names.Num(); ++Slot)
        {
            const FCombatSkin* Skin = Set.Skins.FindByPredicate([Name = Names[Slot].ToString()](const FCombatSkin& Entry) { return Entry.Slot.IsEmpty() || Name.StartsWith(Entry.Slot); });
            if (Skin && Skin->Material)
            {
                Mesh->SetOverlayMaterial(Share(Skin->Material), true, Slot);
                Slots.Emplace(Mesh, Slot);
            }
        }
    }
}

// Strands take no overlay, and another material builds them anew, bald for a picture. So a lit copy waits from the channel on,
// where the 25 ms it takes to make fall on a figure that stands still. Strands that are hidden then, as far away, get theirs
// when they come back; those of a figure that never shows them cost nothing.
void RoadsOfJade::FUnleashSkin::LightStrands(FHair& Hair)
{
    UMeshComponent* Own = Hair.Own.Get();
    if (!Own || !Own->IsVisible() || Hair.Lit.IsValid() || !StrandsMaterial.IsValid())
    {
        return;
    }
    if (!StrandsLight.IsValid())
    {
        StrandsLight = UMaterialInstanceDynamic::Create(StrandsMaterial.Get(), Own);
        Lights.Add(StrandsLight);
    }
    UMeshComponent* Lit = DuplicateObject<UMeshComponent>(Own, Own->GetOwner());
    Lit->SetupAttachment(Own->GetAttachParent(), Own->GetAttachSocketName());
    Lit->SetCastShadow(false);
    Lit->ComponentTags.Add(UnleashLightTag);
    Lit->RegisterComponent();
    ShowStrands(*Lit, false);
    for (int32 Slot = 0; Slot < Lit->GetNumMaterials(); ++Slot)
    {
        Lit->SetMaterial(Slot, StrandsLight.Get());
    }
    Hair.Lit = Lit;
}

void RoadsOfJade::FUnleashSkin::Show(const FSkinLight& Light)
{
    // Not for the last moments of the light, when both kinds of hair are seen anyway.
    for (int32 Index = 0; Light.Rest >= FadingRest && Index < Hairs.Num(); ++Index)
    {
        LightStrands(Hairs[Index]);
    }
    for (const TWeakObjectPtr<UMaterialInstanceDynamic>& Material : Lights)
    {
        if (Material.IsValid())
        {
            Material->SetScalarParameterValue(TEXT("Lad"), Light.Load);
            Material->SetScalarParameterValue(TEXT("Herz"), Light.Heart);
            Material->SetScalarParameterValue(TEXT("Glimm"), Light.Glow);
            Material->SetScalarParameterValue(TEXT("An"), Light.On);
            Material->SetScalarParameterValue(TEXT("Rest"), Light.Rest);
        }
    }
    for (FHair& Hair : Hairs)
    {
        if (Hair.Own.IsValid() && Hair.Lit.IsValid())
        {
            Hair.View.Advance(Light, Hair.Own->IsVisible());
            ShowStrands(*Hair.Lit, Hair.View.bLit);
            ShowStrands(*Hair.Own, Hair.View.bOwn);
        }
    }
}

void RoadsOfJade::FUnleashSkin::TakeOff()
{
    for (const TPair<TWeakObjectPtr<UMeshComponent>, int32>& Slot : Slots)
    {
        if (Slot.Key.IsValid())
        {
            Slot.Key->SetOverlayMaterial(nullptr, true, Slot.Value);
        }
    }
    for (const FHair& Hair : Hairs)
    {
        if (Hair.Own.IsValid())
        {
            ShowStrands(*Hair.Own, true);
        }
        if (Hair.Lit.IsValid())
        {
            ShowStrands(*Hair.Lit, true);
            Hair.Lit->DestroyComponent();
        }
    }
    *this = FUnleashSkin();
}
