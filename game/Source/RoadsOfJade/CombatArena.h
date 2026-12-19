#pragma once

#include "CoreMinimal.h"
#include "ActionBars.h"
#include "CombatRules.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "CombatArena.generated.h"

class AArenaFigures;
class SCombatHud;
class UArenaStandIns;
class UCameraComponent;
class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

namespace RoadsOfJade
{
// Adds a fresh opponent and makes it the player's target, however far away the player is; returns its ID.
int32 SpawnArenaOpponent(FCombatEncounter& Encounter, int32 PlayerId, int64 NowMs);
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

    FVector2D MoveInput = FVector2D::ZeroVector;

private:
    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> Body;

    UPROPERTY()
    TObjectPtr<UCameraComponent> Camera;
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

    const RoadsOfJade::FCombatEncounter* GetEncounter() const { return Encounter.Get(); }
    int32 GetPlayerId() const { return PlayerId; }
    int64 GetNowMs() const;
    // Everything the ability window offers: the character's abilities, its potions and sitting.
    TArray<FName> GetWindowContent() const;
    FVector GetCombatantLocation(int32 Id) const;
    // Shows local models instead of the cylinder and the box; the fight does not change.
    void ShowStandIns(const UArenaStandIns& StandIns);

private:
    void StartFight(int32 Orbs);
    void SpawnOpponent();
    void PlaceFigures(float DeltaSeconds);
    AActor* SpawnPrimitive(UStaticMesh* Mesh, FVector Location, FVector Scale, FLinearColor Color);

    TUniquePtr<RoadsOfJade::FCombatEncounter> Encounter;
    int32 PlayerId = 0;
    int32 OpponentId = 0;
    double NextOpponentAt = -1.0;
    double RestartAt = -1.0;

    UPROPERTY()
    TObjectPtr<AActor> Opponent;

    // Only with local stand-ins.
    UPROPERTY()
    TObjectPtr<AArenaFigures> Figures;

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
    void SaveBars() const;
    // Tab or the round button at the cord.
    void Unleash();

    RoadsOfJade::FActionBars Bars;
    // Where the bars and HUD settings are kept on this computer.
    FString BarsFile;

private:
    UFUNCTION(Server, Reliable)
    void ServerUse(FName Content);

    UFUNCTION(Server, Reliable)
    void ServerUnleash();

    UFUNCTION(Client, Reliable)
    void ClientRefused(FName Content, uint8 Reason);

    void OnDigit(FKey Key);
    void OnPage(FKey Key);
    void OnAbilityWindow();
    void OnEscape();
    // -RojArenaCheck=<folder>: plays a short scripted fight, saves screenshots with the HUD there and quits.
    // -RojArenaHud=<size><A or B>, for example 150B, shows it with these settings without saving them.
    void RunCheckStep();

    TSharedPtr<SCombatHud> Hud;
    FString CheckFolder;
    double NextCheckStep = 0.0;
    int32 CheckSteps = 0;
    int32 CheckShots = 0;
    int32 CheckFullSteps = 0;
    bool bCheckRuns = false;
};
