#pragma once

#include "CoreMinimal.h"
#include "ActionBars.h"
#include "ArenaOthers.h"
#include "CombatEffects.h"
#include "CombatRules.h"
#include "Containers/Queue.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "ReadabilityLog.h"
#include "Scalability.h"
#include "ShownName.h"
#include "CombatArena.generated.h"

class AArenaFigures;
class AArenaPortrait;
class UTextureRenderTarget2D;
class ACombatEffects;
class SCombatHud;
class UArenaStandIns;
class UCameraComponent;
class USpringArmComponent;
class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

namespace RoadsOfJade
{
// Adds a fresh opponent and makes it the player's target, however far away the player is; returns its ID, 0 for an
// unknown family.
int32 SpawnArenaOpponent(FCombatEncounter& Encounter, int32 PlayerId, int64 NowMs, FName Family = TEXT("Ershu"));
}

// Placeholder test arena for judging the feel and readability of the combat HUD (docs/combat-arena.md). Engine
// primitives only: no models, no imported assets, no sound.

UCLASS()
class ACombatArenaPawn : public APawn
{
    GENERATED_BODY()

public:
    ACombatArenaPawn();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    // Forward and right as the camera sees it.
    FVector2D MoveInput = FVector2D::ZeroVector;

    // Steps of the mouse wheel; positive moves the camera closer.
    void Zoom(int32 Steps);
    float GetCameraCm() const { return CameraCm; }
    // Whether the player's input moved the pawn since the last call. Only such steps count as a move; the steps the
    // server takes for the player only show here.
    bool TakeWalked();
    // Size of the visible body: larger while unleashed (owner decision 76). No rule reads it; the pawn itself never grows.
    float GetBodyScale() const;

private:
    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Body;

    UPROPERTY()
    TObjectPtr<USpringArmComponent> CameraArm;

    UPROPERTY()
    TObjectPtr<UCameraComponent> Camera;

    float CameraCm;
    bool bWalked = false;
    // 0 normal, 1 fully grown.
    float Growth = 0.0f;
};

UCLASS()
class ACombatArenaMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ACombatArenaMode();
    virtual void StartPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    // Commands arrive as IDs and are decided here, on the authority.
    RoadsOfJade::ECombatResult UseContent(FName Content);
    RoadsOfJade::ECombatResult Unleash();
    RoadsOfJade::ECombatResult CancelAction();
    // Kept for the next fight too.
    void SetAutoAttack(bool bEnabled);

    const RoadsOfJade::FCombatEncounter* GetEncounter() const { return Encounter.Get(); }
    int32 GetPlayerId() const { return PlayerId; }
    int64 GetNowMs() const;
    const AActor* GetDangerArea() const { return DangerArea; }
    // Unset without -RojArenaJob; characters have no names in the arena yet.
    TOptional<RoadsOfJade::FShownName> GetShownName(int32 Id, int32 ViewerId) const;
    // Everything the ability window offers: the character's abilities, its potions, attacking and sitting.
    TArray<FName> GetWindowContent() const;
    FVector GetCombatantLocation(int32 Id) const;
    // Where a hit shows on its target (RoadsOfJade::FindHitPoint), with the poses of this moment. Unset for a target
    // without a mesh. bWeapon: struck with the attacker's weapon, not with a spell.
    TOptional<FVector> FindHitPoint(int32 SourceId, int32 TargetId, bool bWeapon) const;
    // Seconds until the blade of this player lands a blow the server has already reported (AArenaFigures::GetToHit).
    float GetToHit(int32 Id) const;
    // Shows local models instead of the cylinder and the box; the fight does not change.
    void ShowStandIns(const UArenaStandIns& StandIns);
    const AArenaFigures* GetFigures() const { return Figures; }
    // The stand-in players' figures in the order of GetOthers.
    const TArray<TObjectPtr<AArenaFigures>>& GetOtherFigures() const { return OtherFigures; }
    const TArray<RoadsOfJade::FArenaOthers::FOther>& GetOthers() const { return Others.Get(); }
    // The yellow lane steps back when the client's effects draw the area themselves.
    void HideDangerPlaceholder() { bDangerPlaceholder = false; }

private:
    void StartFight(int32 Orbs);
    void SpawnOpponent();
    // The figure that shows this player; null for anybody else.
    const AArenaFigures* FindFigures(int32 Id) const;
    const USceneComponent* FindBody(int32 Id) const;
    void PlaceFigures(float DeltaSeconds);
    // A killed opponent stands until the blade that killed it has landed.
    bool StandsOpponent() const;
    void PlaceOthers(float DeltaSeconds);
    // Blows and flinches of the figures from the server's events.
    void MoveFigures();
    AActor* SpawnPrimitive(UStaticMesh* Mesh, FVector Location, FVector Scale, FLinearColor Color);

    TUniquePtr<RoadsOfJade::FCombatEncounter> Encounter;
    int32 PlayerId = 0;
    int32 OpponentId = 0;
    bool bAutoAttack = false;
    bool bDangerPlaceholder = true;
    // -RojArenaOpponent=<family>, for example RoadBandit.
    FName OpponentFamily = TEXT("Ershu");
    // -RojArenaJob=<Trader, Hunter or Thief>: everybody wears a job suit, the player this one.
    TMap<int32, RoadsOfJade::FCharacterIdentity> Identities;
    // -RojArenaOthers=<1 to 9>: stand-in players who fight and unleash beside the player.
    int32 OtherCount = 0;
    RoadsOfJade::FArenaOthers Others;
    RoadsOfJade::FCombatCueReader Blows;
    double NextOpponentAt = -1.0;
    double RestartAt = -1.0;

    UPROPERTY()
    TObjectPtr<AActor> Opponent;

    // The area of a Unique's heavy attack on the ground (owner decision 87).
    UPROPERTY()
    TObjectPtr<AActor> DangerArea;

    // Local stand-ins and the soft light of the arena.
    UPROPERTY()
    TObjectPtr<AArenaFigures> Figures;

    UPROPERTY()
    TArray<TObjectPtr<AArenaFigures>> OtherFigures;

    // Cylinder and box of each stand-in player and its target, for want of a model.
    UPROPERTY()
    TArray<TObjectPtr<AActor>> OtherShapes;

    UPROPERTY()
    TObjectPtr<UStaticMesh> Cube;

    UPROPERTY()
    TObjectPtr<UMaterialInterface> ShapeMaterial;
};

UCLASS()
class ACombatArenaController : public APlayerController
{
    GENERATED_BODY()

public:
    ACombatArenaController();
    virtual void BeginPlay() override;
    virtual void EndPlay(EEndPlayReason::Type Reason) override;
    virtual void SetupInputComponent() override;
    virtual void PlayerTick(float DeltaTime) override;

    const ACombatArenaMode* GetArena() const;
    // A key or a click on a slot.
    void UseSlot(RoadsOfJade::FActionSlotRef Slot);
    void UseContent(FName Content);
    // Tells the server the option of the HUD settings.
    void StateAutoAttack();
    void SaveBars() const;
    // The face of the own figure, null while it has none or the picture is not taken yet.
    UTextureRenderTarget2D* GetPortrait(bool bUnleashed) const;
    // Where the own figure looks, in degrees from +X to +Y.
    double GetFacing() const;
    // The attack and the abilities on page F1, potions and guards on the own bar, as in the approved draft; all other
    // slots are empty.
    void FirstLayout();
    // Tab or the round button at the cord.
    void Unleash();
    bool IsAskingOwnHit() const { return Readability.IsAsking(); }

    RoadsOfJade::FActionBars Bars;
    TSharedPtr<SCombatHud> Hud;
    // Where the bars and HUD settings are kept on this computer.
    FString BarsFile;

private:
    UFUNCTION(Server, Reliable)
    void ServerUse(FName Content);

    UFUNCTION(Server, Reliable)
    void ServerUnleash();

    UFUNCTION(Server, Reliable)
    void ServerCancel();

    UFUNCTION(Server, Reliable)
    void ServerSetAutoAttack(bool bEnabled);

    UFUNCTION(Client, Reliable)
    void ClientRefused(FName Content, uint8 Reason);

    void OnDigit(FKey Key);
    void OnPage(FKey Key);
    void OnAbilityWindow();
    // Y and N answer the question of the readability test.
    void OnAnswer(FKey Key);
    // Arrow keys and Del in the ability window.
    void OnPick(FKey Key);
    void OnEscape();
    void OnWheel(FKey Key);
    // -RojArenaReadability=<file>: counts for the readability test (docs/readability-test.md); the picture does not change.
    void StartReadability();
    // -RojArenaLevel=<file>: records all sound of the run and writes how loud it got.
    void StartLevel();
    void WriteLevel();
    void MarkPress();
    void OnFrameEnd();
    bool WriteReadability();
    // -RojArenaTrial=<run>: one run of the readability test from practice to its end, with the settings of that run.
    // -RojArenaTrialReaction=<ms>: a scripted player takes it and walks away that long after a heavy attack begins.
    void StartTrial();
    void RunTrial(double Now);
    // -RojArenaCheck=<folder>: plays a short scripted fight, saves screenshots with the HUD there and quits.
    // -RojArenaScene=<seconds> plays the same fight without pictures and windows, for filming and measuring.
    // Both take -RojArenaHud=<size><A or B>, for example 150B, and -RojArenaEffectLevels=<own><group><others>, each 0 to 2,
    // for example 200; neither is saved.
    void RunCheckStep();
    // Presses the left button on the opponent, through the HUD as the mouse would.
    void ClickOpponent(const RoadsOfJade::FCombatant& Foe);


    // Sounds and effects of this computer, with -RojArenaEffects=<object path>.
    UPROPERTY()
    TObjectPtr<ACombatEffects> Effects;

    UPROPERTY()
    TObjectPtr<AArenaPortrait> Portrait;

    FString CheckFolder;
    float SceneSeconds = 0.0f;
    double NextCheckStep = 0.0;
    int32 CheckSteps = 0;
    int32 CheckShots = 0;
    int32 CheckFullSteps = 0;
    // Walks to the right by itself: in the check and for the scripted player of a trial.
    bool bCheckRuns = false;

    RoadsOfJade::FReadabilityLog Readability;
    FString ReadabilityFile;
    // What the rows below it were counted with; written again when a setting changes.
    FString ReadabilityHead;
    FString TrialRun;
    FString LevelFile;
    int32 MostVoices = 0;
    double TrialEndsAt = -1.0;
    // The graphics quality of this computer, put back after the trial.
    TOptional<Scalability::FQualityLevels> OwnQuality;
    // Of the scripted player; negative for a person.
    double TrialReaction = -1.0;
    double SignSeenAt = -1.0;
    // Waits for the next try while another program holds the file.
    FString UnwrittenRows;
    FDelegateHandle FrameEnd;
    // When each key of this frame was read.
    TArray<double> PressedAt;
    // Filled by the render threads once the picture is on its way.
    TSharedRef<TQueue<double, EQueueMode::Mpsc>, ESPMode::ThreadSafe> ResponseTimes = MakeShared<TQueue<double, EQueueMode::Mpsc>, ESPMode::ThreadSafe>();
};
