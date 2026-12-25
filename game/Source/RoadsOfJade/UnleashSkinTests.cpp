#include "UnleashSkin.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "CombatEffects.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/AutomationTest.h"

namespace RoadsOfJade::UnleashSkinTests
{
constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FUnleashLightTest, "RoadsOfJade.CombatEffects.UnleashLight", TestFlags)

bool FUnleashLightTest::RunTest(const FString& Parameters)
{
    FUnleashTimes Times;
    const auto After = [&Times](const EUnleashState State, const double Seconds)
    {
        Times.Advance(State, 0.0);
        for (double Left = Seconds; Left > 0.0; Left -= 0.05)
        {
            Times.Advance(State, FMath::Min(Left, 0.05));
        }
        return GetSkinLight(Times);
    };
    TestFalse(TEXT("Nothing without an unleashing"), After(EUnleashState::None, 1.0).IsSeen());
    TestFalse(TEXT("Dark when the channel begins"), After(EUnleashState::Channel, 0.0).IsSeen());
    const FSkinLight Early = After(EUnleashState::Channel, 0.5);
    TestTrue(TEXT("The light rises"), Early.Load > 0.1f && Early.Load < 0.56f && Early.On == 0.0f);
    const FSkinLight Full = After(EUnleashState::Channel, 0.95);
    TestTrue(TEXT("up to the crown, then only the chest shines"), Full.Load == 1.0f && Full.Heart > 1.0f && Full.Glow < 0.35f && Full.On == 0.0f);
    const FSkinLight Beat = After(EUnleashState::Active, 0.0);
    TestTrue(TEXT("The change begins in the chest"), Beat.On > 0.0f && Beat.On < 0.2f && Beat.Heart > 2.0f);
    const FSkinLight Stays = After(EUnleashState::Active, 30.0);
    TestTrue(TEXT("and stays"), Stays.On == 1.0f && Stays.Rest == 1.0f && Stays.Load == 0.0f && Stays.Heart < 0.01f);
    const FSkinLight Fades = After(EUnleashState::None, 0.4);
    TestTrue(TEXT("At the end it fades"), Fades.On == 1.0f && Fades.Rest > 0.2f && Fades.Rest < 0.8f);
    TestFalse(TEXT("and is gone"), After(EUnleashState::None, 0.5).IsSeen() || Times.Channel.IsSet());

    const float Before = After(EUnleashState::Channel, 0.8).Load;
    const float Abort = After(EUnleashState::None, 0.1).Load;
    TestTrue(TEXT("An abort lets go of the light without a change"), Abort > 0.0f && Abort < Before && GetSkinLight(Times).On == 0.0f);
    TestTrue(TEXT("A new channel begins from the start"), After(EUnleashState::Channel, 0.0).Load == 0.0f && !Times.End.IsSet());
    TestFalse(TEXT("The abort is over soon"), After(EUnleashState::None, 0.4).IsSeen() || Times.Channel.IsSet());

    FHairView Hair;
    const FSkinLight Dark;
    FSkinLight Lit;
    Lit.On = 1.0f;
    Hair.Advance(Dark, true);
    TestTrue(TEXT("Only its own hair before the change"), Hair.bOwn && !Hair.bLit);
    for (int32 Picture = 0; Picture < 3; ++Picture)
    {
        Hair.Advance(Lit, true);
        TestTrue(TEXT("Both at first, because the lit one is drawn later"), Hair.bOwn && Hair.bLit);
    }
    Hair.Advance(Lit, true);
    TestTrue(TEXT("then the lit one alone"), !Hair.bOwn && Hair.bLit);
    Hair.Advance(Lit, false);
    TestFalse(TEXT("No lit strands while the figure wears other hair"), Hair.bLit);
    Hair.Advance(Lit, true);
    TestTrue(TEXT("and both again when the strands come back"), Hair.bOwn && Hair.bLit);
    Lit.Rest = 0.5f;
    for (int32 Picture = 0; Picture < 5; ++Picture)
    {
        Hair.Advance(Lit, true);
    }
    TestTrue(TEXT("Both while the light fades"), Hair.bOwn && Hair.bLit);

    const TArray<TPair<int32, double>> Crowd = { { 1, 900.0 }, { 2, 500.0 }, { 3, 100.0 }, { 4, 300.0 }, { 5, 200.0 } };
    TestEqual(TEXT("At Ultra the player and the three nearest others"), ChooseSkins(Crowd, 1, EEffectLevel::Ultra), TArray<int32>({ 3, 5, 4, 1 }));
    TestEqual(TEXT("below it only the player"), ChooseSkins(Crowd, 1, EEffectLevel::Standard), TArray<int32>({ 1 }));
    TestEqual(TEXT("or nobody"), ChooseSkins(Crowd, 9, EEffectLevel::SignalsOnly).Num(), 0);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FUnleashSkinTest, "RoadsOfJade.CombatEffects.UnleashSkin", TestFlags)

bool FUnleashSkinTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    AActor* Actor = World->SpawnActor<AActor>();
    USkeletalMeshComponent* Figure = NewObject<USkeletalMeshComponent>(Actor);
    Actor->SetRootComponent(Figure);
    Figure->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/Tutorial/SubEditors/TutorialAssets/Character/TutorialTPP.TutorialTPP")));
    Figure->RegisterComponent();
    Figure->RefreshBoneTransforms();
    UStaticMesh* Shape = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    const auto Hang = [&](AActor* Owner)
    {
        UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(Owner);
        Part->SetStaticMesh(Shape);
        Part->RegisterComponent();
        Part->AttachToComponent(Figure, FAttachmentTransformRules::KeepRelativeTransform);
        return Part;
    };
    UStaticMeshComponent* Weapon = Hang(Actor);
    UStaticMeshComponent* Belt = Hang(World->SpawnActor<AActor>());
    UStaticMeshComponent* Hidden = Hang(World->SpawnActor<AActor>());
    Hidden->SetVisibility(false);
    const FString Body = Figure->GetMaterialSlotNames()[0].ToString();
    const auto Overlay = [](const UMeshComponent* Mesh) { return Mesh->GetOverlayMaterial(true, 0); };

    UMaterial* Light = UMaterial::GetDefaultMaterial(MD_Surface);
    UCombatEffectSet* Set = NewObject<UCombatEffectSet>();
    Set->Skins.Add({ Body.Left(3), Light });
    Set->Skins.Add({ FString(), Light });
    FUnleashSkin Skin;
    Skin.PutOn(*Figure, *Set);
    Skin.Show(FSkinLight());
    const UMaterialInstanceDynamic* Shown = Cast<UMaterialInstanceDynamic>(Overlay(Figure));
    TestTrue(TEXT("The light lies on the figure"), Skin.IsOn() && Shown && Shown->Parent == Light);
    TestTrue(TEXT("and with the same material on what it wears"), Overlay(Belt) == Shown);
    TestTrue(TEXT("also on what is hidden now, so that it shines when the figure changes to it"), Overlay(Hidden) == Shown);
    TestNull(TEXT("not on the weapon"), Overlay(Weapon));
    Skin.TakeOff();
    TestTrue(TEXT("Nothing stays"), !Skin.IsOn() && !Overlay(Figure) && !Overlay(Belt) && !Overlay(Hidden));

    Set->Skins[0].Material = nullptr;
    Skin.PutOn(*Figure, *Set);
    TestTrue(TEXT("The first entry that fits counts, and without a material the slot stays dark"), !Overlay(Figure) && Overlay(Belt));
    Belt->GetOwner()->Destroy();
    Skin.Show(FSkinLight());
    Skin.TakeOff();
    TestFalse(TEXT("Clothes may go before the light does"), Skin.IsOn());

    const FVector From(10.0, 20.0, 30.0);
    const TArray<FVector> Joints = GetJoints(*Figure, From);
    TestTrue(TEXT("The joints from the place of the effect, first an arm, last the head"), Joints.Num() == 15
        && Joints[2].Equals(Figure->GetSocketLocation(TEXT("hand_l")) - From, 0.1) && Joints[14].Equals(Figure->GetSocketLocation(TEXT("head")) - From, 0.1));
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}
}

#endif
