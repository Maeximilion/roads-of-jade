#include "CombatArena.h"

#include "ArenaStandIns.h"
#include "Camera/CameraComponent.h"
#include "CombatHud.h"
#include "CombatHudText.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/GameViewportClient.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "InputCoreTypes.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UObject/ConstructorHelpers.h"
#include "UnrealClient.h"

using namespace RoadsOfJade;

DEFINE_LOG_CATEGORY_STATIC(LogCombatArena, Log, All);

namespace
{
const FName China(TEXT("China"));
const FName Hengdao(TEXT("Hengdao"));
const FName Ershu(TEXT("Ershu"));
constexpr int32 ArenaLevel = 12;
// Walking pace of the placeholder pawn; the unleashing doubles it through the server's speed.
constexpr float WalkCmPerSecond = 500.0f;
// The pawn and the box stand with their feet here.
constexpr double GroundZ = -90.0;
constexpr double OpponentDelaySeconds = 5.0;
constexpr double RestartDelaySeconds = 5.0;
constexpr double CheckStepSeconds = 0.5;
constexpr int32 CheckShotEvery = 2;
constexpr int32 CheckShotCount = 30;
// Its first fight draws a basic strike and then the skill several times in a row, so both attack signs show.
constexpr int32 CheckSeed = 25;
const FIntPoint OpponentSpawnCm(900, 0);

const TCHAR* const ShapeMaterialPath = TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial");

bool IsCheckRun()
{
    return FCString::Strifind(FCommandLine::Get(), TEXT("RojArenaCheck=")) != nullptr;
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

int32 RoadsOfJade::SpawnArenaOpponent(FCombatEncounter& Encounter, const int32 PlayerId, const int64 NowMs)
{
    // A fresh Unique each time: it has a skill to announce and fills the cord on a kill.
    // shortcut: each dead one keeps its 3 to 6 hour respawn, so an arena open that long shows extra Ershus;
    // replace with a reset of the same enemy once the arena outlives the placeholder.
    FSpawnZone Zone;
    Zone.Family = Ershu;
    Zone.Level = ArenaLevel;
    Zone.bUnique = true;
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
    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    Body->SetStaticMesh(Cylinder.Object);
    Body->SetRelativeScale3D(FVector(0.7, 0.7, 1.8));
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    RootComponent = Body;
    // A fixed camera behind and above; the mouse belongs to the HUD.
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(Body);
    Camera->SetUsingAbsoluteRotation(true);
    Camera->SetUsingAbsoluteScale(true);
    Camera->SetRelativeLocation(FVector(-1000.0 / 0.7, -420.0 / 0.7, 850.0 / 1.8));
    Camera->SetWorldRotation(FRotator(-34.0, 18.0, 0.0));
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
    const ACombatArenaMode* Arena = GetWorld()->GetAuthGameMode<ACombatArenaMode>();
    if (!Arena || !Arena->GetEncounter() || MoveInput.IsNearlyZero())
    {
        return;
    }
    const FCombatant* Player = Arena->GetEncounter()->Find(Arena->GetPlayerId());
    if (!Player || Player->IsDefeated())
    {
        return;
    }
    const float Speed = WalkCmPerSecond * Arena->GetEncounter()->GetMoveSpeedPercent(Player->Id) / 100.0f;
    const FVector2D Step = MoveInput.GetSafeNormal() * Speed * DeltaSeconds;
    AddActorWorldOffset(FVector(Step.X, Step.Y, 0.0));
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
    Light->GetComponent()->SetMobility(EComponentMobility::Movable);
    Light->GetComponent()->SetIntensity(6.0f);
    Opponent = SpawnPrimitive(Cube, FVector::ZeroVector, FVector(1.1, 1.1, 1.4), FLinearColor(0.8f, 0.15f, 0.08f));
    // -RojArenaStandIns=<object path>: a UArenaStandIns asset of this computer, usually in a content plugin outside the
    // repository that the engine switch -PLUGIN=<file> adds.
    FString Path;
    if (FParse::Value(FCommandLine::Get(), TEXT("RojArenaStandIns="), Path))
    {
        const UArenaStandIns* StandIns = LoadObject<UArenaStandIns>(nullptr, *Path);
        UE_CLOG(!StandIns, LogCombatArena, Warning, TEXT("No stand-ins at %s; the engine primitives stay"), *Path);
        if (StandIns)
        {
            ShowStandIns(*StandIns);
        }
    }
    StartFight(0);
    // Begin play only now: the controller reads the fight to set up its bars.
    Super::StartPlay();
}

void ACombatArenaMode::StartFight(const int32 Orbs)
{
    // Each fight draws its own skills; only the scripted check repeats the same one.
    Encounter = MakeUnique<FCombatEncounter>(GetBaseCombatRules(), GetChinaEncounterContent(),
        IsCheckRun() ? CheckSeed : static_cast<int32>(FPlatformTime::Cycles()));
    Encounter->AdvanceTo(GetNowMs());
    PlayerId = Encounter->AddPlayer(ArenaCharacter(), FIntPoint::ZeroValue);
    Encounter->SetOrbs(PlayerId, Orbs);
    Encounter->SetPotions(PlayerId, FName(TEXT("HealthPotion1")), 20);
    Encounter->SetPotions(PlayerId, FName(TEXT("HealthGrain")), 5);
    Encounter->SetPotions(PlayerId, FName(TEXT("VigorGrain")), 5);
    if (APlayerController* Controller = GetWorld()->GetFirstPlayerController(); Controller && Controller->GetPawn())
    {
        Controller->GetPawn()->SetActorLocation(FVector(0.0, 0.0, 0.0));
    }
    SpawnOpponent();
}

void ACombatArenaMode::SpawnOpponent()
{
    OpponentId = SpawnArenaOpponent(*Encounter, PlayerId, GetNowMs());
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
    APawn* Pawn = Controller ? Controller->GetPawn() : nullptr;
    if (!Figures || !Player || !Enemy || !Pawn)
    {
        return;
    }
    const FVector Ground(Pawn->GetActorLocation().X, Pawn->GetActorLocation().Y, GroundZ);
    const FVector EnemyGround(Enemy->PositionCm.X, Enemy->PositionCm.Y, GroundZ);
    if (Figures->HasPlayer())
    {
        Pawn->SetActorHiddenInGame(true);
        Figures->FollowPlayer(Ground, Enemy->IsDefeated() ? TOptional<FVector>() : EnemyGround, DeltaSeconds);
    }
    if (Figures->HasOpponent())
    {
        Opponent->SetActorHiddenInGame(true);
        Figures->FollowOpponent(Enemy->IsDefeated() ? TOptional<FVector>() : EnemyGround, Ground, DeltaSeconds);
    }
}

FVector ACombatArenaMode::GetCombatantLocation(const int32 Id) const
{
    const FCombatant* Combatant = Encounter ? Encounter->Find(Id) : nullptr;
    return Combatant ? FVector(Combatant->PositionCm.X, Combatant->PositionCm.Y, 0.0) : FVector::ZeroVector;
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
    // The world reports where the pawn walked; the rules interrupt casts and stand the player up.
    if (const APlayerController* Controller = GetWorld()->GetFirstPlayerController(); Controller && Controller->GetPawn())
    {
        Encounter->MoveCombatant(PlayerId, ToCm(Controller->GetPawn()->GetActorLocation()), Now);
    }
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
        Opponent->SetActorHiddenInGame(Enemy->IsDefeated());
        Opponent->SetActorLocation(FVector(Enemy->PositionCm.X, Enemy->PositionCm.Y, -20.0));
    }
    PlaceFigures(DeltaSeconds);
}

ECombatResult ACombatArenaMode::UseContent(const FName Content)
{
    return Encounter ? UseBarContent(*Encounter, PlayerId, Content, GetNowMs()) : ECombatResult::UnknownCaster;
}

ECombatResult ACombatArenaMode::Unleash()
{
    return Encounter ? Encounter->Unleash(PlayerId, GetNowMs()) : ECombatResult::UnknownCaster;
}

TArray<FName> ACombatArenaMode::GetWindowContent() const
{
    TArray<FName> Content = Encounter ? Encounter->GetAvailableAbilities(PlayerId) : TArray<FName>();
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
    if (FFileHelper::LoadFileToString(Text, *BarsFile))
    {
        Bars = FActionBars::Load(Text, Known, bDamaged);
        UE_CLOG(bDamaged, LogCombatArena, Warning, TEXT("Damaged parts of %s were reset"), *BarsFile);
    }
    else
    {
        // First start: the abilities on page F1, potions and guards on the own bar, as in the approved draft.
        int32 Main = 0;
        int32 Own = 0;
        for (const FName Content : Window)
        {
            const FCombatAbility* Ability = GetBaseCombatRules().FindAbility(Content);
            const bool bOwn = !Ability || Ability->SelfBuff.IncomingDamagePercent < 100;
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

    Hud = SNew(SCombatHud).Controller(this);
    if (UGameViewportClient* Viewport = GetWorld()->GetGameViewport())
    {
        Viewport->AddViewportWidgetContent(Hud.ToSharedRef(), 10);
    }
    if (FParse::Value(FCommandLine::Get(), TEXT("RojArenaCheck="), CheckFolder))
    {
        FString Settings;
        FParse::Value(FCommandLine::Get(), TEXT("RojArenaHud="), Settings);
        Bars.HudPercent = Settings.IsEmpty() ? 100 : FActionBars::SnapHudPercent(FCString::Atoi(*Settings));
        Bars.Arrangement = Settings.EndsWith(TEXT("B")) ? EHudArrangement::Centre : EHudArrangement::Classic;
    }
    FInputModeGameAndUI Mode;
    Mode.SetHideCursorDuringCapture(false);
    Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    SetInputMode(Mode);
}

void ACombatArenaController::EndPlay(const EEndPlayReason::Type Reason)
{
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

void ACombatArenaController::SaveBars() const
{
    FFileHelper::SaveStringToFile(Bars.Save(), *BarsFile);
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
    InputComponent->BindKey(EKeys::K, IE_Pressed, this, &ACombatArenaController::OnAbilityWindow);
}

void ACombatArenaController::PlayerTick(const float DeltaTime)
{
    Super::PlayerTick(DeltaTime);
    if (ACombatArenaPawn* Body = Cast<ACombatArenaPawn>(GetPawn()))
    {
        const auto Axis = [this](const FKey& Plus, const FKey& Minus)
        {
            return (IsInputKeyDown(Plus) ? 1.0 : 0.0) - (IsInputKeyDown(Minus) ? 1.0 : 0.0);
        };
        Body->MoveInput = bCheckRuns ? FVector2D(0.0, 1.0) : FVector2D(Axis(EKeys::W, EKeys::S), Axis(EKeys::D, EKeys::A));
    }
    if (!CheckFolder.IsEmpty() && GetWorld()->GetTimeSeconds() >= NextCheckStep)
    {
        NextCheckStep = GetWorld()->GetTimeSeconds() + CheckStepSeconds;
        RunCheckStep();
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
    // A plain fighter: guard against an announced skill, unleash on a full cord, otherwise open with fire and then cut.
    if (Foe && Foe->bWindingUp && !Foe->WindUpSkill.IsNone())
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
        // Only the plain cut once in reach, so the fight lasts long enough for the enemy's skill.
        const bool bNear = (Foe->PositionCm - Self->PositionCm).Size() < 280.0f;
        ServerUse(bNear ? FName(TEXT("HengdaoCut")) : FName(TEXT("FireBolt")));
    }
    // While the next opponent is awaited, the player runs a few steps to the side.
    bCheckRuns = CheckSteps >= 41 && CheckSteps < 45;
    // Late in the check both windows open, then the menu with a horizontal own bar and page F2; not saved.
    if (++CheckSteps == 46 && Hud.IsValid())
    {
        Hud->ToggleWindow(SCombatHud::EWindow::Abilities);
        Hud->ToggleWindow(SCombatHud::EWindow::Settings);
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
    UseSlot(Bars.KeySlot(bOwn ? EActionBar::Own : EActionBar::Main, KeyIndex));
}

void ACombatArenaController::OnPage(const FKey Key)
{
    const int32 Page = Key == EKeys::F1 ? 0 : Key == EKeys::F2 ? 1 : Key == EKeys::F3 ? 2 : 3;
    Bars.SetPage(Page);
    SaveBars();
}

void ACombatArenaController::Unleash()
{
    ServerUnleash();
}

void ACombatArenaController::OnAbilityWindow()
{
    if (Hud.IsValid())
    {
        Hud->ToggleWindow(SCombatHud::EWindow::Abilities);
    }
}

void ACombatArenaController::OnEscape()
{
    if (Hud.IsValid())
    {
        Hud->CloseTop();
    }
}

void ACombatArenaController::UseSlot(const FActionSlotRef Slot)
{
    const FName Content = Bars.Get(Slot);
    if (Content.IsNone())
    {
        if (Hud.IsValid())
        {
            Hud->Notice(CombatHudText::EmptySlot(), NAME_None);
        }
        return;
    }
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
