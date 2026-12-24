#include "CombatArena.h"

#include <utility>

#include "Algo/Transform.h"
#include "AudioDevice.h"
#include "ArenaPortrait.h"
#include "ArenaStandIns.h"
#include "Camera/CameraComponent.h"
#include "CombatEffects.h"
#include "CombatHud.h"
#include "CombatHudText.h"
#include "HitPoint.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/GameViewportClient.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputCoreTypes.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/App.h"
#include "Misc/CommandLine.h"
#include "Misc/CoreDelegates.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "RenderingThread.h"
#include "RHICommandList.h"
#include "Scalability.h"
#include "UObject/ConstructorHelpers.h"
#include "UnrealClient.h"
#include "SoundLevel.h"

using namespace RoadsOfJade;

DEFINE_LOG_CATEGORY_STATIC(LogCombatArena, Log, All);

namespace
{
const FName China(TEXT("China"));
const FName Hengdao(TEXT("Hengdao"));
const FName Ershu(TEXT("Ershu"));
constexpr int32 ArenaLevel = 12;
// The pawn and the box stand with their feet here.
constexpr double GroundZ = -90.0;
// The camera of the arena, no rule for the game's camera: behind the player and a little to the left, so that the
// player does not hide the opponent.
constexpr float CameraDefaultCm = 650.0f;
constexpr float CameraNearestCm = 300.0f;
constexpr float CameraFarthestCm = 1600.0f;
constexpr float CameraPitch = -20.0f;
constexpr float CameraSideDegrees = 32.0f;
// The visible body stands on the ground, 180 cm tall.
const FVector BodySize(0.7, 0.7, 1.8);
constexpr float UnleashedScale = 1.12f;
constexpr float GrowSeconds = 1.0f;
constexpr double OpponentDelaySeconds = 5.0;
constexpr double RestartDelaySeconds = 5.0;
constexpr double CheckStepSeconds = 0.5;
constexpr int32 CheckShotEvery = 2;
constexpr int32 TrialPractice = 5;
constexpr int32 TrialCounted = 10;
constexpr int32 TrialQuestions = 10;
// The last impact stays visible for a moment.
constexpr double TrialEndSeconds = 2.0;
constexpr int32 CheckShotCount = 30;
// Its first fight draws a light attack and then the heavy one three times in a row, so its signs and area show.
constexpr int32 CheckSeed = 150;
// With a road bandit a Champion that begins light and goes on heavy; an ordinary enemy shows no sign.
constexpr int32 OrdinaryCheckSeed = 144;
const FIntPoint OpponentSpawnCm(900, 0);

const TCHAR* const ShapeMaterialPath = TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial");

bool IsCheckRun()
{
    return FCString::Strifind(FCommandLine::Get(), TEXT("RojArenaCheck=")) || FCString::Strifind(FCommandLine::Get(), TEXT("RojArenaScene="));
}

// Every person starts with the same layout and settings, and leaves the saved ones alone.
bool IsTrial()
{
    return FCString::Strifind(FCommandLine::Get(), TEXT("RojArenaTrial=")) != nullptr;
}

FCharacterProfile ArenaCharacter()
{
    FCharacterProfile Character = FCharacterProfile::Create(China).GetValue();
    verify(Character.TryEquipWeapon(Hengdao));
    // The check fights at level 1, so its screenshots also reach low health.
    Character.Progress.Level = IsCheckRun() ? 1 : ArenaLevel;
    verify(Character.TrySetChinaMasteries({ { Hengdao, 1 } }, { { FName(TEXT("Fire")), 1 }, { FName(TEXT("Ice")), 1 } }));
    return Character;
}

FIntPoint ToCm(const FVector& Location)
{
    return FIntPoint(FMath::RoundToInt(Location.X), FMath::RoundToInt(Location.Y));
}
}

int32 RoadsOfJade::SpawnArenaOpponent(FCombatEncounter& Encounter, const int32 PlayerId, const int64 NowMs, const FName Family)
{
    // A fresh enemy each time. The Unique has a skill to announce and fills the cord on a kill; the others draw their tier.
    // shortcut: each dead one keeps its 3 to 6 hour respawn, so an arena open that long shows extra Ershus;
    // replace with a reset of the same enemy once the arena outlives the placeholder.
    FSpawnZone Zone;
    Zone.Family = Family;
    Zone.Level = ArenaLevel;
    Zone.bUnique = Family == Ershu;
    Zone.Candidates = { OpponentSpawnCm };
    const TArray<int32> Ids = Encounter.AddSpawnZone(Zone);
    const int32 OpponentId = Ids.IsEmpty() ? 0 : Ids[0];
    // Selected by ID: the cycle to the next enemy ends at 40 m, and the arena has no key to select it later.
    Encounter.SelectTarget(PlayerId, OpponentId, NowMs);
    return OpponentId;
}

ACombatArenaPawn::ACombatArenaPawn()
{
    PrimaryActorTick.bCanEverTick = true;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    // The camera hangs on the root, so the growing body does not move it.
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    Body->SetupAttachment(RootComponent);
    Body->SetStaticMesh(Cylinder.Object);
    Body->SetRelativeScale3D(BodySize);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    CameraCm = CameraDefaultCm;
    CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    CameraArm->SetupAttachment(RootComponent);
    CameraArm->SetUsingAbsoluteRotation(true);
    CameraArm->SetRelativeRotation(FRotator(CameraPitch, CameraSideDegrees, 0.0f));
    CameraArm->TargetArmLength = CameraCm;
    CameraArm->TargetOffset = FVector(0.0, 0.0, 40.0);
    CameraArm->bDoCollisionTest = false;
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(CameraArm, USpringArmComponent::SocketName);
}

void ACombatArenaPawn::Zoom(const int32 Steps)
{
    CameraCm = FMath::Clamp(CameraCm * FMath::Pow(0.88f, static_cast<float>(Steps)), CameraNearestCm, CameraFarthestCm);
}

void ACombatArenaPawn::BeginPlay()
{
    Super::BeginPlay();
    // A light body against the darker ground and the red opponent.
    UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(LoadObject<UMaterialInterface>(nullptr, ShapeMaterialPath), this);
    Material->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.75f, 0.85f, 0.8f));
    Body->SetMaterial(0, Material);
}

void ACombatArenaPawn::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    CameraArm->TargetArmLength = FMath::FInterpTo(CameraArm->TargetArmLength, CameraCm, DeltaSeconds, 10.0f);
    const ACombatArenaMode* Arena = GetWorld()->GetAuthGameMode<ACombatArenaMode>();
    const FCombatant* Player = Arena && Arena->GetEncounter() ? Arena->GetEncounter()->Find(Arena->GetPlayerId()) : nullptr;
    // Also after a defeat or a new fight, so the size always finds its way back.
    Growth = FMath::FInterpConstantTo(Growth, Player && Player->UnleashState == EUnleashState::Active ? 1.0f : 0.0f, DeltaSeconds, 1.0f / GrowSeconds);
    Body->SetRelativeScale3D(BodySize * GetBodyScale());
    Body->SetRelativeLocation(FVector(0.0, 0.0, GroundZ * (1.0 - GetBodyScale())));
    if (!Player || Player->IsDefeated())
    {
        return;
    }
    // The player faces a living target, and the camera turns to stay behind; without one it keeps its direction.
    const FCombatant* Foe = Player->TargetId.IsSet() ? Arena->GetEncounter()->Find(Player->TargetId.GetValue()) : nullptr;
    const FVector ToFoe = Foe ? Arena->GetCombatantLocation(Foe->Id) - GetActorLocation() : FVector::ZeroVector;
    if (Foe && !Foe->IsDefeated() && ToFoe.Size2D() > 50.0)
    {
        const FRotator Behind(CameraPitch, ToFoe.Rotation().Yaw + CameraSideDegrees, 0.0);
        CameraArm->SetWorldRotation(FMath::RInterpTo(CameraArm->GetComponentRotation(), Behind, DeltaSeconds, 3.0f));
    }
    const float Speed = GetBaseCombatRules().WalkCmPerSecond * Arena->GetEncounter()->GetMoveSpeedPercent(Player->Id) / 100.0f;
    if (MoveInput.IsNearlyZero())
    {
        // The server takes a step every 0.1 s; a little faster than it, the pawn glides after it without falling behind.
        const FVector Goal = Arena->GetCombatantLocation(Player->Id);
        if (!GetActorLocation().Equals(Goal, 1.0))
        {
            SetActorLocation(FMath::VInterpConstantTo(GetActorLocation(), Goal, DeltaSeconds, Speed * 1.1f));
        }
        return;
    }
    bWalked = true;
    const FVector2D Step = MoveInput.GetSafeNormal().GetRotated(CameraArm->GetComponentRotation().Yaw) * Speed * DeltaSeconds;
    AddActorWorldOffset(FVector(Step.X, Step.Y, 0.0));
}

float ACombatArenaPawn::GetBodyScale() const
{
    return FMath::Lerp(1.0f, UnleashedScale, FMath::SmoothStep(0.0f, 1.0f, Growth));
}

bool ACombatArenaPawn::TakeWalked()
{
    return std::exchange(bWalked, false);
}

ACombatArenaMode::ACombatArenaMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = ACombatArenaPawn::StaticClass();
    PlayerControllerClass = ACombatArenaController::StaticClass();
}

int64 ACombatArenaMode::GetNowMs() const
{
    return static_cast<int64>(GetWorld()->GetTimeSeconds() * 1000.0);
}

AActor* ACombatArenaMode::SpawnPrimitive(UStaticMesh* Mesh, const FVector Location, const FVector Scale, const FLinearColor Color)
{
    AStaticMeshActor* Actor = GetWorld()->SpawnActor<AStaticMeshActor>(Location, FRotator::ZeroRotator);
    UStaticMeshComponent* Component = Actor->GetStaticMeshComponent();
    Component->SetMobility(EComponentMobility::Movable);
    Component->SetStaticMesh(Mesh);
    Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Actor->SetActorScale3D(Scale);
    UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(ShapeMaterial, Actor);
    Material->SetVectorParameterValue(TEXT("Color"), Color);
    Component->SetMaterial(0, Material);
    return Actor;
}

void ACombatArenaMode::StartPlay()
{
    Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    ShapeMaterial = LoadObject<UMaterialInterface>(nullptr, ShapeMaterialPath);
    UStaticMesh* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
    SpawnPrimitive(Plane, FVector(0.0, 0.0, GroundZ), FVector(60.0, 60.0, 1.0), FLinearColor(0.07f, 0.08f, 0.065f));
    // One light from behind the camera so the faces turned to the player are lit.
    ADirectionalLight* Light = GetWorld()->SpawnActor<ADirectionalLight>(FVector::ZeroVector, FRotator(-50.0f, 210.0f, 0.0f));
    Light->GetLightComponent()->SetMobility(EComponentMobility::Movable);
    Light->GetLightComponent()->SetIntensity(6.0f);
    Opponent = SpawnPrimitive(Cube, FVector::ZeroVector, FVector(1.1, 1.1, 1.4), FLinearColor(0.8f, 0.15f, 0.08f));
    DangerArea = SpawnPrimitive(Cube, FVector::ZeroVector, FVector::OneVector, FLinearColor(1.0f, 0.45f, 0.03f));
    DangerArea->SetActorHiddenInGame(true);
    // -RojArenaStandIns=<object path>: a UArenaStandIns asset of this computer, usually in a content plugin outside the
    // repository that the engine switch -PLUGIN=<file> adds.
    FString Path;
    if (FString Family; FParse::Value(FCommandLine::Get(), TEXT("RojArenaOpponent="), Family))
    {
        const bool bKnown = GetChinaEncounterContent().FindFamily(FName(*Family)) != nullptr;
        UE_CLOG(!bKnown, LogCombatArena, Warning, TEXT("No enemy family %s; the opponent stays %s"), *Family, *OpponentFamily.ToString());
        OpponentFamily = bKnown ? FName(*Family) : OpponentFamily;
    }
    const UArenaStandIns* StandIns = nullptr;
    if (FParse::Value(FCommandLine::Get(), TEXT("RojArenaStandIns="), Path))
    {
        StandIns = LoadObject<UArenaStandIns>(nullptr, *Path);
        UE_CLOG(!StandIns, LogCombatArena, Warning, TEXT("No stand-ins at %s; the engine primitives stay"), *Path);
    }
    // Without models too, for its soft light: the camera turns, and the side away from the one light would be black.
    ShowStandIns(StandIns ? *StandIns : *GetDefault<UArenaStandIns>());
    FParse::Value(FCommandLine::Get(), TEXT("RojArenaOthers="), OtherCount);
    OtherCount = FMath::Clamp(OtherCount, 0, FArenaOthers::Most);
    UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    for (int32 Index = 0; Index < OtherCount; ++Index)
    {
        AArenaFigures* Other = OtherFigures.Add_GetRef(GetWorld()->SpawnActor<AArenaFigures>());
        Other->Show(StandIns ? *StandIns : *GetDefault<UArenaStandIns>(), false);
        OtherShapes.Add(SpawnPrimitive(Cylinder, FVector::ZeroVector, BodySize, FLinearColor(0.12f, 0.2f, 0.45f)));
        OtherShapes.Add(SpawnPrimitive(Cube, FVector::ZeroVector, FVector(0.6, 0.6, 1.2), FLinearColor(0.3f, 0.26f, 0.2f)));
        OtherShapes.Last(1)->SetActorHiddenInGame(Other->HasPlayer());
        OtherShapes.Last()->SetActorHiddenInGame(Other->HasOpponent());
    }
    // Among others the player can unleash at once, so that ten of them can be judged side by side.
    StartFight(OtherCount > 0 ? GetBaseCombatRules().Unleash.MaxOrbs : 0);
    // Begin play only now: the controller reads the fight to set up its bars.
    Super::StartPlay();
}

void ACombatArenaMode::StartFight(const int32 Orbs)
{
    // Each fight draws its own attacks; only the scripted check repeats the same one.
    Encounter = MakeUnique<FCombatEncounter>(GetBaseCombatRules(), GetChinaEncounterContent(),
        IsCheckRun() ? OpponentFamily == Ershu ? CheckSeed : OrdinaryCheckSeed : static_cast<int32>(FPlatformTime::Cycles()));
    Encounter->AdvanceTo(GetNowMs());
    PlayerId = Encounter->AddPlayer(ArenaCharacter(), FIntPoint::ZeroValue);
    Encounter->SetOrbs(PlayerId, Orbs);
    Encounter->SetAutoAttack(PlayerId, bAutoAttack, GetNowMs());
    Encounter->SetPotions(PlayerId, FName(TEXT("HealthPotion1")), 20);
    Encounter->SetPotions(PlayerId, FName(TEXT("HealthGrain")), 5);
    Encounter->SetPotions(PlayerId, FName(TEXT("VigorGrain")), 5);
    if (APlayerController* Controller = GetWorld()->GetFirstPlayerController(); Controller && Controller->GetPawn())
    {
        Controller->GetPawn()->SetActorLocation(FVector(0.0, 0.0, 0.0));
    }
    SpawnOpponent();
    Others.Join(*Encounter, ArenaCharacter(), OtherCount, GetNowMs());
    // The arena has no jobs: the switch only shows how a disguise looks. The real data comes with the job packages.
    Identities.Reset();
    if (FString Job; FParse::Value(FCommandLine::Get(), TEXT("RojArenaJob="), Job))
    {
        const ECharacterJob Own = Job == TEXT("Trader") ? ECharacterJob::Trader : Job == TEXT("Hunter") ? ECharacterJob::Hunter : ECharacterJob::Thief;
        Identities.Add(PlayerId, { TEXT("Fixture"), TEXT("Fixture guild"), Own, TEXT("Grey Heron"), 3 });
        const TCHAR* Aliases[] = { TEXT("Ash Fox"), TEXT("Quiet Bell"), TEXT("Ninth Reed") };
        for (int32 Index = 0; Index < Others.Get().Num(); ++Index)
        {
            Identities.Add(Others.Get()[Index].PlayerId, { TEXT("Fixture"), TEXT("Fixture guild"),
                static_cast<ECharacterJob>(1 + Index % 3), Aliases[Index % 3], 1 });
        }
    }
}

void ACombatArenaMode::SpawnOpponent()
{
    OpponentId = SpawnArenaOpponent(*Encounter, PlayerId, GetNowMs(), OpponentFamily);
    NextOpponentAt = -1.0;
}

void ACombatArenaMode::ShowStandIns(const UArenaStandIns& StandIns)
{
    Figures = Figures ? Figures : TObjectPtr<AArenaFigures>(GetWorld()->SpawnActor<AArenaFigures>());
    Figures->Show(StandIns);
}

void ACombatArenaMode::PlaceFigures(const float DeltaSeconds)
{
    const FCombatant* Player = Encounter->Find(PlayerId);
    const FCombatant* Enemy = Encounter->Find(OpponentId);
    const APlayerController* Controller = GetWorld()->GetFirstPlayerController();
    ACombatArenaPawn* Pawn = Controller ? Cast<ACombatArenaPawn>(Controller->GetPawn()) : nullptr;
    if (!Figures || !Player || !Enemy || !Pawn)
    {
        return;
    }
    const FVector Ground(Pawn->GetActorLocation().X, Pawn->GetActorLocation().Y, GroundZ);
    const FVector EnemyGround(Enemy->PositionCm.X, Enemy->PositionCm.Y, GroundZ);
    if (Figures->HasPlayer())
    {
        Pawn->SetActorHiddenInGame(true);
        Figures->FollowPlayer(Ground, Enemy->IsDefeated() ? TOptional<FVector>() : EnemyGround, Pawn->GetBodyScale(), DeltaSeconds);
    }
    if (Figures->HasOpponent())
    {
        // The local model is an Ershu; another family keeps the box.
        const bool bBox = OpponentFamily != Ershu;
        Opponent->SetActorHiddenInGame(!bBox || !StandsOpponent());
        Figures->FollowOpponent(bBox || !StandsOpponent() ? TOptional<FVector>() : EnemyGround, Ground, DeltaSeconds);
    }
}

bool ACombatArenaMode::StandsOpponent() const
{
    const FCombatant* Enemy = Encounter ? Encounter->Find(OpponentId) : nullptr;
    return Enemy && (!Enemy->IsDefeated() || (Figures && Figures->GetToHit() > 0.0f));
}

TOptional<FShownName> ACombatArenaMode::GetShownName(const int32 Id, const int32 ViewerId) const
{
    const FCharacterIdentity* Who = Identities.Find(Id);
    return Who ? RoadsOfJade::GetShownName(*Who, Id == ViewerId) : TOptional<FShownName>();
}

FVector ACombatArenaMode::GetCombatantLocation(const int32 Id) const
{
    const FCombatant* Combatant = Encounter ? Encounter->Find(Id) : nullptr;
    return Combatant ? FVector(Combatant->PositionCm.X, Combatant->PositionCm.Y, 0.0) : FVector::ZeroVector;
}

const AArenaFigures* ACombatArenaMode::FindFigures(const int32 Id) const
{
    const int32 Index = Others.Get().IndexOfByPredicate([Id](const FArenaOthers::FOther& Other) { return Other.PlayerId == Id; });
    return Id == PlayerId ? Figures.Get() : OtherFigures.IsValidIndex(Index) ? OtherFigures[Index].Get() : nullptr;
}

const USceneComponent* ACombatArenaMode::FindBody(const int32 Id) const
{
    // The local model that is shown, or else the arena's primitive.
    const AActor* Shape = nullptr;
    if (const AArenaFigures* Player = FindFigures(Id); Player && Player->HasPlayer())
    {
        // Clothes that replace the model are the body then.
        const AActor* Outfit = Player->GetPlayerMesh()->IsVisible() ? nullptr : Player->GetOutfit();
        return Outfit ? Outfit->GetRootComponent() : Player->GetPlayerMesh();
    }
    if (Id == PlayerId)
    {
        const APlayerController* Controller = GetWorld()->GetFirstPlayerController();
        Shape = Controller ? Controller->GetPawn() : nullptr;
    }
    else if (Id == OpponentId)
    {
        // Another family than the local model's keeps the box.
        if (Figures && Figures->HasOpponent() && OpponentFamily == Ershu)
        {
            return Figures->GetOpponent();
        }
        Shape = Opponent;
    }
    else if (const int32 Index = Others.Get().IndexOfByPredicate([Id](const FArenaOthers::FOther& Other) { return Other.PlayerId == Id || Other.TargetId == Id; }); OtherFigures.IsValidIndex(Index))
    {
        const bool bPlayer = Others.Get()[Index].PlayerId == Id;
        if (!bPlayer && OtherFigures[Index]->HasOpponent())
        {
            return OtherFigures[Index]->GetOpponent();
        }
        Shape = OtherShapes[2 * Index + (bPlayer ? 0 : 1)];
    }
    return Shape ? Shape->GetRootComponent() : nullptr;
}

TOptional<FVector> ACombatArenaMode::FindHitPoint(const int32 SourceId, const int32 TargetId, const bool bWeapon) const
{
    const AArenaFigures* Attacker = bWeapon ? FindFigures(SourceId) : nullptr;
    const USceneComponent* Blade = Attacker ? Attacker->GetBlade() : nullptr;
    TOptional<FBladeLine> Line;
    if (Blade)
    {
        // The outer half cuts.
        const FTransform& Place = Blade->GetComponentTransform();
        Line = FBladeLine{ Place.TransformPosition(FVector(0.55 * Attacker->GetBladeCm(), 0.0, 0.0)), Place.TransformPosition(FVector(Attacker->GetBladeCm(), 0.0, 0.0)) };
    }
    return RoadsOfJade::FindHitPoint(FindBody(TargetId), GetCombatantLocation(SourceId), Line);
}

float ACombatArenaMode::GetToHit(const int32 Id) const
{
    const AArenaFigures* Attacker = FindFigures(Id);
    return Attacker ? Attacker->GetToHit() : 0.0f;
}

void ACombatArenaMode::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!Encounter)
    {
        return;
    }
    const int64 Now = GetNowMs();
    const double Seconds = GetWorld()->GetTimeSeconds();
    // The world reports the steps of the player's input; the rules interrupt casts and stand the player up.
    const APlayerController* Controller = GetWorld()->GetFirstPlayerController();
    if (ACombatArenaPawn* Pawn = Controller ? Cast<ACombatArenaPawn>(Controller->GetPawn()) : nullptr; Pawn && Pawn->TakeWalked())
    {
        Encounter->MoveCombatant(PlayerId, ToCm(Pawn->GetActorLocation()), Now);
    }
    Others.Play(*Encounter, Now);
    Encounter->AdvanceTo(Now);

    // The reward system decides each kill once.
    for (const FKillRecord& Kill : Encounter->GetKills())
    {
        if (!Kill.bRewardsDecided)
        {
            Encounter->GrantKillRewards(Kill.EnemyId, Kill.Life);
        }
    }

    const FCombatant* Enemy = Encounter->Find(OpponentId);
    if (Enemy && Enemy->IsDefeated() && NextOpponentAt < 0.0)
    {
        NextOpponentAt = Seconds + OpponentDelaySeconds;
    }
    if (NextOpponentAt >= 0.0 && Seconds >= NextOpponentAt)
    {
        SpawnOpponent();
    }
    // Look both up only now: a spawn grows the encounter's combatant array and moves its elements.
    Enemy = Encounter->Find(OpponentId);
    const FCombatant* Player = Encounter->Find(PlayerId);
    if (Player && Player->IsDefeated() && RestartAt < 0.0)
    {
        RestartAt = Seconds + RestartDelaySeconds;
    }
    if (RestartAt >= 0.0 && Seconds >= RestartAt)
    {
        RestartAt = -1.0;
        StartFight(Player ? Player->Orbs : 0);
        return;
    }

    if (Opponent && Enemy)
    {
        Opponent->SetActorLocation(FVector(Enemy->PositionCm.X, Enemy->PositionCm.Y, -20.0));
    }
    if (DangerArea && Enemy)
    {
        // shortcut: lanes only, the one shape a Unique has today; a circle needs its own mesh.
        const bool bShown = bDangerPlaceholder && SCombatHud::IsAnnounced(*Enemy) && Enemy->Attack->Area == EAttackArea::Lane;
        DangerArea->SetActorHiddenInGame(!bShown);
        if (bShown)
        {
            const FVector From(Enemy->AreaFromCm.X, Enemy->AreaFromCm.Y, GroundZ);
            const FVector To(Enemy->AreaToCm.X, Enemy->AreaToCm.Y, GroundZ);
            DangerArea->SetActorLocationAndRotation((From + To) * 0.5, (To - From).Rotation());
            DangerArea->SetActorScale3D(FVector(Enemy->Attack->LengthCm, 2.0 * Enemy->Attack->HalfWidthCm, 2.0) / 100.0);
        }
    }
    MoveFigures();
    if (Opponent)
    {
        Opponent->SetActorHiddenInGame(!StandsOpponent());
    }
    PlaceFigures(DeltaSeconds);
    PlaceOthers(DeltaSeconds);
}

void ACombatArenaMode::MoveFigures()
{
    TArray<FCombatCue> Cues;
    Blows.Read(*Encounter, Cues);
    const auto Move = [&](AArenaFigures* Shown, const int32 Id, const int32 TargetId)
    {
        if (Shown)
        {
            Shown->React(Cues, Id, TargetId);
            Shown->Take(GetStance(*Encounter, Id, TargetId));
            Shown->ExpectBlow(GetComingBlow(*Encounter, Id, GetNowMs()));
        }
    };
    Move(Figures, PlayerId, OpponentId);
    for (int32 Index = 0; Index < OtherFigures.Num(); ++Index)
    {
        Move(OtherFigures[Index], Others.Get()[Index].PlayerId, Others.Get()[Index].TargetId);
    }
}

void ACombatArenaMode::PlaceOthers(const float DeltaSeconds)
{
    for (int32 Index = 0; Index < OtherFigures.Num(); ++Index)
    {
        const FArenaOthers::FOther& Other = Others.Get()[Index];
        AArenaFigures& Shown = *OtherFigures[Index];
        const FVector At = GetCombatantLocation(Other.PlayerId) + FVector(0.0, 0.0, GroundZ);
        const FVector TargetAt = GetCombatantLocation(Other.TargetId) + FVector(0.0, 0.0, GroundZ);
        const bool bUnleashed = Encounter->Find(Other.PlayerId)->UnleashState == EUnleashState::Active;
        const float Scale = FMath::FInterpConstantTo(static_cast<float>(Shown.GetPlayer()->GetComponentScale().X), bUnleashed ? UnleashedScale : 1.0f,
            DeltaSeconds, (UnleashedScale - 1.0f) / GrowSeconds);
        Shown.FollowPlayer(At, TargetAt, Scale, DeltaSeconds);
        Shown.FollowOpponent(Shown.HasOpponent() ? TargetAt : TOptional<FVector>(), At, DeltaSeconds);
        OtherShapes[2 * Index]->SetActorLocation(At - FVector(0.0, 0.0, GroundZ * Scale));
        OtherShapes[2 * Index]->SetActorScale3D(BodySize * Scale);
        OtherShapes[2 * Index + 1]->SetActorLocation(TargetAt + FVector(0.0, 0.0, 60.0));
    }
}

ECombatResult ACombatArenaMode::UseContent(const FName Content)
{
    return Encounter ? UseBarContent(*Encounter, PlayerId, Content, GetNowMs()) : ECombatResult::UnknownCaster;
}

ECombatResult ACombatArenaMode::Unleash()
{
    return Encounter ? Encounter->Unleash(PlayerId, GetNowMs()) : ECombatResult::UnknownCaster;
}

ECombatResult ACombatArenaMode::CancelAction()
{
    return Encounter ? Encounter->CancelCast(PlayerId, GetNowMs()) : ECombatResult::UnknownCaster;
}

void ACombatArenaMode::SetAutoAttack(const bool bEnabled)
{
    bAutoAttack = bEnabled;
    if (Encounter)
    {
        Encounter->SetAutoAttack(PlayerId, bEnabled, GetNowMs());
    }
}

TArray<FName> ACombatArenaMode::GetWindowContent() const
{
    TArray<FName> Content{ RoadsOfJade::AttackAction };
    Content.Append(Encounter ? Encounter->GetAvailableAbilities(PlayerId) : TArray<FName>());
    if (const FCombatant* Player = Encounter ? Encounter->Find(PlayerId) : nullptr)
    {
        for (const TPair<FName, int32>& Potion : Player->Potions)
        {
            Content.Add(Potion.Key);
        }
    }
    Content.Add(RoadsOfJade::SitAction);
    return Content;
}

ACombatArenaController::ACombatArenaController()
    : BarsFile(FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("CombatArena"), TEXT("ActionBars.json")))
{
    bShowMouseCursor = true;
}

const ACombatArenaMode* ACombatArenaController::GetArena() const
{
    return GetWorld() ? GetWorld()->GetAuthGameMode<ACombatArenaMode>() : nullptr;
}

void ACombatArenaController::BeginPlay()
{
    Super::BeginPlay();
    if (!IsLocalController())
    {
        return;
    }
    const ACombatArenaMode* Arena = GetArena();
    const TArray<FName> Window = Arena ? Arena->GetWindowContent() : TArray<FName>();
    const TSet<FName> Known(Window);
    FString Text;
    bool bDamaged = false;
    // The check always shows the first layout, whatever this computer has saved.
    if (!IsCheckRun() && !IsTrial() && FFileHelper::LoadFileToString(Text, *BarsFile))
    {
        Bars = FActionBars::Load(Text, Known, bDamaged);
        UE_CLOG(bDamaged, LogCombatArena, Warning, TEXT("Damaged parts of %s were reset"), *BarsFile);
    }
    else
    {
        FirstLayout();
    }

    Hud = SNew(SCombatHud).Controller(this);
    if (UGameViewportClient* Viewport = GetWorld()->GetGameViewport())
    {
        Viewport->AddViewportWidgetContent(Hud.ToSharedRef(), 10);
    }
    if (FString Path; ACombatEffects::RunsIn(GetNetMode()) && FParse::Value(FCommandLine::Get(), TEXT("RojArenaEffects="), Path))
    {
        UCombatEffectSet* Set = LoadObject<UCombatEffectSet>(nullptr, *Path);
        UE_CLOG(!Set, LogCombatArena, Warning, TEXT("No combat effects at %s; the arena stays silent"), *Path);
        Effects = Set ? GetWorld()->SpawnActor<ACombatEffects>() : nullptr;
        if (Effects)
        {
            Effects->SetUp(Set);
            Effects->SetHitPoints([Arena = TWeakObjectPtr<const ACombatArenaMode>(GetArena())](const int32 SourceId, const int32 TargetId, const bool bWeapon)
            {
                return Arena.IsValid() ? Arena->FindHitPoint(SourceId, TargetId, bWeapon) : TOptional<FVector>();
            });
            AddTickPrerequisiteActor(GetWorld()->GetAuthGameMode());
        }
        if (ACombatArenaMode* Mode = Effects && Effects->ShowsDangerArea(TEXT("ErshuGlideStrike")) ? GetWorld()->GetAuthGameMode<ACombatArenaMode>() : nullptr)
        {
            Mode->HideDangerPlaceholder();
        }
        // -RojArenaWeapon=Fire+Plus7: why the blade glows. The server knows neither elements nor upgrades of a weapon yet.
        FString Reasons;
        FParse::Value(FCommandLine::Get(), TEXT("RojArenaWeapon="), Reasons);
        // -RojArenaWeaponStage=<1 to 5>: the stage of its element, for all players.
        int32 Stage = 0;
        FParse::Value(FCommandLine::Get(), TEXT("RojArenaWeaponStage="), Stage);
        const ACombatArenaMode* Place = GetArena();
        const AArenaFigures* Figures = Place ? Place->GetFigures() : nullptr;
        USceneComponent* Blade = Figures ? Figures->GetBlade() : nullptr;
        UE_CLOG(!Blade && !Reasons.IsEmpty(), LogCombatArena, Warning, TEXT("No blade can glow: the stand-ins hold no weapon"));
        if (Effects && Blade)
        {
            TArray<FString> Parts;
            Reasons.ParseIntoArray(Parts, TEXT("+"));
            TArray<FName> Names;
            Algo::Transform(Parts, Names, [](const FString& Part) { return FName(*Part); });
            const auto StrikeOf = [](const AArenaFigures& Shown)
            {
                return [Weak = TWeakObjectPtr<const AArenaFigures>(&Shown)] { return Weak.IsValid() ? Weak->GetBladeStrike() : FBladeStrike(); };
            };
            Effects->SetWeapon(Place->GetPlayerId(), Blade, Figures->GetBladeCm(), Names, Stage, Figures->GetPlayerMesh(), StrikeOf(*Figures));
            for (int32 Index = 0; Index < Place->GetOthers().Num(); ++Index)
            {
                const AArenaFigures& Other = *Place->GetOtherFigures()[Index];
                Effects->SetWeapon(Place->GetOthers()[Index].PlayerId, Other.GetBlade(), Other.GetBladeCm(), Names, Stage, Other.GetPlayerMesh(), StrikeOf(Other));
            }
        }
    }
    FParse::Value(FCommandLine::Get(), TEXT("RojArenaCheck="), CheckFolder);
    FParse::Value(FCommandLine::Get(), TEXT("RojArenaScene="), SceneSeconds);
    if (IsCheckRun())
    {
        FString Levels;
        FParse::Value(FCommandLine::Get(), TEXT("RojArenaEffectLevels="), Levels);
        for (int32 Index = 0; Index < FMath::Min(Levels.Len(), static_cast<int32>(EEffectSource::Count)); ++Index)
        {
            Bars.Effects.Levels[Index] = static_cast<EEffectLevel>(FMath::Clamp(Levels[Index] - TEXT('0'), 0, static_cast<int32>(EEffectLevel::Count) - 1));
        }
        FString Settings;
        FParse::Value(FCommandLine::Get(), TEXT("RojArenaHud="), Settings);
        Bars.HudPercent = Settings.IsEmpty() ? 100 : FActionBars::SnapHudPercent(FCString::Atoi(*Settings));
        Bars.Arrangement = Settings.EndsWith(TEXT("B")) ? EHudArrangement::Centre : EHudArrangement::Classic;
    }
    StartReadability();
    StartLevel();
    StartTrial();
    StateAutoAttack();
    FInputModeGameAndUI Mode;
    Mode.SetHideCursorDuringCapture(false);
    Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    SetInputMode(Mode);
}

void ACombatArenaController::StartLevel()
{
    FAudioDevice* Device = FParse::Value(FCommandLine::Get(), TEXT("RojArenaLevel="), LevelFile) ? GetWorld()->GetAudioDeviceRaw() : nullptr;
    UE_CLOG(!LevelFile.IsEmpty() && !Device, LogCombatArena, Error, TEXT("No sound to measure: there is no audio device"));
    if (!Device)
    {
        LevelFile.Reset();
        return;
    }
    // A window in the background would be silent.
    FApp::SetUnfocusedVolumeMultiplier(1.0f);
    Device->StartRecording(nullptr, 60.0f);
}

void ACombatArenaController::WriteLevel()
{
    FAudioDevice* Device = LevelFile.IsEmpty() ? nullptr : GetWorld()->GetAudioDeviceRaw();
    if (!Device)
    {
        return;
    }
    float Channels = 0.0f;
    float Rate = 0.0f;
    const Audio::FAlignedFloatBuffer& Samples = Device->StopRecording(nullptr, Channels, Rate);
    const FSoundLevel Level = MeasureLevel(Samples, FMath::RoundToInt32(Channels), Rate);
    const FString Text = FString::Printf(TEXT("peak %.1f dB, loudest 400 ms %.1f dB, %d samples at full scale or above, %.1f s, at most %d voices at once\n"),
        Level.PeakDb, Level.LoudestDb, Level.Overloaded, Rate > 0.0f && Channels > 0.0f ? Samples.Num() / (Rate * Channels) : 0.0f, MostVoices);
    const bool bWritten = FFileHelper::SaveStringToFile(Text, *LevelFile);
    UE_LOG(LogCombatArena, Display, TEXT("Sound: %s"), *Text);
    UE_CLOG(!bWritten, LogCombatArena, Error, TEXT("Cannot write %s"), *LevelFile);
}

void ACombatArenaController::StartReadability()
{
    if (!FParse::Value(FCommandLine::Get(), TEXT("RojArenaReadability="), ReadabilityFile))
    {
        return;
    }
    const bool bWritten = FFileHelper::SaveStringToFile(FString(), *ReadabilityFile, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM, &IFileManager::Get(), FILEWRITE_Append);
    UE_CLOG(!bWritten, LogCombatArena, Error, TEXT("Nothing is counted: %s cannot be written"), *ReadabilityFile);
    if (!bWritten)
    {
        ReadabilityFile.Reset();
        return;
    }
    FrameEnd = FCoreDelegates::OnEndFrame.AddUObject(this, &ACombatArenaController::OnFrameEnd);
}

void ACombatArenaController::StartTrial()
{
    if (!IsTrial())
    {
        return;
    }
    FParse::Value(FCommandLine::Get(), TEXT("RojArenaTrial="), TrialRun);
    const bool bKnown = TArray<FString>{ TEXT("Low"), TEXT("Large"), TEXT("Grey"), TEXT("Quiet"), TEXT("Muted"), TEXT("Crowd") }.Contains(TrialRun);
    if (!bKnown || ReadabilityFile.IsEmpty())
    {
        // Nobody should play a run that leaves no result.
        UE_LOG(LogCombatArena, Error, TEXT("No trial \"%s\": it is Low, Large, Grey, Quiet, Muted or Crowd and needs -RojArenaReadability=<file that can be written>"), *TrialRun);
        UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
        return;
    }
    const bool bLow = TrialRun == TEXT("Low");
    Bars.HudPercent = bLow ? 100 : 130;
    for (EEffectLevel& Level : Bars.Effects.Levels)
    {
        Level = bLow ? EEffectLevel::SignalsOnly : EEffectLevel::Standard;
    }
    if (TrialRun == TEXT("Crowd"))
    {
        // The raid sample of #27: the player's own effects full, those of the others strongly reduced.
        Bars.Effects.Levels[static_cast<int32>(EEffectSource::Own)] = EEffectLevel::Ultra;
        Bars.Effects.Levels[static_cast<int32>(EEffectSource::Others)] = EEffectLevel::SignalsOnly;
        Readability.StartOwnHits(TrialQuestions, static_cast<int32>(FPlatformTime::Cycles()));
    }
    OwnQuality = Scalability::GetQualityLevels();
    Scalability::FQualityLevels Quality;
    Quality.SetFromSingleQualityLevel(bLow ? 0 : 3);
    Scalability::SetQualityLevels(Quality);
    Readability.StartTrial(TrialPractice, TrialCounted);
    if (float Milliseconds = 0.0f; FParse::Value(FCommandLine::Get(), TEXT("RojArenaTrialReaction="), Milliseconds))
    {
        TrialReaction = Milliseconds / 1000.0;
        TrialRun += FString::Printf(TEXT(", scripted player %.0f ms"), Milliseconds);
    }
}

void ACombatArenaController::RunTrial(const double Now)
{
    if (Readability.IsTrialOver())
    {
        TrialEndsAt = TrialEndsAt < 0.0 ? Now + TrialEndSeconds : TrialEndsAt;
        if (Now >= TrialEndsAt)
        {
            UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
        }
        return;
    }
    const ACombatArenaMode* Arena = GetArena();
    const FCombatant* Self = Arena && Arena->GetEncounter() ? Arena->GetEncounter()->Find(Arena->GetPlayerId()) : nullptr;
    const FCombatant* Foe = Self && Self->TargetId.IsSet() ? Arena->GetEncounter()->Find(Self->TargetId.GetValue()) : nullptr;
    if (TrialReaction < 0.0 || !Foe)
    {
        return;
    }
    if (Readability.IsAsking() && Readability.GetAskingMs() >= TrialReaction * 1000.0)
    {
        Readability.AnswerOwnHit(Readability.IsAskedOwn());
    }
    const bool bSign = Foe->IsWindingUpHeavy();
    SignSeenAt = !bSign ? -1.0 : SignSeenAt < 0.0 ? Now : SignSeenAt;
    bCheckRuns = bSign && Now - SignSeenAt >= TrialReaction;
    // A step of its own ends the attack, so it attacks again once the danger is over.
    if (!bSign && !Foe->IsDefeated() && !Self->IsDefeated() && Self->AttackTargetId == 0)
    {
        ServerUse(AttackAction);
    }
}

void ACombatArenaController::MarkPress()
{
    // Without the count nobody would take the times out again.
    if (FrameEnd.IsValid())
    {
        PressedAt.Add(FPlatformTime::Seconds());
    }
}

void ACombatArenaController::OnFrameEnd()
{
    // The HUD has painted the answer in this frame. The mark runs through the render threads behind that picture.
    if (!PressedAt.IsEmpty())
    {
        ENQUEUE_RENDER_COMMAND(RojResponseTime)([Pressed = MoveTemp(PressedAt), Times = ResponseTimes](FRHICommandListImmediate& Commands)
        {
            Commands.EnqueueLambda([Pressed, Times](FRHICommandListImmediate&)
            {
                for (const double At : Pressed)
                {
                    Times->Enqueue((FPlatformTime::Seconds() - At) * 1000.0);
                }
            });
        });
        PressedAt.Reset();
    }
}

bool ACombatArenaController::WriteReadability()
{
    double Milliseconds = 0.0;
    while (ResponseTimes->Dequeue(Milliseconds))
    {
        Readability.AddResponse(Milliseconds);
    }
    if (const FString Rows = Readability.TakeRows(); !Rows.IsEmpty())
    {
        // Only now: at the start neither the window nor the quality settings are final.
        const auto Level = [this](const EEffectSource Source) { return static_cast<int32>(Bars.Effects[Source]); };
        const Scalability::FQualityLevels Quality = Scalability::GetQualityLevels();
        int32 Width = 0;
        int32 Height = 0;
        GetViewportSize(Width, Height);
        const ACombatArenaMode* Arena = GetArena();
        const FString Head = FString::Printf(TEXT("# %s%dx%d;HUD %d%%, %s;auto attack %s;numbers of others %s;effects own %d, group %d, others %d;effects quality %d, shadows %d;other players %d\n"),
            TrialRun.IsEmpty() ? TEXT("") : *(TEXT("trial ") + TrialRun + TEXT(";")), Width, Height, Bars.HudPercent,
            Bars.Arrangement == EHudArrangement::Centre ? TEXT("B") : TEXT("A"), Bars.bAutoAttack ? TEXT("on") : TEXT("off"), Bars.bOthersNumbers ? TEXT("on") : TEXT("off"),
            Level(EEffectSource::Own), Level(EEffectSource::Group), Level(EEffectSource::Others), Quality.EffectsQuality, Quality.ShadowQuality, Arena ? Arena->GetOthers().Num() : 0);
        UnwrittenRows += Head == ReadabilityHead ? FString() : Head;
        ReadabilityHead = Head;
        UnwrittenRows += Rows;
    }
    if (!UnwrittenRows.IsEmpty()
        && !FFileHelper::SaveStringToFile(UnwrittenRows, *ReadabilityFile, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM, &IFileManager::Get(), FILEWRITE_Append))
    {
        return false;
    }
    UnwrittenRows.Reset();
    return true;
}

void ACombatArenaController::EndPlay(const EEndPlayReason::Type Reason)
{
    if (OwnQuality)
    {
        // The engine saves the current quality on its own during the run, so the old one has to be saved again too.
        Scalability::SetQualityLevels(*OwnQuality);
        Scalability::SaveState(GGameUserSettingsIni);
    }
    WriteLevel();
    if (!ReadabilityFile.IsEmpty())
    {
        FCoreDelegates::OnEndFrame.Remove(FrameEnd);
        FlushRenderingCommands();
        WriteReadability();
        UnwrittenRows += TEXT("# ") + Readability.GetSummary() + TEXT("\n");
        const bool bWritten = WriteReadability();
        UE_CLOG(!bWritten, LogCombatArena, Error, TEXT("%s is in use; its last rows:\n%s"), *ReadabilityFile, *UnwrittenRows);
    }
    if (Hud.IsValid())
    {
        if (UGameViewportClient* Viewport = GetWorld()->GetGameViewport())
        {
            Viewport->RemoveViewportWidgetContent(Hud.ToSharedRef());
        }
        Hud.Reset();
    }
    Super::EndPlay(Reason);
}

UTextureRenderTarget2D* ACombatArenaController::GetPortrait(const bool bUnleashed) const
{
    return Portrait ? Portrait->GetPicture(bUnleashed) : nullptr;
}

double ACombatArenaController::GetFacing() const
{
    const ACombatArenaMode* Arena = GetArena();
    const AArenaFigures* Figures = Arena ? Arena->GetFigures() : nullptr;
    if (Figures && Figures->HasPlayer())
    {
        return Figures->GetPlayer()->GetComponentRotation().Yaw;
    }
    // The cylinder has no front; it looks where the camera does.
    return PlayerCameraManager ? PlayerCameraManager->GetCameraRotation().Yaw : 0.0;
}

void ACombatArenaController::FirstLayout()
{
    for (int32 Index = 0; Index < FActionBars::MainSlots; ++Index)
    {
        Bars.Clear({ EActionBar::Main, Index });
    }
    for (int32 Index = 0; Index < FActionBars::OwnSlots; ++Index)
    {
        Bars.Clear({ EActionBar::Own, Index });
    }
    Bars.SetPage(0);
    int32 Main = 0;
    int32 Own = 0;
    const ACombatArenaMode* Arena = GetArena();
    for (const FName Content : Arena ? Arena->GetWindowContent() : TArray<FName>())
    {
        const FCombatAbility* Ability = GetBaseCombatRules().FindAbility(Content);
        const bool bOwn = Content != RoadsOfJade::AttackAction && (!Ability || Ability->SelfBuff.IncomingDamagePercent < 100);
        if (!bOwn && Main < FActionBars::SlotsPerPage)
        {
            Bars.Assign({ EActionBar::Main, Main++ }, Content);
        }
        if (bOwn && Own < FActionBars::OwnSlots)
        {
            Bars.Assign({ EActionBar::Own, Own++ }, Content);
        }
    }
}

void ACombatArenaController::SaveBars() const
{
    if (!IsTrial())
    {
        FFileHelper::SaveStringToFile(Bars.Save(), *BarsFile);
    }
}

void ACombatArenaController::SetupInputComponent()
{
    Super::SetupInputComponent();
    for (const FKey& Key : { EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four, EKeys::Five, EKeys::Six, EKeys::Seven,
             EKeys::Eight, EKeys::Nine, EKeys::Zero })
    {
        InputComponent->BindKey(Key, IE_Pressed, this, &ACombatArenaController::OnDigit);
    }
    for (const FKey& Key : { EKeys::F1, EKeys::F2, EKeys::F3, EKeys::F4 })
    {
        InputComponent->BindKey(Key, IE_Pressed, this, &ACombatArenaController::OnPage);
    }
    InputComponent->BindKey(EKeys::Tab, IE_Pressed, this, &ACombatArenaController::Unleash);
    InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &ACombatArenaController::OnEscape);
    InputComponent->BindKey(EKeys::MouseScrollUp, IE_Pressed, this, &ACombatArenaController::OnWheel);
    InputComponent->BindKey(EKeys::MouseScrollDown, IE_Pressed, this, &ACombatArenaController::OnWheel);
    InputComponent->BindKey(EKeys::K, IE_Pressed, this, &ACombatArenaController::OnAbilityWindow);
    for (const FKey& Key : { EKeys::Y, EKeys::N })
    {
        InputComponent->BindKey(Key, IE_Pressed, this, &ACombatArenaController::OnAnswer);
    }
    for (const FKey& Key : { EKeys::Left, EKeys::Right, EKeys::Up, EKeys::Down, EKeys::Delete })
    {
        InputComponent->BindKey(Key, IE_Pressed, this, &ACombatArenaController::OnPick);
    }
}

void ACombatArenaController::PlayerTick(const float DeltaTime)
{
    // Before this frame's input and after the game mode: the figures learn of a blow first, so that its hit can wait for
    // their blade. What a key starts is therefore seen and heard one frame later.
    if (const ACombatArenaMode* Arena = GetArena(); Effects && Arena && Arena->GetEncounter() && PlayerCameraManager)
    {
        Effects->Follow(*Arena->GetEncounter(), Arena->GetPlayerId(), Bars.Effects, GetPawn() ? GetPawn()->GetRootComponent() : nullptr,
            PlayerCameraManager->GetCameraLocation(), GroundZ);
    }
    // Of the mixer, after the limits: a component still says that it plays when a limit has already refused it.
    if (const FAudioDevice* Device = LevelFile.IsEmpty() ? nullptr : GetWorld()->GetAudioDeviceRaw())
    {
        MostVoices = FMath::Max(MostVoices, Device->GetNumActiveSources());
    }
    Super::PlayerTick(DeltaTime);
    if (ACombatArenaPawn* Body = Cast<ACombatArenaPawn>(GetPawn()))
    {
        const auto Axis = [this](const FKey& Plus, const FKey& Minus)
        {
            return (IsInputKeyDown(Plus) ? 1.0 : 0.0) - (IsInputKeyDown(Minus) ? 1.0 : 0.0);
        };
        Body->MoveInput = bCheckRuns ? FVector2D(0.0, 1.0) : FVector2D(Axis(EKeys::W, EKeys::S), Axis(EKeys::D, EKeys::A));
    }
    if (const AArenaFigures* Figures = IsLocalController() && GetArena() ? GetArena()->GetFigures() : nullptr; Figures && (Portrait || Figures->HasPlayer()))
    {
        Portrait = Portrait ? Portrait : TObjectPtr<AArenaPortrait>(GetWorld()->SpawnActor<AArenaPortrait>());
        Portrait->Follow(*Figures->GetPlayerMesh(), Figures->GetOutfit());
    }
    if (const ACombatArenaMode* Arena = GetArena(); !ReadabilityFile.IsEmpty() && Arena && Arena->GetEncounter())
    {
        Readability.Read(*Arena->GetEncounter(), Arena->GetPlayerId());
        WriteReadability();
        if (!TrialRun.IsEmpty())
        {
            RunTrial(GetWorld()->GetTimeSeconds());
        }
    }
    if (IsCheckRun() && GetWorld()->GetTimeSeconds() >= NextCheckStep)
    {
        // On a fixed grid: slow pictures must not stretch the fight, or two effect levels would show different ones.
        NextCheckStep = (FMath::FloorToDouble(GetWorld()->GetTimeSeconds() / CheckStepSeconds) + 1.0) * CheckStepSeconds;
        RunCheckStep();
    }
}

void ACombatArenaController::ClickOpponent(const FCombatant& Foe)
{
    FVector2D Pixel;
    if (Hud.IsValid() && ProjectWorldLocationToScreen(FVector(Foe.PositionCm.X, Foe.PositionCm.Y, 0.0), Pixel))
    {
        const FGeometry Geometry = Hud->GetCachedGeometry();
        const FVector2D Point = Geometry.LocalToAbsolute(Pixel / Geometry.Scale);
        Hud->OnMouseButtonDown(Geometry, FPointerEvent(0, Point, Point, { EKeys::LeftMouseButton }, EKeys::LeftMouseButton, 0.0f, FModifierKeysState()));
    }
}

void ACombatArenaController::RunCheckStep()
{
    const ACombatArenaMode* Arena = GetArena();
    const FCombatant* Self = Arena && Arena->GetEncounter() ? Arena->GetEncounter()->Find(Arena->GetPlayerId()) : nullptr;
    const FCombatant* Foe = Self && Self->TargetId.IsSet() ? Arena->GetEncounter()->Find(Self->TargetId.GetValue()) : nullptr;
    if (!Self)
    {
        return;
    }
    // A plain fighter: guard against an announced skill, unleash on a full cord, otherwise open with fire and
    // then attack.
    if (Foe && Foe->IsWindingUpHeavy())
    {
        ServerUse(TEXT("HengdaoGuard"));
    }
    else if (Self->Orbs >= GetBaseCombatRules().Unleash.MaxOrbs && Self->UnleashState == EUnleashState::None)
    {
        // Three seconds later, so the full cord and its button are in the pictures too.
        if (++CheckFullSteps == 6)
        {
            ServerUnleash();
        }
    }
    else if (Foe && !Foe->IsDefeated())
    {
        // In reach a click starts the attack and now and then a cut hands back to it; late in the check the click comes
        // from afar, so the player walks up by itself.
        const bool bNear = CheckSteps > 45 || (Foe->PositionCm - Self->PositionCm).Size() < 280.0f;
        if (bNear && Self->AttackTargetId == 0 && !Self->bCasting && Self->UnleashState != EUnleashState::Channel)
        {
            ClickOpponent(*Foe);
        }
        else if (!bNear || CheckSteps % 8 == 0)
        {
            ServerUse(bNear ? FName(TEXT("HengdaoCut")) : FName(TEXT("FireBolt")));
        }
    }
    // A few steps to the side; the camera follows and a running attack ends.
    bCheckRuns = CheckSteps >= 41 && CheckSteps < 45;
    if (CheckFolder.IsEmpty())
    {
        ++CheckSteps;
        if (GetWorld()->GetTimeSeconds() >= SceneSeconds)
        {
            UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
        }
        return;
    }
    // Late in the check both windows open, then the menu with a horizontal own bar and page F2; not saved.
    if (++CheckSteps == 46 && Hud.IsValid())
    {
        Hud->ToggleWindow(SCombatHud::EWindow::Abilities);
        Hud->ToggleWindow(SCombatHud::EWindow::Settings);
    }
    if (CheckSteps > 46 && CheckSteps < 54 && Hud.IsValid())
    {
        // Again in every step, because the clicks of the check take the choice back.
        Hud->Pick({ 1, 0 });
    }
    if (CheckSteps == 54 && Hud.IsValid())
    {
        Hud->ToggleWindow(SCombatHud::EWindow::Abilities);
        Hud->ToggleWindow(SCombatHud::EWindow::Settings);
        Hud->ToggleMenu();
        Bars.Options.bVertical = false;
        Bars.SetPage(1);
    }
    if (CheckSteps % CheckShotEvery == 0)
    {
        FScreenshotRequest::RequestScreenshot(FPaths::Combine(CheckFolder, FString::Printf(TEXT("Arena%02d.png"), CheckShots)), true, false);
        if (++CheckShots > CheckShotCount)
        {
            UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
        }
    }
}

void ACombatArenaController::OnDigit(const FKey Key)
{
    if (IsInputKeyDown(EKeys::LeftControl) || IsInputKeyDown(EKeys::RightControl))
    {
        return;
    }
    static const FKey Digits[] = { EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four, EKeys::Five, EKeys::Six,
        EKeys::Seven, EKeys::Eight, EKeys::Nine, EKeys::Zero };
    int32 KeyIndex = INDEX_NONE;
    for (int32 Candidate = 0; Candidate < UE_ARRAY_COUNT(Digits); ++Candidate)
    {
        KeyIndex = Digits[Candidate] == Key ? Candidate : KeyIndex;
    }
    const bool bOwn = IsInputKeyDown(EKeys::LeftAlt) || IsInputKeyDown(EKeys::RightAlt);
    const FActionSlotRef Slot = Bars.KeySlot(bOwn ? EActionBar::Own : EActionBar::Main, KeyIndex);
    if (!Hud.IsValid() || !Hud->PlacePicked(Slot))
    {
        UseSlot(Slot);
    }
}

void ACombatArenaController::OnPage(const FKey Key)
{
    const int32 Page = Key == EKeys::F1 ? 0 : Key == EKeys::F2 ? 1 : Key == EKeys::F3 ? 2 : 3;
    Bars.SetPage(Page);
    SaveBars();
}

void ACombatArenaController::Unleash()
{
    MarkPress();
    ServerUnleash();
}

void ACombatArenaController::OnAbilityWindow()
{
    if (Hud.IsValid())
    {
        Hud->ToggleWindow(SCombatHud::EWindow::Abilities);
    }
}

void ACombatArenaController::OnAnswer(const FKey Key)
{
    Readability.AnswerOwnHit(Key == EKeys::Y);
}

void ACombatArenaController::OnPick(const FKey Key)
{
    if (Hud.IsValid() && Key == EKeys::Delete)
    {
        Hud->PickEmpty();
    }
    else if (Hud.IsValid())
    {
        Hud->Pick(FIntPoint((Key == EKeys::Right) - (Key == EKeys::Left), (Key == EKeys::Down) - (Key == EKeys::Up)));
    }
}

void ACombatArenaController::OnEscape()
{
    if (!Hud.IsValid() || !Hud->CloseTop())
    {
        ServerCancel();
    }
}

void ACombatArenaController::OnWheel(const FKey Key)
{
    if (ACombatArenaPawn* Body = Cast<ACombatArenaPawn>(GetPawn()))
    {
        Body->Zoom(Key == EKeys::MouseScrollUp ? 1 : -1);
    }
}

void ACombatArenaController::StateAutoAttack()
{
    ServerSetAutoAttack(Bars.bAutoAttack);
}

void ACombatArenaController::UseSlot(const FActionSlotRef Slot)
{
    const FName Content = Bars.Get(Slot);
    if (Content.IsNone())
    {
        MarkPress();
        if (Hud.IsValid())
        {
            Hud->Notice(CombatHudText::EmptySlot(), NAME_None);
        }
        return;
    }
    UseContent(Content);
}

void ACombatArenaController::UseContent(const FName Content)
{
    MarkPress();
    if (Hud.IsValid())
    {
        Hud->Pressed(Content);
    }
    ServerUse(Content);
}

void ACombatArenaController::ServerUse_Implementation(const FName Content)
{
    ACombatArenaMode* Arena = GetWorld()->GetAuthGameMode<ACombatArenaMode>();
    const ECombatResult Result = Arena ? Arena->UseContent(Content) : ECombatResult::UnknownCaster;
    if (Result != ECombatResult::Accepted)
    {
        ClientRefused(Content, static_cast<uint8>(Result));
    }
}

void ACombatArenaController::ServerCancel_Implementation()
{
    // Nothing to cancel is no refusal worth a word.
    if (ACombatArenaMode* Arena = GetWorld()->GetAuthGameMode<ACombatArenaMode>())
    {
        Arena->CancelAction();
    }
}

void ACombatArenaController::ServerSetAutoAttack_Implementation(const bool bEnabled)
{
    if (ACombatArenaMode* Arena = GetWorld()->GetAuthGameMode<ACombatArenaMode>())
    {
        Arena->SetAutoAttack(bEnabled);
    }
}

void ACombatArenaController::ServerUnleash_Implementation()
{
    ACombatArenaMode* Arena = GetWorld()->GetAuthGameMode<ACombatArenaMode>();
    const ECombatResult Result = Arena ? Arena->Unleash() : ECombatResult::UnknownCaster;
    if (Result != ECombatResult::Accepted)
    {
        ClientRefused(NAME_None, static_cast<uint8>(Result));
    }
}

void ACombatArenaController::ClientRefused_Implementation(const FName Content, const uint8 Reason)
{
    if (Hud.IsValid())
    {
        Hud->Refused(Content, static_cast<ECombatResult>(Reason));
    }
}
