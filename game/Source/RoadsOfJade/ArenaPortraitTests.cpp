#include "ArenaPortrait.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Animation/SkeletalMeshActor.h"
#include "Camera/CameraActor.h"
#include "Components/PointLightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/AutomationTest.h"
#include "UnleashSkin.h"

namespace RoadsOfJade::ArenaPortraitTests
{
// Engine meshes take the place of a figure and its clothes.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaPortraitTest, "RoadsOfJade.CombatArena.Portrait",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FArenaPortraitTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    AActor* Actor = World->SpawnActor<AActor>();
    USkeletalMeshComponent* Figure = NewObject<USkeletalMeshComponent>(Actor);
    Actor->SetRootComponent(Figure);
    Figure->RegisterComponent();
    AArenaPortrait* Portrait = World->SpawnActor<AArenaPortrait>();
    AActor* Outfit = nullptr;
    // The HUD asks in every frame; ten seconds are far more than the picture needs.
    const auto Look = [&]
    {
        for (int32 Frame = 0; Frame < 100; ++Frame)
        {
            Portrait->Follow(*Figure, Outfit);
            if (Portrait->IsActorTickEnabled())
            {
                Portrait->Tick(0.1f);
            }
        }
        return Portrait->GetTaken();
    };
    TestEqual(TEXT("No figure, no picture"), Look(), 0);
    TestNull(TEXT("and nothing to show"), Portrait->GetPicture());

    Figure->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/EditorMeshes/SkeletalMesh/DefaultSkeletalMesh.DefaultSkeletalMesh")));
    Portrait->Follow(*Figure, Outfit);
    TestNull(TEXT("Not before the first picture"), Portrait->GetPicture());
    constexpr int32 Settles = 3;
    TestEqual(TEXT("It is taken until everything has loaded, and then no more"), Look(), Settles);
    TestNotNull(TEXT("A picture to show"), Portrait->GetPicture());
    // That its light really is in it is judged by eye: without a graphics card the pictures stay empty.
    TestTrue(TEXT("and one of the unleashing"), Portrait->GetPicture(true) && Portrait->GetPicture(true) != Portrait->GetPicture(false));
    TInlineComponentArray<UPointLightComponent*> Lights(Portrait);
    TestEqual(TEXT("Only the lamp for the face stays on between the pictures"), Lights.FilterByPredicate([](const UPointLightComponent* Light) { return Light->GetVisibleFlag(); }).Num(), 1);
    TestFalse(TEXT("It rests until something changes"), Portrait->IsActorTickEnabled());

    // Whatever changes about the figure is seen, and only the change takes new pictures.
    const auto Changes = [&](const TCHAR* What)
    {
        Portrait->Follow(*Figure, Outfit);
        TestEqual(FString::Printf(TEXT("%s: a new picture is due"), What), Portrait->GetTaken(), 0);
        TestNotNull(FString::Printf(TEXT("%s: the old one stays until then"), What), Portrait->GetPicture());
        TestEqual(What, Look(), Settles);
        TArray<UMeshComponent*> Meshes;
        Portrait->GetComponents(Meshes);
        // What the double wears hangs on its body.
        return Meshes.FilterByPredicate([](const UMeshComponent* Mesh) { return Cast<USkeletalMeshComponent>(Mesh->GetAttachParent()) != nullptr; }).Num();
    };
    Figure->SetMaterial(0, UMaterialInstanceDynamic::Create(Figure->GetMaterial(0), Actor));
    TestEqual(TEXT("Another colour, no part"), Changes(TEXT("Another colour")), 0);
    UStaticMeshComponent* Mask = NewObject<UStaticMeshComponent>(Actor);
    Mask->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone")));
    Mask->SetupAttachment(Figure);
    Mask->RegisterComponent();
    TestEqual(TEXT("The mask is in the picture"), Changes(TEXT("A mask")), 1);
    // A feather on the mask, 30 cm above it, on a figure that has walked and turned.
    Mask->SetRelativeLocation(FVector(10.0, 0.0, 100.0));
    UStaticMeshComponent* Feather = NewObject<UStaticMeshComponent>(Actor);
    Feather->SetStaticMesh(Mask->GetStaticMesh());
    Feather->SetupAttachment(Mask);
    Feather->SetRelativeLocation(FVector(0.0, 0.0, 30.0));
    Feather->RegisterComponent();
    Figure->SetWorldLocationAndRotation(FVector(500.0, 0.0, 0.0), FRotator(0.0, 90.0, 0.0));
    TestEqual(TEXT("What hangs on a part comes along"), Changes(TEXT("A feather")), 2);
    TArray<UStaticMeshComponent*> Copies;
    Portrait->GetComponents(Copies);
    TestTrue(TEXT("and keeps its place"), Copies.ContainsByPredicate([](const UStaticMeshComponent* Copy)
        { return Copy->GetRelativeLocation().Equals(FVector(10.0, 0.0, 130.0), 0.1); }));
    UStaticMeshComponent* Light = NewObject<UStaticMeshComponent>(Actor);
    Light->SetStaticMesh(Mask->GetStaticMesh());
    Light->ComponentTags.Add(UnleashLightTag);
    Light->SetupAttachment(Figure);
    Light->RegisterComponent();
    Portrait->Follow(*Figure, Outfit);
    TestEqual(TEXT("The light of the unleashing is none of the clothes"), Portrait->GetTaken(), Settles);
    Feather->SetHiddenInGame(true);
    TestEqual(TEXT("A hidden part is not shown"), Changes(TEXT("Without the feather")), 1);
    Mask->SetVisibility(false);
    TestEqual(TEXT("nor one that is taken off"), Changes(TEXT("Without the mask")), 0);
    // An outfit is an actor of its own: the double wears another one instead of copies of its parts.
    Outfit = World->SpawnActor<ASkeletalMeshActor>();
    Outfit->AttachToComponent(Figure, FAttachmentTransformRules::KeepRelativeTransform);
    // Another actor on the figure, such as an effect, is none of its clothes.
    AActor* Effect = World->SpawnActor<ACameraActor>();
    Effect->AttachToComponent(Figure, FAttachmentTransformRules::KeepRelativeTransform);
    const auto Worn = [Portrait]
    {
        TArray<AActor*> Actors;
        Portrait->GetAttachedActors(Actors);
        return Actors;
    };
    TestEqual(TEXT("An outfit is not copied"), Changes(TEXT("An outfit")), 0);
    TestTrue(TEXT("the double wears its own"), Worn().Num() == 1 && Worn()[0] != Outfit && Worn()[0]->IsA<ASkeletalMeshActor>());
    Outfit->Destroy();
    Outfit = nullptr;
    TestEqual(TEXT("An outfit taken off"), Changes(TEXT("Without the outfit")), 0);
    TestEqual(TEXT("is off the double too"), Worn().Num(), 0);
    Outfit = Effect;
    TestEqual(TEXT("Another outfit with the same meshes is seen"), Changes(TEXT("The same meshes")), 0);
    TestTrue(TEXT("and worn"), Worn().Num() == 1 && Worn()[0]->IsA<ACameraActor>());
    Outfit = nullptr;
    Changes(TEXT("Without it"));
    Figure->SetWorldLocation(FVector(1000.0, 0.0, 0.0));
    Portrait->Follow(*Figure, Outfit);
    TestEqual(TEXT("Walking changes nothing"), Portrait->GetTaken(), Settles);
    TestFalse(TEXT("and wakes nobody"), Portrait->IsActorTickEnabled());
    Figure->SetSkeletalMesh(nullptr);
    Portrait->Follow(*Figure, Outfit);
    TestTrue(TEXT("The faces go with the figure"), !Portrait->GetPicture() && !Portrait->GetPicture(true));

    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}
}

#endif
