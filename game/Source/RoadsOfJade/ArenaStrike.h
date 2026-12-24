#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "ArenaStrike.generated.h"

class UAnimSequence;
struct FReferenceSkeleton;

namespace RoadsOfJade
{
class FCombatEncounter;
}

// One strike in the clip UArenaStandIns::PlayerStrikes, in seconds of the clip. BlueprintType lets the scripts that build
// the stand-ins reach it.
USTRUCT(BlueprintType)
struct FArenaStrike
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category = "Strike")
    float Start = 0.0f;

    // The blade meets the opponent.
    UPROPERTY(EditAnywhere, Category = "Strike")
    float Hit = 0.0f;

    UPROPERTY(EditAnywhere, Category = "Strike")
    float End = 0.0f;

    // How long the movement almost stands still at the hit.
    UPROPERTY(EditAnywhere, Category = "Strike")
    float HoldSeconds = 0.0f;

    // The part in which the blade cuts, for the trail behind it; without it the effect goes by the speed of the blade
    // during this strike.
    UPROPERTY(EditAnywhere, Category = "Strike")
    float SwingStart = 0.0f;

    UPROPERTY(EditAnywhere, Category = "Strike")
    float SwingEnd = 0.0f;

    // The blade meets the opponent again, optional: the moment of the attack's second hit.
    UPROPERTY(EditAnywhere, Category = "Strike")
    float SecondHit = 0.0f;

    // The part in which the second cut goes, for a trail of its own.
    UPROPERTY(EditAnywhere, Category = "Strike")
    float SecondSwingStart = 0.0f;

    UPROPERTY(EditAnywhere, Category = "Strike")
    float SecondSwingEnd = 0.0f;
};

// The clips over the running figure: the fighting stance, over it the strike and, until it covers it, the one it takes
// over from.
struct FArenaStrikePose
{
    float StanceTime = 0.0f;
    float StanceWeight = 0.0f;
    float Time = 0.0f;
    float Weight = 0.0f;
    float OldTime = 0.0f;
    float OldWeight = 0.0f;
    // Running legs run on.
    float LegWeight = 1.0f;
};

namespace RoadsOfJade
{
struct FComingBlow
{
    float Seconds = 0.0f;
    bool bAbility = false;
};

// The next blow with the weapon if the server will let it hit from here: the end of a cast, a queued ability or the next
// swing of a running attack. A client knows all three in advance. Unset when nothing can be foreseen.
TOptional<FComingBlow> GetComingBlow(const FCombatEncounter& Fight, int32 PlayerId, int64 NowMs);

enum class EStance : uint8
{
    // The player sits or is defeated: the blade goes down at once.
    AtEase,
    // Neither attacks the other now. The stance is held a little longer, so that a pause between two abilities does not
    // drop the blade.
    Pause,
    // The player or the opponent attacks or casts at the other.
    Fight,
};
EStance GetStance(const FCombatEncounter& Fight, int32 PlayerId, int32 OpponentId);

// The stance between the strikes.
class FArenaStance
{
public:
    void Advance(EStance Wanted, float DeltaSeconds);
    float GetWeight() const { return Weight; }
    // Where in the clip: a loop of its own goes round; without one the first moment of the strikes sways a little.
    float GetTime(float LoopSeconds) const;

private:
    float Left = 0.0f;
    float Weight = 0.0f;
    double Seconds = 0.0;
};

// The strike as the effects on the blade see it.
struct FBladeStrike
{
    // A foreseen blade can stand this far before its hit when the server reports it: its clock counts whole milliseconds.
    static constexpr float LandedSeconds = 0.0015f;
    // Another one for every cut while the blade cuts, None outside of that and Unknown when the strikes do not tell.
    static constexpr int32 None = -1;
    static constexpr int32 Unknown = 0;
    int32 Number = Unknown;
    bool bBig = false;
    // Seconds of the clip; they stand almost still at the hit.
    float Time = 0.0f;
    // Until the blade lands a blow the server has already reported; 0 once it has, and for a foreseen one.
    float ToHit = 0.0f;
};

// Places the strikes so that the blade lands when the server reports the hit. Show only: the server never waits for it.
class FArenaStrikes
{
public:
    explicit FArenaStrikes(const int32 Seed = FMath::Rand()) : Random(Seed) {}
    // The server reports a blow with the weapon. The attack takes any strike but the last one seen, as in Silkroad Online
    // a random pick and no chain; an ability always takes the last of the list, the big strike. True for it.
    bool Land(const TArray<FArenaStrike>& Strikes, bool bAbility);
    // The server reports a further hit of the same blow. True during the big strike.
    bool LandAgain(const TArray<FArenaStrike>& Strikes);
    void Advance(const TArray<FArenaStrike>& Strikes, const TOptional<FComingBlow>& Blow, float DeltaSeconds);
    const FArenaStrikePose& GetPose() const { return Pose; }
    FBladeStrike GetBlade(const TArray<FArenaStrike>& Strikes) const;
    // FBladeStrike::ToHit.
    float GetToHit(const TArray<FArenaStrike>& Strikes) const;

private:
    void Begin(int32 Strike, float Time, float InBlendSeconds);
    int32 PickOther(int32 Strike, int32 Count);

    FRandomStream Random;
    FArenaStrikePose Pose;
    // The strike that plays, none while it fades out.
    int32 Current = INDEX_NONE;
    // Of the attack, chosen ahead because it winds up before its hit; none before the first.
    int32 Next = INDEX_NONE;
    bool bAbilityStrikes = false;
    // The server has reported the second hit of this strike.
    bool bAgain = false;
    // Counts every strike that begins; a float still tells the numbers apart.
    int32 Number = 0;
    // Winding up for a hit the server has not reported yet.
    bool bWaiting = false;
    float HoldLeft = 0.0f;
    float BlendSeconds = 0.0f;
};

// How a hit goes through an opponent: Blow is the push, After what swings on in head, ears and tail.
class FArenaFlinch
{
public:
    // InSeconds: when the blade lands.
    void Hit(bool bHeavy, double InSeconds = 0.0) { (bHeavy ? HeavyIn : LightIn) = InSeconds; }
    void Advance(float DeltaSeconds);
    double GetBlow() const;
    double GetAfter() const;

private:
    static constexpr double Long = 100.0;
    double HeavyAge = Long;
    double LightAge = Long;
    TOptional<double> HeavyIn;
    TOptional<double> LightIn;
};

// The pose of a four-legged opponent, relative to each parent bone: at rest it breathes, a blow pushes it back while its
// paws stay. A bone it does not know keeps its place on its parent. Placement turns and scales the mesh to face +X.
TArray<FTransform> GetFlinchPose(const FReferenceSkeleton& Skeleton, const FTransform& Placement, double Seconds, double Blow, double After);
}

// The moves of the player's stand-in with a strike over them.
UCLASS(Transient)
class UArenaMoves : public UAnimSingleNodeInstance
{
    GENERATED_BODY()

public:
    UPROPERTY()
    TObjectPtr<UAnimSequence> Strikes;

    UPROPERTY()
    TObjectPtr<UAnimSequence> Stance;

    FArenaStrikePose Pose;

protected:
    virtual FAnimInstanceProxy* CreateAnimInstanceProxy() override;
};
