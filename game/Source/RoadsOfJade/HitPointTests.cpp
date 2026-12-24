#include "HitPoint.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Misc/AutomationTest.h"

namespace RoadsOfJade::HitPointTests
{
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHitPointTest, "RoadsOfJade.CombatArena.HitPoint", EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FHitPointTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    AActor* Actor = World->SpawnActor<AActor>();
    USceneComponent* Root = NewObject<USceneComponent>(Actor);
    Actor->SetRootComponent(Root);
    Root->RegisterComponent();
    TestFalse(TEXT("Nobody there"), FindHitPoint(nullptr, FVector::ZeroVector, {}).IsSet());
    TestFalse(TEXT("A body without a mesh"), FindHitPoint(Root, FVector::ZeroVector, {}).IsSet());

    // A box of 1 m, 3 m in front of the attacker, as the child of what stands there.
    UStaticMeshComponent* Shape = NewObject<UStaticMeshComponent>(Actor);
    Shape->SetupAttachment(Root);
    Shape->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
    Shape->RegisterComponent();
    Root->SetWorldLocation(FVector(300.0, 0.0, 50.0));
    const auto At = [&](const USceneComponent* Body, const FVector From, const TOptional<FBladeLine>& Blade) { return FindHitPoint(Body, From, Blade).Get(FVector(1.0e6)); };
    TestTrue(TEXT("A spell meets the near side at half height"), At(Root, FVector::ZeroVector, {}).Equals(FVector(250.0, 0.0, 50.0), 0.1));
    TestTrue(TEXT("from any side"), At(Root, FVector(300.0, 900.0, 0.0), {}).Equals(FVector(300.0, 50.0, 50.0), 0.1));
    TestTrue(TEXT("A blade meets a box at its own height"), At(Root, FVector::ZeroVector, FBladeLine{ FVector(200.0, 0.0, 90.0), FVector(260.0, 0.0, 70.0) }).Equals(FVector(250.0, 0.0, 80.0), 0.1));
    TestTrue(TEXT("and no higher than the box"), At(Root, FVector::ZeroVector, FBladeLine{ FVector(200.0, 0.0, 300.0), FVector(260.0, 0.0, 300.0) }).Equals(FVector(250.0, 0.0, 100.0), 0.1));
    TestTrue(TEXT("Who stands inside gets a point of the surface too"), Shape->Bounds.GetBox().ExpandBy(0.1).IsInside(At(Root, Root->GetComponentLocation(), {})));

    // A round body: the point lies on it where the blade is.
    Shape->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")));
    const FVector Middle = Shape->GetComponentLocation();
    const FVector Beside = At(Root, FVector::ZeroVector, FBladeLine{ FVector(300.0, -120.0, 60.0), FVector(300.0, -55.0, 60.0) });
    TestTrue(TEXT("At the blade, not in the middle"), Beside.Equals(FVector(300.0, -49.0, 60.0), 8.0));
    TestEqual(TEXT("on the surface"), FVector::Dist(Beside, Middle), 50.0, 1.0);
    const FVector Through = At(Root, FVector::ZeroVector, FBladeLine{ FVector(200.0, 0.0, 50.0), FVector(300.0, 0.0, 50.0) });
    TestEqual(TEXT("also when the blade is inside"), FVector::Dist(Through, Middle), 50.0, 1.0);

    // What is seen counts: a hidden model gives way to the clothes over it, which may consist of several parts.
    UStaticMeshComponent* Sleeve = NewObject<UStaticMeshComponent>(Actor);
    Sleeve->SetupAttachment(Root);
    Sleeve->SetStaticMesh(Shape->GetStaticMesh());
    Sleeve->SetRelativeLocation(FVector(0.0, -200.0, 0.0));
    Sleeve->RegisterComponent();
    const FBladeLine AtSleeve{ FVector(300.0, -120.0, 60.0), FVector(300.0, -140.0, 60.0) };
    TestTrue(TEXT("The nearest of several parts"), At(Root, FVector::ZeroVector, AtSleeve).Equals(FVector(300.0, -151.0, 60.0), 12.0));
    UStaticMesh* Plate = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    Sleeve->SetStaticMesh(Plate);
    TestTrue(TEXT("A part with few points counts as its box beside a finer one"), At(Root, FVector::ZeroVector, AtSleeve).Equals(FVector(300.0, -150.0, 60.0), 1.0));
    const FBladeLine InSleeve{ FVector(300.0, -120.0, 60.0), FVector(300.0, -200.0, 60.0) };
    TestTrue(TEXT("and shows the corner to the attacker when the blade is inside"), At(Root, FVector::ZeroVector, InSleeve).Equals(FVector(250.0, -150.0, 60.0), 1.0));
    Sleeve->SetStaticMesh(Shape->GetStaticMesh());
    Sleeve->SetVisibility(false);
    TestTrue(TEXT("but none that is hidden"), At(Root, FVector::ZeroVector, AtSleeve).Equals(Beside, 12.0));
    Shape->SetVisibility(false);
    TestTrue(TEXT("When nothing is seen any more, what was there"), At(Root, FVector::ZeroVector, AtSleeve).Equals(FVector(300.0, -151.0, 60.0), 12.0));
    AActor* Stranger = World->SpawnActor<AActor>();
    UStaticMeshComponent* Weapon = NewObject<UStaticMeshComponent>(Stranger);
    Weapon->SetStaticMesh(Shape->GetStaticMesh());
    Weapon->RegisterComponent();
    Weapon->AttachToComponent(Root, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
    Weapon->SetRelativeLocation(FVector(0.0, -120.0, 0.0));
    TestTrue(TEXT("What somebody else hangs on it is not the body"), At(Root, FVector::ZeroVector, AtSleeve).Equals(FVector(300.0, -151.0, 60.0), 12.0));

    // Clothes may have a mesh for their root, and it may be hidden.
    AActor* Clothes = World->SpawnActor<AActor>();
    const auto Wear = [&](USceneComponent* On, const FVector Place)
    {
        UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(Clothes);
        Part->SetStaticMesh(Shape->GetStaticMesh());
        Part->SetupAttachment(On);
        Part->SetRelativeLocation(Place);
        Part->RegisterComponent();
        return Part;
    };
    UStaticMeshComponent* Coat = Wear(nullptr, FVector(300.0, 0.0, 50.0));
    Clothes->SetRootComponent(Coat);
    UStaticMeshComponent* Belt = Wear(Coat, FVector(0.0, -200.0, 0.0));
    TestTrue(TEXT("The parts on a root that is a mesh itself"), At(Coat, FVector::ZeroVector, AtSleeve).Equals(FVector(300.0, -151.0, 60.0), 12.0));
    Coat->SetVisibility(false);
    TestTrue(TEXT("and only they when it is hidden"), At(Coat, FVector::ZeroVector, {}).Y < -140.0);
    Wear(Belt, FVector(0.0, 200.0, 0.0));
    TestTrue(TEXT("A mesh inside an actor is the body without what it carries"), At(Belt, FVector::ZeroVector, {}).Y < -140.0);

    // A body with bones, as it is posed now.
    USkeletalMeshComponent* Figure = NewObject<USkeletalMeshComponent>(Actor);
    Figure->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/Tutorial/SubEditors/TutorialAssets/Character/TutorialTPP.TutorialTPP")));
    Figure->RegisterComponent();
    for (const FRotator Turn : { FRotator::ZeroRotator, FRotator(0.0, 70.0, 0.0), FRotator(-90.0, 0.0, 0.0) })
    {
        Figure->SetWorldTransform(FTransform(Turn, FVector(300.0, 100.0, 20.0)));
        Figure->RefreshBoneTransforms();
        for (const FName Bone : { FName(TEXT("hand_r")), FName(TEXT("foot_l")), FName(TEXT("head")) })
        {
            const FVector Place = Figure->GetSocketLocation(Bone);
            const FVector Hit = At(Figure, FVector::ZeroVector, FBladeLine{ Place + FVector(0.0, 0.0, 1.0), Place });
            TestTrue(FString::Printf(TEXT("%s, turned %s: %.1f cm beside it"), *Bone.ToString(), *Turn.ToCompactString(), FVector::Dist(Hit, Place)), FVector::Dist(Hit, Place) < 15.0);
        }
    }
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}
}

#endif
