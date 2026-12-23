#include "ArenaStandIns.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Animation/AnimSequence.h"
#include "Camera/CameraActor.h"
#include "CombatArena.h"
#include "CombatEffects.h"
#include "Engine/Engine.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/SkeletalMeshSocket.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshSocket.h"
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

    // A weapon in the hand: the cone is 1 m high around its origin, so 50 cm of it stand above the grip.
    StandIns->WeaponMesh = DuplicateObject(StandIns->OpponentMesh.Get(), nullptr);
    StandIns->WeaponPlacement = FTransform(FRotator(30.0, 40.0, 50.0), FVector(1.0, 2.0, 3.0), FVector(2.0));
    StandIns->PlayerPlacement.SetScale3D(FVector(1.5));
    AddExpectedMessage(TEXT("No weapon in the arena"), ELogVerbosity::Warning, EAutomationExpectedMessageFlags::Contains, 1);
    StandIns->WeaponBone = TEXT("FixtureNoBone");
    Figures->Show(*StandIns);
    TestNull(TEXT("No bone, no blade"), Figures->GetBlade());
    StandIns->WeaponBone = StandIns->PlayerMesh->GetRefSkeleton().GetBoneName(0);
    Figures->Show(*StandIns);
    if (!TestNotNull(TEXT("A blade"), Figures->GetBlade()))
    {
        return false;
    }
    const USceneComponent* Blade = Figures->GetBlade();
    const USceneComponent* Weapon = Blade->GetAttachParent();
    TestEqual(TEXT("The blade from the origin to the top"), Figures->GetBladeCm(), 150.0f, 0.1f);
    TestTrue(TEXT("It hangs on the bone as placed"), Weapon->GetAttachSocketName() == StandIns->WeaponBone
        && Weapon->GetRelativeTransform().Equals(StandIns->WeaponPlacement, 0.001));
    TestTrue(TEXT("It points to the tip and its top to the edge"), Blade->GetForwardVector().Equals(Weapon->GetUpVector(), 0.001)
        && Blade->GetUpVector().Equals(Weapon->GetForwardVector(), 0.001));
    for (const TPair<FName, double>& End : { TPair<FName, double>(TEXT("BladeBase"), 6.0), TPair<FName, double>(TEXT("BladeTip"), 70.0) })
    {
        UStaticMeshSocket* Socket = NewObject<UStaticMeshSocket>(StandIns->WeaponMesh);
        Socket->SocketName = End.Key;
        Socket->RelativeLocation = FVector(0.0, 0.0, End.Value);
        StandIns->WeaponMesh->AddSocket(Socket);
    }
    Figures->Show(*StandIns);
    TestEqual(TEXT("The sockets name its ends"), Figures->GetBladeCm(), 192.0f, 0.1f);
    TestTrue(TEXT("It starts at its base"), Blade->GetComponentLocation().Equals(Weapon->GetComponentTransform().TransformPosition(FVector(0.0, 0.0, 6.0)), 0.01));
    // A socket of the model can hold it too, and its scale shows in the length.
    StandIns->PlayerMesh = DuplicateObject(StandIns->PlayerMesh.Get(), nullptr);
    USkeletalMeshSocket* Hand = NewObject<USkeletalMeshSocket>(StandIns->PlayerMesh);
    Hand->SocketName = TEXT("FixtureHand");
    Hand->BoneName = StandIns->WeaponBone;
    Hand->RelativeScale = FVector(0.5);
    StandIns->PlayerMesh->GetMeshOnlySocketList().Add(Hand);
    StandIns->WeaponBone = Hand->SocketName;
    Figures->Show(*StandIns);
    TestEqual(TEXT("A scaled socket"), Figures->GetBladeCm(), 96.0f, 0.1f);

    // An outfit hangs on the model and goes with it; another one takes its place.
    const auto Outfits = [Figures]
    {
        TArray<AActor*> Actors;
        Figures->GetAttachedActors(Actors);
        return Actors;
    };
    StandIns->PlayerOutfit = ACameraActor::StaticClass();
    Figures->Show(*StandIns);
    Figures->Show(*StandIns);
    TestTrue(TEXT("One outfit on the model"), Outfits().Num() == 1 && Outfits()[0]->GetRootComponent()->GetAttachParent() == Figures->GetPlayerMesh());
    // Like a Blueprint, a plain actor has no root of its own while it is put on.
    StandIns->PlayerOutfit = AActor::StaticClass();
    Figures->Show(*StandIns);
    TestTrue(TEXT("An outfit without a root hangs there too"), Outfits().Num() == 1 && Outfits()[0] == Figures->GetOutfit());
    StandIns->PlayerOutfit = nullptr;
    Figures->Show(*StandIns);
    TestTrue(TEXT("Without one the model is seen"), Outfits().IsEmpty() && Figures->GetPlayerMesh()->GetVisibleFlag());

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
    TestEqual(TEXT("The blade's effects grow with the figure, not with the model's own scale"), Blade->GetComponentScale(), FVector(1.12), 0.001f);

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
    // Without a clip nothing strikes, but the opponent reacts: 1 is the player, 2 the opponent, 3 somebody else.
    const USceneComponent* Model = Figures->GetOpponent()->GetChildComponent(0);
    const auto Cue = [](const ECombatCue Kind, const TCHAR* Subject, const int32 Source, const int32 Target, const bool bWeapon = true)
    {
        FCombatCue Made;
        Made.Cue = Kind;
        Made.Subject = Subject;
        Made.SourceId = Source;
        Made.TargetId = Target;
        Made.Weapon = bWeapon ? FName(TEXT("Hengdao")) : NAME_None;
        return Made;
    };
    const auto Farthest = [&](const TArray<FCombatCue>& Cues)
    {
        Figures->React(Cues, 1, 2);
        double Pushed = 0.0;
        for (int32 Step = 0; Step < 120; ++Step)
        {
            Figures->FollowOpponent(Near, FVector(0.0, 0.0, -90.0), 0.016f);
            Pushed = FMath::Min(Pushed, Model->GetRelativeLocation().X);
        }
        TestTrue(TEXT("It stands again"), Model->GetRelativeLocation().Equals(FVector::ZeroVector, 0.5));
        return Pushed;
    };
    const TCHAR* Attack = TEXT("HengdaoBasic");
    const TCHAR* Cut = TEXT("HengdaoCut");
    const double Light = Farthest({ Cue(ECombatCue::Swing, Attack, 1, 2), Cue(ECombatCue::Hit, Attack, 1, 2) });
    TestTrue(TEXT("The attack moves it a little"), Light < -5.0 && Light > -15.0);
    TestTrue(TEXT("An ability with the weapon throws it back"), Farthest({ Cue(ECombatCue::Swing, Cut, 1, 2), Cue(ECombatCue::Hit, Cut, 1, 2) }) < -20.0);
    TestTrue(TEXT("Also right after the attack, in the same frame"), Farthest({ Cue(ECombatCue::Swing, Attack, 1, 2), Cue(ECombatCue::Hit, Attack, 1, 2),
        Cue(ECombatCue::Swing, Cut, 1, 2), Cue(ECombatCue::Hit, Cut, 1, 2) }) < -20.0);
    TestTrue(TEXT("A spell only moves it"), Farthest({ Cue(ECombatCue::Hit, TEXT("FireBolt"), 1, 2, false) }) > -15.0);
    TestEqual(TEXT("A hit on somebody else does nothing"), Farthest({ Cue(ECombatCue::Swing, Cut, 1, 3), Cue(ECombatCue::Hit, Cut, 1, 3) }), 0.0, 0.01);

    // With a clip the opponent gives way when the blade lands; a spell needs none.
    FArenaStrike Strike;
    Strike.Hit = 0.5f;
    Strike.End = 0.7f;
    StandIns->PlayerStrikes = NewObject<UAnimSequence>();
    StandIns->Strikes = { Strike };
    Figures->Show(*StandIns);
    const auto Pushed = [&](const TArray<FCombatCue>& Cues, const int32 Steps)
    {
        Figures->React(Cues, 1, 2);
        for (int32 Step = 0; Step < Steps; ++Step)
        {
            Figures->FollowOpponent(Near, FVector(0.0, 0.0, -90.0), 0.016f);
        }
        return Model->GetRelativeLocation().X < -0.5;
    };
    TestFalse(TEXT("The blade is on its way"), Pushed({ Cue(ECombatCue::Swing, Cut, 1, 2), Cue(ECombatCue::Hit, Cut, 1, 2) }, 2));
    TestTrue(TEXT("and tells so"), Figures->GetToHit() > 0.0f);
    TestTrue(TEXT("It lands"), Pushed({}, 3));
    Pushed({}, 120);
    TestTrue(TEXT("A spell hits at once"), Pushed({ Cue(ECombatCue::Hit, TEXT("FireBolt"), 1, 2, false) }, 1));

    Figures->FollowOpponent({}, FVector::ZeroVector, 0.016f);
    TestFalse(TEXT("A defeated opponent is gone"), Figures->GetOpponent()->IsVisible());

    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}
}

#endif
