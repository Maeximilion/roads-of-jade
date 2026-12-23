#include "ArenaPortrait.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/AutomationTest.h"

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
    // The HUD asks in every frame; ten seconds are far more than the picture needs.
    const auto Look = [&]
    {
        for (int32 Frame = 0; Frame < 100; ++Frame)
        {
            Portrait->Follow(*Figure);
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
    Portrait->Follow(*Figure);
    TestNull(TEXT("Not before the first picture"), Portrait->GetPicture());
    constexpr int32 Settles = 3;
    TestEqual(TEXT("It is taken until everything has loaded, and then no more"), Look(), Settles);
    TestNotNull(TEXT("A picture to show"), Portrait->GetPicture());
    TestFalse(TEXT("It rests until something changes"), Portrait->IsActorTickEnabled());

    // Whatever changes about the figure is seen, and only the change takes new pictures.
    const auto Changes = [&](const TCHAR* What)
    {
        Portrait->Follow(*Figure);
        TestEqual(FString::Printf(TEXT("%s: the old face is gone"), What), Portrait->GetTaken(), 0);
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
    Mask->SetVisibility(false);
    TestEqual(TEXT("and not when it is taken off"), Changes(TEXT("Without the mask")), 0);
    Figure->SetWorldLocation(FVector(500.0, 0.0, 0.0));
    TestEqual(TEXT("Walking changes nothing"), Look(), Settles);

    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}
}

#endif
