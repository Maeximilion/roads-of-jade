#include "ArenaStandIns.h"

#include "Animation/AnimSingleNodeInstance.h"
#include "Animation/BlendSpace.h"
#include "Components/PostProcessComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshSocket.h"
#include "Engine/TextureCube.h"

namespace
{
// A longer step in one frame is a restart or a new opponent, not a walk.
constexpr double JumpCm = 200.0;
constexpr float WalkingCmPerSecond = 15.0f;
constexpr float TurnRate = 10.0f;
// The rules move an enemy in one step per attack; the figure slides there quickly instead of jumping.
constexpr float SlideRate = 12.0f;

void Face(USceneComponent& Figure, const FVector& Direction, const float DeltaSeconds)
{
    if (!Direction.IsNearlyZero(1.0))
    {
        const FRotator Wanted(0.0, Direction.Rotation().Yaw, 0.0);
        Figure.SetWorldRotation(DeltaSeconds > 0.0f ? FMath::RInterpTo(Figure.GetComponentRotation(), Wanted, DeltaSeconds, TurnRate) : Wanted);
    }
}
}

AArenaFigures::AArenaFigures()
{
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    PlayerRoot = CreateDefaultSubobject<USceneComponent>(TEXT("PlayerRoot"));
    PlayerRoot->SetupAttachment(RootComponent);
    Player = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Player"));
    Player->SetupAttachment(PlayerRoot);
    Player->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Weapon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Weapon"));
    Weapon->SetupAttachment(Player);
    Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Blade = CreateDefaultSubobject<USceneComponent>(TEXT("Blade"));
    Blade->SetupAttachment(Weapon);
    // Effects take the size of the figure, not the scale that fits the model into its hand.
    Blade->SetUsingAbsoluteScale(true);
    OpponentRoot = CreateDefaultSubobject<USceneComponent>(TEXT("OpponentRoot"));
    OpponentRoot->SetupAttachment(RootComponent);
    OpponentRoot->SetVisibility(false);
    Opponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Opponent"));
    Opponent->SetupAttachment(OpponentRoot);
    Opponent->SetVisibility(false);
    Opponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Fill = CreateDefaultSubobject<USkyLightComponent>(TEXT("Fill"));
    Fill->SetupAttachment(RootComponent);
    Fill->SetMobility(EComponentMobility::Movable);
    Fill->SourceType = SLS_SpecifiedCubemap;
    Fill->bLowerHemisphereIsBlack = false;
    Fill->SetIntensity(1.0f);
    Exposure = CreateDefaultSubobject<UPostProcessComponent>(TEXT("Exposure"));
    Exposure->SetupAttachment(RootComponent);
    Exposure->Settings.bOverride_AutoExposureBias = true;
    Exposure->Settings.AutoExposureBias = -0.6f;
}

void AArenaFigures::Show(const UArenaStandIns& StandIns, const bool bLight)
{
    Fill->SetVisibility(bLight);
    Exposure->bEnabled = bLight;
    Fill->SetCubemap(LoadObject<UTextureCube>(nullptr, TEXT("/Engine/EngineResources/GrayLightTextureCube.GrayLightTextureCube")));
    Player->SetSkeletalMesh(StandIns.PlayerMesh);
    Player->SetRelativeTransform(StandIns.PlayerPlacement);
    if (StandIns.PlayerMesh && StandIns.PlayerMoves)
    {
#if WITH_EDITOR
        // A blend space made by a script has no segments between its samples; only the editor's window calculates them.
        StandIns.PlayerMoves->ResampleData();
#endif
        Player->PlayAnimation(StandIns.PlayerMoves, true);
    }
    const bool bHand = StandIns.PlayerMesh && Player->DoesSocketExist(StandIns.WeaponBone);
    UE_CLOG(StandIns.WeaponMesh && !bHand, LogTemp, Warning, TEXT("No weapon in the arena: the player's model has no bone %s"), *StandIns.WeaponBone.ToString());
    UStaticMesh* Sword = bHand ? StandIns.WeaponMesh.Get() : nullptr;
    Weapon->SetStaticMesh(Sword);
    BladeCm = 0.0f;
    if (Sword)
    {
        Weapon->AttachToComponent(Player, FAttachmentTransformRules::KeepRelativeTransform, StandIns.WeaponBone);
        Weapon->SetRelativeTransform(StandIns.WeaponPlacement);
        const UStaticMeshSocket* Base = Sword->FindSocket(TEXT("BladeBase"));
        const UStaticMeshSocket* Tip = Sword->FindSocket(TEXT("BladeTip"));
        const FVector From = Base ? Base->RelativeLocation : FVector::ZeroVector;
        const FVector Along = (Tip ? Tip->RelativeLocation : FVector(0.0, 0.0, Sword->GetBoundingBox().Max.Z)) - From;
        Blade->SetRelativeLocationAndRotation(From, FRotationMatrix::MakeFromXZ(Along, FVector::ForwardVector).ToQuat());
        BladeCm = static_cast<float>((Along * Weapon->GetComponentScale() / PlayerRoot->GetComponentScale()).Size());
    }
    Opponent->SetStaticMesh(StandIns.OpponentMesh);
    Opponent->SetRelativeTransform(StandIns.OpponentPlacement);
}

bool AArenaFigures::HasPlayer() const
{
    return Player->GetSkeletalMeshAsset() != nullptr;
}

bool AArenaFigures::HasOpponent() const
{
    return Opponent->GetStaticMesh() != nullptr;
}

void AArenaFigures::FollowPlayer(const FVector Ground, const TOptional<FVector>& LookAt, const float Scale, const float DeltaSeconds)
{
    const FVector Step = Ground - PlayerRoot->GetComponentLocation();
    const bool bJump = Step.Size2D() > JumpCm;
    const float Speed = bJump || DeltaSeconds <= 0.0f ? 0.0f : static_cast<float>(Step.Size2D() / DeltaSeconds);
    PlayerRoot->SetWorldLocation(Ground);
    PlayerRoot->SetWorldScale3D(FVector(Scale));
    Blade->SetWorldScale3D(FVector(Scale));
    if (Speed > WalkingCmPerSecond)
    {
        Face(*PlayerRoot, Step, DeltaSeconds);
    }
    else if (LookAt)
    {
        Face(*PlayerRoot, *LookAt - Ground, bJump ? 0.0f : DeltaSeconds);
    }
    if (UAnimSingleNodeInstance* Moves = Player->GetSingleNodeInstance())
    {
        // A larger figure takes longer steps, so its feet need the pace of a slower walk to stay on the ground.
        Moves->SetBlendSpacePosition(FVector(Speed / Scale, 0.0, 0.0));
    }
}

void AArenaFigures::FollowOpponent(const TOptional<FVector>& Ground, const FVector LookAt, const float DeltaSeconds)
{
    const bool bAppears = Ground.IsSet() && !OpponentRoot->IsVisible();
    if (Ground.IsSet() != OpponentRoot->IsVisible())
    {
        OpponentRoot->SetVisibility(Ground.IsSet(), true);
    }
    if (Ground)
    {
        OpponentRoot->SetWorldLocation(bAppears ? *Ground : FMath::VInterpTo(OpponentRoot->GetComponentLocation(), *Ground, DeltaSeconds, SlideRate));
        Face(*OpponentRoot, LookAt - *Ground, bAppears ? 0.0f : DeltaSeconds);
    }
}
