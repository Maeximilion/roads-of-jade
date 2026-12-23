#include "ArenaStrike.h"

#include "Animation/AnimSequence.h"
#include "Animation/AnimSingleNodeInstanceProxy.h"
#include "Animation/AnimationPoseData.h"
#include "CombatRules.h"
#include "ReferenceSkeleton.h"

namespace
{
// A blow nobody could foresee starts this shortly before the blade lands: later than the hit by it, but still a swing.
constexpr float LateSeconds = 0.06f;
constexpr float LateBlendSeconds = 0.04f;
constexpr float BlendInSeconds = 0.12f;
constexpr float BlendOutSeconds = 0.25f;
constexpr float HoldRate = 0.06f;
constexpr double HeavyHoldSeconds = 0.1;
constexpr double LightHoldSeconds = 0.035;
constexpr double LightShare = 0.34;
// It and everything on it strikes; what is below runs on.
const FName UpperBody(TEXT("spine_01"));

struct FArenaMovesProxy : FAnimSingleNodeInstanceProxy
{
    using FAnimSingleNodeInstanceProxy::FAnimSingleNodeInstanceProxy;

    virtual void PreUpdate(UAnimInstance* Instance, const float DeltaSeconds) override
    {
        FAnimSingleNodeInstanceProxy::PreUpdate(Instance, DeltaSeconds);
        const UArenaMoves& Moves = *CastChecked<UArenaMoves>(Instance);
        Strikes = Moves.Strikes;
        Pose = Moves.Pose;
    }

    virtual bool Evaluate(FPoseContext& Output) override
    {
        const bool bDone = FAnimSingleNodeInstanceProxy::Evaluate(Output);
        Add(Output, Pose.OldTime, Pose.OldWeight);
        Add(Output, Pose.Time, Pose.Weight);
        return bDone;
    }

private:
    void Add(FPoseContext& Output, const float Time, const float Weight) const
    {
        if (!Strikes || Weight <= 0.0f)
        {
            return;
        }
        FPoseContext Strike(Output);
        FAnimationPoseData Data(Strike);
        Strikes->GetAnimationPose(Data, FAnimExtractContext(static_cast<double>(Time)));
        const FBoneContainer& Bones = Output.Pose.GetBoneContainer();
        const int32 Upper = Bones.GetReferenceSkeleton().FindBoneIndex(UpperBody);
        for (const FCompactPoseBoneIndex Bone : Output.Pose.ForEachBoneIndex())
        {
            const int32 Index = Bones.MakeMeshPoseIndex(Bone).GetInt();
            const bool bUpper = Upper != INDEX_NONE && (Index == Upper || Bones.GetReferenceSkeleton().BoneIsChildOf(Index, Upper));
            Output.Pose[Bone].BlendWith(Strike.Pose[Bone], Weight * (bUpper ? 1.0f : Pose.LegWeight));
        }
    }

    const UAnimSequence* Strikes = nullptr;
    FArenaStrikePose Pose;
};
}

FAnimInstanceProxy* UArenaMoves::CreateAnimInstanceProxy()
{
    return new FArenaMovesProxy(this);
}

namespace RoadsOfJade
{
TOptional<float> GetSecondsToSwing(const FCombatEncounter& Fight, const int32 PlayerId, const int64 NowMs)
{
    const FCombatant* Player = Fight.Find(PlayerId);
    const FCombatant* Target = Player ? Fight.Find(Player->AttackTargetId) : nullptr;
    const FBasicAttack* Attack = Player ? GetBaseCombatRules().FindBasicAttack(Player->Weapon) : nullptr;
    if (!Target || !Attack || Target->IsDefeated() || Target->bGone || Target->bHidden || Player->IsDefeated()
        || Player->UnleashState == EUnleashState::Channel || FVector2D::Distance(FVector2D(Player->PositionCm), FVector2D(Target->PositionCm)) > Attack->RangeCm)
    {
        return {};
    }
    const int64 AtMs = FMath::Max3(Player->NextSwingMs, Player->SwingReadyMs, Player->GlobalReadyMs);
    return static_cast<float>(FMath::Max<int64>(0, AtMs - NowMs)) / 1000.0f;
}

void FArenaStrikes::Begin(const int32 Strike, const float Time, const float InBlendSeconds)
{
    Pose.OldTime = Pose.Time;
    Pose.OldWeight = Pose.Weight;
    Pose.Time = Time;
    Pose.Weight = 0.0f;
    Current = Strike;
    BlendSeconds = InBlendSeconds;
    HoldLeft = 0.0f;
}

bool FArenaStrikes::Land(const TArray<FArenaStrike>& Strikes, const bool bAbility)
{
    if (Strikes.IsEmpty())
    {
        return bAbility;
    }
    // An ability takes a wind-up along if the blade is about to land anyway.
    if (!bWaiting || Strikes[Current].Hit - Pose.Time > LateSeconds)
    {
        const int32 Strike = bAbility ? Strikes.Num() - 1 : Next % Strikes.Num();
        Begin(Strike, FMath::Max(Strikes[Strike].Start, Strikes[Strike].Hit - LateSeconds), LateBlendSeconds);
    }
    bWaiting = false;
    Next = bAbility ? Next : (Current + 1) % Strikes.Num();
    return Current == Strikes.Num() - 1;
}

void FArenaStrikes::Advance(const TArray<FArenaStrike>& Strikes, const TOptional<float>& SecondsToSwing, const float DeltaSeconds)
{
    if (Strikes.IsEmpty())
    {
        return;
    }
    if (bWaiting && (!SecondsToSwing || *SecondsToSwing > Strikes[Current].Hit - Strikes[Current].Start))
    {
        // The target is gone or out of reach, or another action goes first: no blow follows now.
        Current = INDEX_NONE;
        bWaiting = false;
    }
    const FArenaStrike& Coming = Strikes[Next % Strikes.Num()];
    if (!bWaiting && SecondsToSwing && *SecondsToSwing <= Coming.Hit - Coming.Start && (Current == INDEX_NONE || Pose.Time > Strikes[Current].Hit))
    {
        Begin(Next % Strikes.Num(), Coming.Hit - *SecondsToSwing, BlendInSeconds);
        bWaiting = true;
    }
    if (Current == INDEX_NONE)
    {
        Pose.Weight = FMath::Max(0.0f, Pose.Weight - DeltaSeconds / BlendOutSeconds);
        Pose.OldWeight = FMath::Max(0.0f, Pose.OldWeight - DeltaSeconds / BlendOutSeconds);
        return;
    }
    const FArenaStrike& Strike = Strikes[Current];
    Pose.Weight = FMath::Min(1.0f, Pose.Weight + DeltaSeconds / BlendSeconds);
    Pose.OldWeight = Pose.Weight >= 1.0f ? 0.0f : Pose.OldWeight;
    if (bWaiting)
    {
        Pose.Time = FMath::Clamp(Strike.Hit - *SecondsToSwing, Strike.Start, Strike.Hit);
        return;
    }
    float Step = DeltaSeconds;
    if (Pose.Time < Strike.Hit)
    {
        // The rest of this frame already belongs to the stop.
        const float ToHit = FMath::Min(Step, Strike.Hit - Pose.Time);
        Pose.Time += ToHit;
        Step -= ToHit;
        HoldLeft = Strike.HoldSeconds;
    }
    else if (Pose.Time == Strike.Hit)
    {
        HoldLeft = Strike.HoldSeconds;
    }
    const float Held = FMath::Min(Step, HoldLeft);
    HoldLeft -= Held;
    Pose.Time += Held * HoldRate + Step - Held;
    if (Pose.Time >= Strike.End)
    {
        Pose.Time = Strike.End;
        Current = INDEX_NONE;
    }
}

void FArenaFlinch::Advance(const float DeltaSeconds)
{
    HeavyAge = FMath::Min(HeavyAge + DeltaSeconds, Long);
    LightAge = FMath::Min(LightAge + DeltaSeconds, Long);
}

double FArenaFlinch::GetBlow() const
{
    // Half of the push is in the body during the stop, all of it right after, then it springs back.
    const auto Push = [](const double Age, const double Hold)
    {
        const double After = Age - Hold;
        return After < 0.0 ? 0.45 * (1.0 - FMath::Exp(-Age / 0.012)) + 0.04 * FMath::Sin(Age * 240.0)
            : FMath::Lerp(0.45, 1.0, 1.0 - FMath::Exp(-After / 0.03)) * FMath::Exp(-FMath::Max(After - 0.05, 0.0) / 0.2);
    };
    return FMath::Max(Push(HeavyAge, HeavyHoldSeconds), LightShare * Push(LightAge, LightHoldSeconds));
}

double FArenaFlinch::GetAfter() const
{
    const auto Swing = [](const double Age) { return Age < 0.04 ? 0.0 : FMath::Exp(-(Age - 0.04) / 0.26) * FMath::Sin((Age - 0.04) * 15.0); };
    return Swing(HeavyAge - HeavyHoldSeconds) + 0.4 * Swing(LightAge);
}

TArray<FTransform> GetFlinchPose(const FReferenceSkeleton& Skeleton, const double Seconds, const double Blow, const double After)
{
    // In the space of the mesh: +X ahead, +Z up. Angles in degrees around X, Y and Z.
    const auto Turn = [](const double X, const double Y, const double Z)
    {
        return FQuat(FVector::ZAxisVector, FMath::DegreesToRadians(Z)) * FQuat(FVector::YAxisVector, FMath::DegreesToRadians(Y))
            * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(X));
    };
    const double Breath = FMath::Sin(Seconds * 2.6);
    const double Twitch = 2.0 * FMath::Max(0.0, FMath::Sin(Seconds * 1.7)) * FMath::Sin(Seconds * 21.0);
    TMap<FName, FQuat> Turns = {
        { TEXT("spine_01"), Turn(4 * Blow, 0.6 * Breath - 5 * Blow, 5 * Blow) },
        { TEXT("spine_02"), Turn(5 * Blow, 0.7 * Breath - 6 * Blow, 7 * Blow) },
        { TEXT("spine_03"), Turn(6 * Blow, -5 * Blow, 8 * Blow) },
        { TEXT("neck"), Turn(9 * Blow, -1.2 * Breath + 9 * Blow, 15 * Blow + 2.5 * FMath::Sin(Seconds * 0.9)) },
        { TEXT("head"), Turn(15 * Blow + 4 * After, 12 * Blow, 21 * Blow + 5 * After) },
        { TEXT("jaw"), Turn(0, 16 * Blow, 0) },
        { TEXT("ear_l"), Turn(-16 * After - 9 * Blow, -10 * After + Twitch, -12 * After) },
        { TEXT("ear_r"), Turn(-16 * After + 9 * Blow, -10 * After, -12 * After) },
        { TEXT("ear2_l"), Turn(-14 * After, -12 * After, -10 * After) },
        { TEXT("ear2_r"), Turn(-14 * After, -12 * After, -10 * After) } };
    for (int32 Index = 1; Index <= 5; ++Index)
    {
        Turns.Add(*FString::Printf(TEXT("tail_%02d"), Index), Turn(0, -3 * After, 3.0 * FMath::Sin(Seconds * 2.1 - Index * 0.7) - 7 * After));
    }

    const TArray<FTransform>& Rest = Skeleton.GetRefBonePose();
    TArray<FTransform> Still;
    TArray<FTransform> Moved;
    for (int32 Bone = 0; Bone < Rest.Num(); ++Bone)
    {
        const int32 Parent = Skeleton.GetParentIndex(Bone);
        Still.Add(Parent == INDEX_NONE ? Rest[Bone] : Rest[Bone] * Still[Parent]);
        FTransform& Now = Moved.Add_GetRef(Parent == INDEX_NONE ? Rest[Bone] : Rest[Bone] * Moved[Parent]);
        if (Skeleton.GetBoneName(Bone) == TEXT("pelvis"))
        {
            Now.AddToTranslation(FVector(-9.0 * Blow, 5.0 * Blow, 0.25 * Breath - 8.5 * Blow));
        }
        if (const FQuat* Quat = Turns.Find(Skeleton.GetBoneName(Bone)))
        {
            Now.SetRotation(*Quat * Now.GetRotation());
        }
    }
    // The paws stay on the ground and the legs bend between them and the body.
    static const FName Legs[][4] = { { TEXT("thigh_l"), TEXT("shin_l"), TEXT("foot_l"), TEXT("toe_h_l") }, { TEXT("thigh_r"), TEXT("shin_r"), TEXT("foot_r"), TEXT("toe_h_r") },
        { TEXT("upperarm_l"), TEXT("forearm_l"), TEXT("hand_l"), TEXT("toe_v_l") }, { TEXT("upperarm_r"), TEXT("forearm_r"), TEXT("hand_r"), TEXT("toe_v_r") } };
    for (const auto& Leg : Legs)
    {
        const int32 Upper = Skeleton.FindBoneIndex(Leg[0]);
        const int32 Lower = Skeleton.FindBoneIndex(Leg[1]);
        const int32 Paw = Skeleton.FindBoneIndex(Leg[2]);
        const int32 Toe = Skeleton.FindBoneIndex(Leg[3]);
        if (FMath::Min(FMath::Min3(Upper, Lower, Paw), Toe) < 0)
        {
            continue;
        }
        const FVector From = Moved[Upper].GetLocation();
        const FVector Knee = Moved[Lower].GetLocation();
        const FVector End = Moved[Paw].GetLocation();
        const FVector Wanted = Still[Paw].GetLocation();
        const double Thigh = (Knee - From).Size();
        const double Shin = (End - Knee).Size();
        const double Reach = FMath::Clamp((Wanted - From).Size(), FMath::Abs(Thigh - Shin) + 0.1, Thigh + Shin - 0.1);
        const FVector Along = (Wanted - From).GetSafeNormal();
        const FVector Side = FVector::VectorPlaneProject(Knee - From, Along).GetSafeNormal();
        const double Ahead = (Thigh * Thigh - Shin * Shin + Reach * Reach) / (2.0 * Reach);
        const FVector NewKnee = From + Along * Ahead + Side * FMath::Sqrt(FMath::Max(Thigh * Thigh - Ahead * Ahead, 0.0));
        const FVector NewEnd = From + Along * Reach;
        Moved[Upper].SetRotation(FQuat::FindBetweenVectors(Knee - From, NewKnee - From) * Moved[Upper].GetRotation());
        Moved[Lower].SetRotation(FQuat::FindBetweenVectors(End - Knee, NewEnd - NewKnee) * Moved[Lower].GetRotation());
        Moved[Lower].SetLocation(NewKnee);
        Moved[Paw].SetRotation(Still[Paw].GetRotation());
        Moved[Paw].SetLocation(NewEnd);
        Moved[Toe] = Rest[Toe] * Moved[Paw];
    }
    TArray<FTransform> Pose;
    for (int32 Bone = 0; Bone < Rest.Num(); ++Bone)
    {
        const int32 Parent = Skeleton.GetParentIndex(Bone);
        Pose.Add(Parent == INDEX_NONE ? Moved[Bone] : Moved[Bone].GetRelativeTransform(Moved[Parent]));
    }
    return Pose;
}
}
