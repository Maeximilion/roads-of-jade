#include "ArenaOthers.h"

namespace RoadsOfJade
{
namespace
{
constexpr int32 StepMs = 400;
constexpr int32 ReachCm = 200;
// In two rows left and right of the way from the player to the opponent, outside the reach of a lane that points at the
// player's first place.
constexpr int32 RowCm = 450;
constexpr int32 SpacingCm = 350;
constexpr int32 TargetHealth = 100000000;
}

void FArenaOthers::Join(FCombatEncounter& Fight, const FCharacterProfile& Character, const int32 Count, const int64 NowMs)
{
    Others.Reset();
    NextStepMs = NowMs;
    Steps = 0;
    for (int32 Index = 0; Index < FMath::Clamp(Count, 0, Most); ++Index)
    {
        const int32 Side = Index % 2 == 0 ? 1 : -1;
        const FIntPoint At(Index / 2 * SpacingCm, Side * RowCm);
        FNonPlayerSetup Target;
        Target.PositionCm = At + FIntPoint(0, Side * ReachCm);
        Target.MaxHealth = TargetHealth;
        FOther& Other = Others.AddDefaulted_GetRef();
        Other.PlayerId = Fight.AddPlayer(Character, At);
        Other.TargetId = Fight.AddNonPlayer(Target);
        // For the rules nobody sees them, so a heavy attack that crosses their row does not wear them down.
        Fight.SetHidden(Other.PlayerId, true, NowMs);
        Fight.SelectTarget(Other.PlayerId, Other.TargetId, NowMs);
        Fight.SetAutoAttack(Other.PlayerId, true, NowMs);
    }
}

void FArenaOthers::Play(FCombatEncounter& Fight, const int64 NowMs)
{
    if (Others.IsEmpty() || NowMs < NextStepMs)
    {
        return;
    }
    NextStepMs = NowMs + StepMs;
    // One of them acts per step, so they never strike all at once.
    const int32 Index = Steps++ % Others.Num();
    const int32 Id = Others[Index].PlayerId;
    const FCombatant& Self = *Fight.Find(Id);
    if (Self.UnleashState == EUnleashState::None)
    {
        Fight.SetOrbs(Id, GetBaseCombatRules().Unleash.MaxOrbs);
        Fight.Unleash(Id, NowMs);
        return;
    }
    // What is on cooldown or lacks focus is refused, and the attack goes on.
    static const FName Abilities[] = { TEXT("HengdaoCut"), TEXT("FireBolt"), TEXT("RisingSlash") };
    Fight.StartAbility(Id, Abilities[(Steps / Others.Num() + Index) % UE_ARRAY_COUNT(Abilities)], NowMs);
    if (Fight.Find(Id)->AttackTargetId == 0)
    {
        Fight.StartAttack(Id, NowMs);
    }
}
}
