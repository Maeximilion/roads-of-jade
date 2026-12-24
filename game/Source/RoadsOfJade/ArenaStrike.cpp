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
constexpr float StanceHeldSeconds = 3.0f;
constexpr float StanceBlendSeconds = 0.3f;
// Without a loop: how far into the first strike the stance sways, and how long one breath takes.
constexpr double SwayClipSeconds = 0.08;
constexpr double SwaySeconds = 3.2;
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
        Stance = Moves.Stance ? Moves.Stance.Get() : Strikes;
        Pose = Moves.Pose;
    }

    virtual bool Evaluate(FPoseContext& Output) override
    {
        const bool bDone = FAnimSingleNodeInstanceProxy::Evaluate(Output);
        // Who runs, runs as always, with the whole body.
        Add(Output, Stance, Pose.StanceTime, Pose.StanceWeight * Pose.LegWeight, 1.0f);
        Add(Output, Strikes, Pose.OldTime, Pose.OldWeight, Pose.LegWeight);
        Add(Output, Strikes, Pose.Time, Pose.Weight, Pose.LegWeight);
        return bDone;
    }

private:
    static void Add(FPoseContext& Output, const UAnimSequence* Clip, const float Time, const float Weight, const float LegWeight)
    {
        if (!Clip || Weight <= 0.0f)
        {
            return;
        }
        FPoseContext Over(Output);
        FAnimationPoseData Data(Over);
        Clip->GetAnimationPose(Data, FAnimExtractContext(static_cast<double>(Time)));
        const FBoneContainer& Bones = Output.Pose.GetBoneContainer();
        const int32 Upper = Bones.GetReferenceSkeleton().FindBoneIndex(UpperBody);
        for (const FCompactPoseBoneIndex Bone : Output.Pose.ForEachBoneIndex())
        {
            const int32 Index = Bones.MakeMeshPoseIndex(Bone).GetInt();
            const bool bUpper = Upper != INDEX_NONE && (Index == Upper || Bones.GetReferenceSkeleton().BoneIsChildOf(Index, Upper));
            Output.Pose[Bone].BlendWith(Over.Pose[Bone], Weight * (bUpper ? 1.0f : LegWeight));
        }
    }

    const UAnimSequence* Strikes = nullptr;
    const UAnimSequence* Stance = nullptr;
    FArenaStrikePose Pose;
};
}

FAnimInstanceProxy* UArenaMoves::CreateAnimInstanceProxy()
{
    return new FArenaMovesProxy(this);
}

namespace RoadsOfJade
{
TOptional<FComingBlow> GetComingBlow(const FCombatEncounter& Fight, const int32 PlayerId, const int64 NowMs)
{
    const FCombatant* Player = Fight.Find(PlayerId);
    if (!Player || Player->IsDefeated() || Player->UnleashState == EUnleashState::Channel)
    {
        return {};
    }
    const FBasicAttack* Attack = GetBaseCombatRules().FindBasicAttack(Player->Weapon);
    int32 TargetId = Player->AttackTargetId;
    int32 RangeCm = Attack ? Attack->RangeCm : 0;
    int64 AtMs = FMath::Max3(Player->NextSwingMs, Player->SwingReadyMs, Player->GlobalReadyMs);
    const FCombatAbility* Ability = GetBaseCombatRules().FindAbility(Player->bCasting ? Player->CastAbility : Player->QueuedAbility);
    if (Ability)
    {
        // A queued ability goes before the swing. One that casts first or still walks up strikes later.
        if (!Ability->Element.IsNone() || Ability->IsSelfBuff() || (!Player->bCasting && (Ability->CastMs > 0 || Player->QueueTargetId != 0)))
        {
            return {};
        }
        TargetId = Player->bCasting ? Player->CastTargetId : Player->TargetId.Get(0);
        RangeCm = Ability->RangeCm;
        AtMs = Player->bCasting ? Player->CastEndsMs : Player->GlobalReadyMs;
    }
    const FCombatant* Target = Fight.Find(TargetId);
    if (!Target || Target->IsDefeated() || Target->bGone || Target->bHidden
        || FVector2D::Distance(FVector2D(Player->PositionCm), FVector2D(Target->PositionCm)) > RangeCm)
    {
        return {};
    }
    return FComingBlow{ static_cast<float>(FMath::Max<int64>(0, AtMs - NowMs)) / 1000.0f, Ability != nullptr };
}

EStance GetStance(const FCombatEncounter& Fight, const int32 PlayerId, const int32 OpponentId)
{
    const FCombatant* Player = Fight.Find(PlayerId);
    if (!Player || Player->IsDefeated() || Player->bSeated)
    {
        return EStance::AtEase;
    }
    const FCombatant* Opponent = Fight.Find(OpponentId);
    if (!Opponent || Opponent->IsDefeated() || Opponent->bGone || Opponent->bHidden)
    {
        return EStance::Pause;
    }
    return Player->AttackTargetId == OpponentId || (Player->bCasting && Player->CastTargetId == OpponentId)
        || (Opponent->AggroId.IsSet() && *Opponent->AggroId == PlayerId) ? EStance::Fight : EStance::Pause;
}

void FArenaStance::Advance(const EStance Wanted, const float DeltaSeconds)
{
    Left = Wanted == EStance::Fight ? StanceHeldSeconds : Wanted == EStance::Pause ? Left - DeltaSeconds : 0.0f;
    Weight = FMath::FInterpConstantTo(Weight, Left > 0.0f ? 1.0f : 0.0f, DeltaSeconds, 1.0f / StanceBlendSeconds);
    Seconds += DeltaSeconds;
}

float FArenaStance::GetTime(const float LoopSeconds) const
{
    return static_cast<float>(LoopSeconds > 0.0f ? FMath::Fmod(Seconds, static_cast<double>(LoopSeconds))
        : SwayClipSeconds * (0.5 - 0.5 * FMath::Cos(UE_DOUBLE_TWO_PI * Seconds / SwaySeconds)));
}

void FArenaStrikes::Begin(const int32 Strike, const float Time, const float InBlendSeconds)
{
    // What covers more of the figure stays below; a strike that has just begun shows little yet.
    if (Pose.Weight >= Pose.OldWeight * (1.0f - Pose.Weight))
    {
        Pose.OldTime = Pose.Time;
        Pose.OldWeight = Pose.Weight;
    }
    Pose.Time = Time;
    Pose.Weight = 0.0f;
    Current = Strike;
    Number = Number % 1000000 + 1;
    BlendSeconds = InBlendSeconds;
    HoldLeft = 0.0f;
    bAgain = false;
}

int32 FArenaStrikes::PickOther(const int32 Strike, const int32 Count)
{
    return Strike == INDEX_NONE ? Random.RandHelper(Count) : (Strike + 1 + Random.RandHelper(FMath::Max(Count - 1, 1))) % Count;
}

FBladeStrike FArenaStrikes::GetBlade(const TArray<FArenaStrike>& Strikes) const
{
    const auto HasCut = [](const FArenaStrike& Strike) { return Strike.SwingEnd > Strike.SwingStart || Strike.SecondSwingEnd > Strike.SecondSwingStart; };
    const bool bPlays = Strikes.IsValidIndex(Current);
    if (bPlays ? !HasCut(Strikes[Current]) : !Strikes.ContainsByPredicate(HasCut))
    {
        FBladeStrike Untold;
        Untold.ToHit = GetToHit(Strikes);
        return Untold;
    }
    const bool bFirst = bPlays && Pose.Time >= Strikes[Current].SwingStart && Pose.Time < Strikes[Current].SwingEnd;
    const bool bSecond = bPlays && Pose.Time >= Strikes[Current].SecondSwingStart && Pose.Time < Strikes[Current].SecondSwingEnd;
    const bool bCuts = bFirst || bSecond;
    // Two numbers for each strike, so that the second cut draws a trail of its own.
    return { bCuts ? 2 * Number + (bSecond ? 1 : 0) : FBladeStrike::None, bCuts && Current == Strikes.Num() - 1, Pose.Time, GetToHit(Strikes) };
}

float FArenaStrikes::GetToHit(const TArray<FArenaStrike>& Strikes) const
{
    const float Left = Strikes.IsValidIndex(Current) && !bWaiting ? (bAgain ? Strikes[Current].SecondHit : Strikes[Current].Hit) - Pose.Time : 0.0f;
    return Left > FBladeStrike::LandedSeconds ? Left : 0.0f;
}

bool FArenaStrikes::Land(const TArray<FArenaStrike>& Strikes, const bool bAbility)
{
    if (Strikes.IsEmpty())
    {
        return bAbility;
    }
    Next = Strikes.IsValidIndex(Next) ? Next : PickOther(INDEX_NONE, Strikes.Num());
    const int32 Strike = bAbility ? Strikes.Num() - 1 : Next;
    if (!bWaiting || Current != Strike || Strikes[Strike].Hit - Pose.Time > LateSeconds)
    {
        Begin(Strike, FMath::Max(Strikes[Strike].Start, Strikes[Strike].Hit - LateSeconds), LateBlendSeconds);
    }
    bWaiting = false;
    bAbilityStrikes = bAbility;
    // Never the same one twice in a row, also not after an ability.
    Next = Next == Current ? PickOther(Current, Strikes.Num()) : Next;
    return Current == Strikes.Num() - 1;
}

bool FArenaStrikes::LandAgain(const TArray<FArenaStrike>& Strikes)
{
    // The strike of an ability that came in between has a hit of its own; nothing waits for its blade then.
    bAgain = Strikes.IsValidIndex(Current) && !bWaiting && !bAbilityStrikes;
    return bAgain && Current == Strikes.Num() - 1;
}

void FArenaStrikes::Advance(const TArray<FArenaStrike>& Strikes, const TOptional<FComingBlow>& Blow, const float DeltaSeconds)
{
    if (Strikes.IsEmpty())
    {
        return;
    }
    Next = Strikes.IsValidIndex(Next) ? Next : PickOther(INDEX_NONE, Strikes.Num());
    const int32 Coming = !Blow ? INDEX_NONE : Blow->bAbility ? Strikes.Num() - 1 : Next;
    const bool bDue = Blow && Blow->Seconds <= Strikes[Coming].Hit - Strikes[Coming].Start;
    if (bWaiting && (!bDue || Current != Coming))
    {
        // The target is gone or out of reach, or another action goes first: no blow follows now.
        Current = INDEX_NONE;
        bWaiting = false;
    }
    if (!bWaiting && bDue && (Current == INDEX_NONE || Pose.Time > Strikes[Current].Hit))
    {
        Begin(Coming, Strikes[Coming].Hit - Blow->Seconds, BlendInSeconds);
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
        Pose.Time = FMath::Clamp(Strike.Hit - Blow->Seconds, Strike.Start, Strike.Hit);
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
    const auto Go = [DeltaSeconds](double& Age, TOptional<double>& In)
    {
        Age = FMath::Min(Age + DeltaSeconds, Long);
        if (In && (*In -= DeltaSeconds) <= FBladeStrike::LandedSeconds)
        {
            // What is left of this frame already belongs to the blow.
            Age = FMath::Max(0.0, -*In);
            In.Reset();
        }
    };
    Go(HeavyAge, HeavyIn);
    Go(LightAge, LightIn);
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

TArray<FTransform> GetFlinchPose(const FReferenceSkeleton& Skeleton, const FTransform& Placement, const double Seconds, const double Blow, const double After)
{
    // Degrees around the figure's X (ahead), Y and Z, brought into the space of the mesh.
    const FQuat Facing = Placement.GetRotation();
    const auto Turn = [&Facing](const double X, const double Y, const double Z)
    {
        return Facing.Inverse() * FQuat(FVector::ZAxisVector, FMath::DegreesToRadians(Z)) * FQuat(FVector::YAxisVector, FMath::DegreesToRadians(Y))
            * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(X)) * Facing;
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
            Now.AddToTranslation(Placement.InverseTransformVector(FVector(-9.0 * Blow, 5.0 * Blow, 0.25 * Breath - 8.5 * Blow)));
        }
        if (const FQuat* Quat = Turns.Find(Skeleton.GetBoneName(Bone)))
        {
            Now.SetRotation(*Quat * Now.GetRotation());
        }
    }
    // The paws stay on the ground and the legs bend between them and the body.
    static const FName Legs[][3] = { { TEXT("thigh_l"), TEXT("shin_l"), TEXT("foot_l") }, { TEXT("thigh_r"), TEXT("shin_r"), TEXT("foot_r") },
        { TEXT("upperarm_l"), TEXT("forearm_l"), TEXT("hand_l") }, { TEXT("upperarm_r"), TEXT("forearm_r"), TEXT("hand_r") } };
    TSet<int32> Bent;
    for (const auto& Leg : Legs)
    {
        const int32 Upper = Skeleton.FindBoneIndex(Leg[0]);
        const int32 Lower = Skeleton.FindBoneIndex(Leg[1]);
        const int32 Paw = Skeleton.FindBoneIndex(Leg[2]);
        if (FMath::Min3(Upper, Lower, Paw) < 0)
        {
            continue;
        }
        const FVector From = Moved[Upper].GetLocation();
        const FVector Knee = Moved[Lower].GetLocation();
        const FVector End = Moved[Paw].GetLocation();
        const FVector Wanted = Still[Paw].GetLocation();
        const double Thigh = (Knee - From).Size();
        const double Shin = (End - Knee).Size();
        const double Reach = FMath::Clamp((Wanted - From).Size(), FMath::Abs(Thigh - Shin) * 1.001, (Thigh + Shin) * 0.999);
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
        Bent.Append({ Upper, Lower, Paw });
    }
    // Toes, claws and whatever else hangs on a leg go with it.
    for (int32 Bone = 0; Bone < Rest.Num(); ++Bone)
    {
        if (!Bent.Contains(Bone) && Bent.Contains(Skeleton.GetParentIndex(Bone)))
        {
            Moved[Bone] = Rest[Bone] * Moved[Skeleton.GetParentIndex(Bone)];
            Bent.Add(Bone);
        }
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
