#include "ArenaStandIns.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "CombatArena.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"

namespace RoadsOfJade::ArenaStandInsTests
{
constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

// Engine meshes take the place of local models, so the test needs none.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaStandInsTest, "RoadsOfJade.CombatArena.StandIns", TestFlags)

bool FArenaStandInsTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    const auto Yaw = [](const USceneComponent* Figure) { return Figure->GetComponentRotation().Yaw; };

    UArenaStandIns* StandIns = NewObject<UArenaStandIns>();
    AArenaFigures* Figures = World->SpawnActor<AArenaFigures>();
    Figures->Show(*StandIns);
    TestFalse(TEXT("An empty set replaces nothing"), Figures->HasPlayer() || Figures->HasOpponent());
    StandIns->OpponentMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone"));
    Figures->Show(*StandIns);
    TestTrue(TEXT("One model is enough"), !Figures->HasPlayer() && Figures->HasOpponent());
    StandIns->PlayerMesh = LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/EditorMeshes/SkeletalMesh/DefaultSkeletalMesh.DefaultSkeletalMesh"));
    Figures->Show(*StandIns);
    TestTrue(TEXT("Both models"), Figures->HasPlayer() && Figures->HasOpponent());

    // Standing, the player faces the opponent; running, the way ahead.
    const FVector Foe(0.0, 500.0, -90.0);
    for (int32 Frame = 0; Frame < 60; ++Frame)
    {
        Figures->FollowPlayer(FVector(0.0, 0.0, -90.0), Foe, 1.0f, 0.016f);
    }
    TestEqual(TEXT("At rest towards the opponent"), Yaw(Figures->GetPlayer()), 90.0, 1.0);
    for (int32 Frame = 1; Frame <= 60; ++Frame)
    {
        Figures->FollowPlayer(FVector(-8.0 * Frame, 0.0, -90.0), Foe, 1.12f, 0.016f);
    }
    TestEqual(TEXT("Running where the player runs"), FMath::Abs(Yaw(Figures->GetPlayer())), 180.0, 1.0);
    TestEqual(TEXT("Exactly where the player is"), Figures->GetPlayer()->GetComponentLocation(), FVector(-480.0, 0.0, -90.0));
    TestEqual(TEXT("In the size of the fight, from the ground up"), Figures->GetPlayer()->GetComponentScale(), FVector(1.12), 0.001f);

    // The opponent appears in place, then slides to each step of the rules and disappears when defeated.
    TestFalse(TEXT("No opponent yet"), Figures->GetOpponent()->IsVisible());
    Figures->FollowOpponent(Foe, FVector(0.0, 0.0, -90.0), 0.016f);
    TestTrue(TEXT("Appears at once, facing its target"), Figures->GetOpponent()->IsVisible()
        && Figures->GetOpponent()->GetComponentLocation().Equals(Foe) && FMath::IsNearlyEqual(Yaw(Figures->GetOpponent()), -90.0, 0.1));
    const FVector Near(0.0, 250.0, -90.0);
    Figures->FollowOpponent(Near, FVector(0.0, 0.0, -90.0), 0.016f);
    const double OnTheWay = Figures->GetOpponent()->GetComponentLocation().Y;
    TestTrue(TEXT("Slides instead of jumping"), OnTheWay < 500.0 && OnTheWay > 250.0);
    for (int32 Frame = 0; Frame < 60; ++Frame)
    {
        Figures->FollowOpponent(Near, FVector(0.0, 0.0, -90.0), 0.016f);
    }
    TestTrue(TEXT("Arrives"), Figures->GetOpponent()->GetComponentLocation().Equals(Near, 1.0));
    Figures->FollowOpponent({}, FVector::ZeroVector, 0.016f);
    TestFalse(TEXT("A defeated opponent is gone"), Figures->GetOpponent()->IsVisible());

    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}
}

#endif
