#include "CombatEffects.h"

#include "Components/AudioComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Sound/SoundConcurrency.h"
#include "Engine/World.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"
#include "Sound/SoundBase.h"
#if !UE_SERVER
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#endif

using namespace RoadsOfJade;

// Verbose names every sound and effect that starts: -LogCmds="LogCombatEffects Verbose".
DEFINE_LOG_CATEGORY_STATIC(LogCombatEffects, Log, All);

namespace
{
// User.G0 to User.G14 of the effects of an unleashing.
constexpr const TCHAR* JointBones[] = { TEXT("upperarm_l"), TEXT("lowerarm_l"), TEXT("hand_l"), TEXT("upperarm_r"), TEXT("lowerarm_r"), TEXT("hand_r"),
    TEXT("thigh_l"), TEXT("calf_l"), TEXT("foot_l"), TEXT("thigh_r"), TEXT("calf_r"), TEXT("foot_r"), TEXT("pelvis"), TEXT("spine_05"), TEXT("head") };

constexpr double HitHeightCm = 100.0;
// Short, so that an aborted build-up does not run into the sound of the abort.
constexpr float FadeSeconds = 0.03f;
// Where on the blade its speed is measured, how fast the measure follows, and the speed in cm/s of a full swing.
constexpr double BladeMiddle = 0.6;
constexpr float SpeedRate = 40.0f;
constexpr double FullSwing = 1100.0;
// The speed of the tip in cm/s at which the trail begins and at which it is full.
constexpr double TrailFrom = 300.0;
constexpr double TrailFull = 1100.0;
// Below this speed of the tip in cm/s the blade stands, and the way it came is the way it cuts.
constexpr double CutFrom = 300.0;
// A longer step in one frame is a restart, not a swing.
constexpr double JumpCm = 200.0;

bool IsDanger(const ECombatCue Cue)
{
    return Cue == ECombatCue::HeavyWindUp || Cue == ECombatCue::DangerArea || Cue == ECombatCue::HeavyImpact;
}

bool IsLasting(const ECombatCue Cue)
{
    return Cue == ECombatCue::UnleashChannel || Cue == ECombatCue::UnleashAura || Cue == ECombatCue::HeavyWindUp || Cue == ECombatCue::DangerArea
        || Cue == ECombatCue::WeaponGlow;
}
}

FCombatPlace RoadsOfJade::PlaceOf(const FCombatCue& Cue, const FCombatEncounter& Fight, const double GroundZ)
{
    const auto OnGround = [GroundZ](const FIntPoint Cm) { return FVector(Cm.X, Cm.Y, GroundZ); };
    const FCombatant* Source = Fight.Find(Cue.SourceId);
    const FCombatant* Target = Fight.Find(Cue.TargetId);
    FCombatPlace Place;
    if (!Source)
    {
        return Place;
    }
    const FVector From = OnGround(Source->PositionCm);
    const FVector To = Target ? OnGround(Target->PositionCm) : From;
    Place.At = Cue.Cue == ECombatCue::Hit ? To + FVector(0.0, 0.0, HitHeightCm) : From;
    Place.Facing = (To - From).Rotation();
    if (const FEnemyAttack* Attack = IsDanger(Cue.Cue) ? Source->Attack : nullptr)
    {
        const bool bLane = Attack->Area == EAttackArea::Lane;
        Place.LengthCm = static_cast<float>(bLane ? Attack->LengthCm : 2 * Attack->LengthCm);
        Place.WidthCm = static_cast<float>(bLane ? 2 * Attack->HalfWidthCm : 2 * Attack->LengthCm);
        if (Cue.Cue != ECombatCue::HeavyWindUp)
        {
            Place.At = OnGround(Source->AreaFromCm);
            Place.Facing = bLane ? (OnGround(Source->AreaToCm) - Place.At).Rotation() : Place.Facing;
        }
    }
    return Place;
}

FName RoadsOfJade::GetStrikingWeapon(const FCombatant* Source, const FName AbilityId)
{
    const FCombatAbility* Ability = GetBaseCombatRules().FindAbility(AbilityId);
    return Source && Source->Kind == ECombatantKind::Player && (!Ability || Ability->Element.IsNone()) ? Source->Weapon : NAME_None;
}

bool FCombatCueReader::Read(const FCombatEncounter& Fight, TArray<FCombatCue>& OutCues)
{
    const TArray<FCombatEvent>& Events = Fight.GetEvents();
    const bool bNew = &Fight != Seen || Events.Num() < Cursor;
    if (bNew)
    {
        // What happened before is over.
        Seen = &Fight;
        Cursor = Events.Num();
        Channels.Reset();
        Unleashed.Reset();
    }
    for (; Cursor < Events.Num(); ++Cursor)
    {
        const FCombatEvent& Event = Events[Cursor];
        const FCombatant* Source = Fight.Find(Event.SourceId);
        const FCombatant* Target = Fight.Find(Event.TargetId);
        FCombatCue Cue;
        Cue.SourceId = Event.SourceId;
        Cue.TargetId = Event.TargetId;
        Cue.Subject = Event.AbilityId;
        Cue.HitIndex = Event.HitIndex;
        Cue.TargetFamily = Target ? Target->Family : NAME_None;
        Cue.bUnleashed = Unleashed.Contains(Event.SourceId);
        const auto Add = [&OutCues, &Cue](const ECombatCue Kind, const float Seconds = 0.0f)
        {
            Cue.Cue = Kind;
            Cue.bEnds = false;
            Cue.Seconds = Seconds;
            OutCues.Add(Cue);
        };
        const auto End = [&OutCues, &Cue](const ECombatCue Kind)
        {
            Cue.Cue = Kind;
            Cue.bEnds = true;
            OutCues.Add(Cue);
        };
        switch (Event.Type)
        {
        case ECombatEventType::UnleashChannel:
            Channels.Add(Event.SourceId);
            Add(ECombatCue::UnleashChannel, Event.Amount / 1000.0f);
            break;
        case ECombatEventType::Unleashed:
            Channels.Remove(Event.SourceId);
            Unleashed.Add(Event.SourceId);
            End(ECombatCue::UnleashChannel);
            Add(ECombatCue::UnleashSuccess);
            Add(ECombatCue::UnleashAura, Event.Amount / 1000.0f);
            break;
        case ECombatEventType::UnleashEnded:
            // The same event ends the channel and the unleashing.
            if (Channels.Remove(Event.SourceId) > 0)
            {
                End(ECombatCue::UnleashChannel);
                Add(ECombatCue::UnleashAbort);
            }
            else
            {
                Unleashed.Remove(Event.SourceId);
                End(ECombatCue::UnleashAura);
                // The time runs out for the absent too, but there is nobody to see.
                if (Source && !Source->bGone)
                {
                    Add(ECombatCue::UnleashEnd);
                }
            }
            break;
        case ECombatEventType::Hit:
            Cue.Weapon = GetStrikingWeapon(Source, Event.AbilityId);
            if (!Cue.Weapon.IsNone())
            {
                Add(ECombatCue::Swing);
            }
            Add(ECombatCue::Hit);
            break;
        case ECombatEventType::AttackWindUp:
            // Light attacks show no warning (owner decision 87).
            if (Source && Source->Attack && Source->Attack->bHeavy && Source->Attack->Id == Event.AbilityId)
            {
                Add(ECombatCue::HeavyWindUp, Event.Amount / 1000.0f);
                if (Source->Tier == EEncounterTier::Unique)
                {
                    Add(ECombatCue::DangerArea, Event.Amount / 1000.0f);
                }
            }
            break;
        case ECombatEventType::AreaStruck:
        case ECombatEventType::CastInterrupted:
            End(ECombatCue::HeavyWindUp);
            End(ECombatCue::DangerArea);
            if (Event.Type == ECombatEventType::AreaStruck)
            {
                Add(ECombatCue::HeavyImpact);
            }
            break;
        default:
            break;
        }
    }
    return bNew;
}

const FCombatEffect* RoadsOfJade::FindCombatEffect(const UCombatEffectSet& Set, const FCombatCue& Cue, const TConstArrayView<FName> Reasons)
{
    const FName Surface = Set.Surfaces.FindRef(Cue.TargetFamily);
    return Set.Effects.FindByPredicate([&](const FCombatEffect& Entry)
    {
        return Entry.Cue == Cue.Cue && (Entry.Subject.IsNone() || Entry.Subject == Cue.Subject || Entry.Subject == Cue.Weapon)
            && (Entry.Surface.IsNone() || Entry.Surface == Surface) && (!Entry.bUnleashed || Cue.bUnleashed)
            && (Entry.Reason.IsNone() || Reasons.Contains(Entry.Reason));
    });
}

int32 RoadsOfJade::PickTake(const int32 Takes, const int32 Last, FRandomStream& Random)
{
    return Takes < 2 || Last < 0 || Last >= Takes ? Random.RandRange(0, FMath::Max(0, Takes - 1)) : (Last + Random.RandRange(1, Takes - 1)) % Takes;
}

ACombatEffects::ACombatEffects()
{
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickGroup = TG_PostPhysics;
    // Together 25 of the engine's 32 voices; the rest is for what lasts on the player.
    const TPair<int32, EMaxConcurrentResolutionRule::Type> Limits[] = { { 6, EMaxConcurrentResolutionRule::StopFarthestThenOldest }, { 6, EMaxConcurrentResolutionRule::StopOldest },
        { 6, EMaxConcurrentResolutionRule::StopFarthestThenOldest }, { 4, EMaxConcurrentResolutionRule::StopQuietest }, { 3, EMaxConcurrentResolutionRule::StopFarthestThenOldest } };
    const TCHAR* Names[] = { TEXT("DangerVoices"), TEXT("OwnVoices"), TEXT("OtherVoices"), TEXT("DecorVoices"), TEXT("OtherLastingVoices") };
    for (int32 Index = 0; Index < UE_ARRAY_COUNT(Voices); ++Index)
    {
        Voices[Index] = CreateDefaultSubobject<USoundConcurrency>(Names[Index]);
        Voices[Index]->Concurrency.SetMaxCount(Limits[Index].Key);
        Voices[Index]->Concurrency.ResolutionRule = Limits[Index].Value;
    }
}

USoundConcurrency* ACombatEffects::GetVoices(const FCombatSoundRoute& Route, const bool bOwn, const bool bLasting) const
{
    return Route.Concurrency ? Route.Concurrency.Get() : Set && &Route == &Set->Danger ? Voices[0].Get() : bLasting ? (bOwn ? nullptr : Voices[4].Get()) : Set && &Route == &Set->Own ? Voices[1].Get()
        : Set && &Route == &Set->Decor ? Voices[3].Get() : Voices[2].Get();
}

void ACombatEffects::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
#if !UE_SERVER
    for (const FRunning& Aura : Running)
    {
        if (Aura.Cue != ECombatCue::UnleashAura)
        {
            continue;
        }
        for (const TWeakObjectPtr<UFXSystemComponent>& Effect : Aura.Effects)
        {
            UNiagaraComponent* Light = Cast<UNiagaraComponent>(Effect.Get());
            if (const TOptional<FVector> Body = Light ? GetBodyOffset(Aura.SourceId, Light->GetComponentLocation()) : TOptional<FVector>())
            {
                Light->SetVariableVec3(TEXT("User.Leib"), *Body);
            }
        }
    }
    static const TArray<FName> JointNames = []
    {
        TArray<FName> Names;
        for (int32 Index = 0; Index < UE_ARRAY_COUNT(JointBones); ++Index)
        {
            Names.Add(*FString::Printf(TEXT("User.G%d"), Index));
        }
        return Names;
    }();
    for (auto Entry = Jointed.CreateIterator(); Entry; ++Entry)
    {
        UNiagaraComponent* Effect = Cast<UNiagaraComponent>(Entry.Key().Get());
        const FWorn* Worn = Weapons.Find(Entry.Value());
        if (!Effect || !Effect->IsActive() || !Worn || !Worn->Figure.IsValid())
        {
            Entry.RemoveCurrent();
            continue;
        }
        const TArray<FVector> Joints = GetJoints(*Worn->Figure, Effect->GetComponentLocation());
        for (int32 Joint = 0; Joint < Joints.Num(); ++Joint)
        {
            Effect->SetVariableVec3(JointNames[Joint], Joints[Joint]);
        }
    }
#endif
    for (TPair<int32, FWorn>& Weapon : Weapons)
    {
        FWorn& Worn = Weapon.Value;
        if (!Worn.Blade.IsValid() || DeltaSeconds <= 0.0f)
        {
            Worn.Last.Reset();
            continue;
        }
        const FTransform& Blade = Worn.Blade->GetComponentTransform();
        const FVector Base = Blade.GetLocation();
        const FVector Middle = Blade.TransformPosition(FVector(BladeMiddle * Worn.BladeCm, 0.0, 0.0));
        const FVector Tip = Blade.TransformPosition(FVector(Worn.BladeCm, 0.0, 0.0));
        const FVector Figure = Worn.Figure.IsValid() ? Worn.Figure->GetComponentLocation() : FVector::ZeroVector;
        if (!Worn.Last || FVector::Dist(Base, Worn.Last->Base) > JumpCm)
        {
            Worn.Last = { Middle, Base, Tip, Figure };
            Worn.Speed = Worn.Tempo = FVector::ZeroVector;
        }
        const FVector Moved = Middle - Worn.Last->Middle;
        Worn.Speed = FMath::VInterpTo(Worn.Speed, (Moved - (Figure - Worn.Last->Figure)) / DeltaSeconds, DeltaSeconds, SpeedRate);
        Worn.Tempo = FMath::VInterpTo(Worn.Tempo, (Moved - (Base - Worn.Last->Base)) / DeltaSeconds, DeltaSeconds, SpeedRate);
        const FBladeStrike Strike = Worn.Strike ? Worn.Strike() : FBladeStrike();
        // A strike that has just begun has no last moment of its own yet.
        const float ClipSeconds = Strike.Number == Worn.Shown.Number ? Strike.Time - Worn.Shown.Time : DeltaSeconds;
        if (Strike.Number <= 0)
        {
            Worn.Force = 0.0f;
        }
        else if (ClipSeconds > 0.5f * DeltaSeconds)
        {
            // While the clip almost stands, a turn of the figure or a blend would count many times over: the last value stays.
            Worn.Force = static_cast<float>(FMath::SmoothStep(TrailFrom, TrailFull, (Tip - Worn.Last->Tip - (Figure - Worn.Last->Figure)).Size() / ClipSeconds));
        }
        if (const FVector Way = Tip - Worn.Last->Tip - (Figure - Worn.Last->Figure); Way.Size() > CutFrom * DeltaSeconds)
        {
            Worn.Cut = Way.GetSafeNormal();
        }
        Worn.Shown = Strike;
        Worn.Last = { Middle, Base, Tip, Figure };
#if !UE_SERVER
        const FBladeMotion Motion = GetBladeMotion(Weapon.Key);
        for (const FRunning& Glow : Running)
        {
            if (Glow.Cue != ECombatCue::WeaponGlow || Glow.SourceId != Weapon.Key)
            {
                continue;
            }
            for (const TWeakObjectPtr<UFXSystemComponent>& Effect : Glow.Effects)
            {
                if (UNiagaraComponent* Flames = Cast<UNiagaraComponent>(Effect.Get()))
                {
                    Flames->SetVariableVec3(TEXT("User.Tempo"), Motion.Tempo);
                    Flames->SetVariableFloat(TEXT("User.Schwung"), Motion.Swing);
                    Flames->SetVariableFloat(TEXT("User.Hieb"), static_cast<float>(Motion.Strike.Number));
                    Flames->SetVariableFloat(TEXT("User.Kraft"), Motion.Force);
                    Flames->SetVariableFloat(TEXT("User.Gross"), Motion.Strike.bBig ? 1.0f : 0.0f);
                }
            }
        }
#endif
    }
    PlaceHits();
}

void ACombatEffects::PlaceHits()
{
    for (const FFreshHit& Fresh : FreshHits)
    {
        const TOptional<FVector> Point = HitPoints && !Fresh.bHeld ? HitPoints(Fresh.SourceId, Fresh.TargetId, Fresh.bWeapon) : TOptional<FVector>();
        const FVector Cut = Fresh.bWeapon ? GetBladeMotion(Fresh.SourceId).Cut : FVector::ZeroVector;
        for (const TWeakObjectPtr<UFXSystemComponent>& Effect : Fresh.Effects)
        {
            if (Effect.IsValid() && Point)
            {
                Effect->SetWorldLocation(*Point);
            }
#if !UE_SERVER
            if (UNiagaraComponent* Sparks = Cast<UNiagaraComponent>(Effect.Get()))
            {
                // Always set, because the systems of hits come from the pool.
                Sparks->SetVariableVec3(TEXT("User.Schlag"), Cut.IsZero() ? Sparks->GetForwardVector() : Cut);
            }
#endif
        }
    }
    FreshHits.Reset();
}

void ACombatEffects::SetUp(UCombatEffectSet* InSet)
{
    Set = InSet;
#if WITH_EDITORONLY_DATA && !UE_SERVER
    // An uncooked system compiles when it is first used, up to half a second too late for the blow.
    for (const FCombatEffect& Entry : Set ? Set->Effects : TArray<FCombatEffect>())
    {
        for (const FCombatEffectLayer* Layer : { &Entry.Signal, &Entry.Body, &Entry.Decor, &Entry.Extra })
        {
            if (UNiagaraSystem* System = Cast<UNiagaraSystem>(Layer->Effect))
            {
                System->WaitForCompilationComplete();
            }
        }
    }
#endif
}

void ACombatEffects::Follow(const FCombatEncounter& Fight, const int32 OwnId, const FEffectLevels& Levels, USceneComponent* OwnFigure,
    const FVector CameraAt, const double GroundZ)
{
    if (!Set)
    {
        return;
    }
    if (OwnFigure && RootComponent->GetAttachParent() != OwnFigure)
    {
        RootComponent->AttachToComponent(OwnFigure, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
        RootComponent->SetWorldLocation(FVector(OwnFigure->GetComponentLocation().X, OwnFigure->GetComponentLocation().Y, GroundZ));
    }
    TArray<FCombatCue> New;
    if (Cues.Read(Fight, New))
    {
        for (FRunning& Lasting : Running)
        {
            Stop(Lasting);
        }
        Running.Reset();
        Awaited.Reset();
        for (TPair<int32, FWorn>& Weapon : Weapons)
        {
            Weapon.Value.Glow = FGlow();
        }
        for (TPair<int32, FUnleashing>& Player : Unleashings)
        {
            Player.Value.Skin.TakeOff();
        }
        Unleashings.Reset();
    }
    // The hit shows and sounds when the blade lands, not when a sudden blow is reported.
    for (int32 Index = 0; Index < Awaited.Num();)
    {
        if (WaitsForBlade(Awaited[Index]))
        {
            ++Index;
            continue;
        }
        Start(Awaited[Index], Fight, OwnId, Levels, CameraAt, GroundZ);
        Awaited.RemoveAt(Index);
    }
    for (const FCombatCue& Cue : New)
    {
        if (!Cue.bEnds)
        {
            if (WaitsForBlade(Cue))
            {
                // This blow has taken the blade from an earlier one that still waited.
                for (int32 Index = Awaited.Num() - 1; Index >= 0; --Index)
                {
                    if (Awaited[Index].SourceId == Cue.SourceId && Awaited[Index].Subject != Cue.Subject)
                    {
                        Start(Awaited[Index], Fight, OwnId, Levels, CameraAt, GroundZ);
                        Awaited.RemoveAt(Index);
                    }
                }
                Awaited.Add(Cue);
                continue;
            }
            Start(Cue, Fight, OwnId, Levels, CameraAt, GroundZ);
            continue;
        }
        StopAll(Cue.Cue, Cue.SourceId);
    }
    // Who leaves the zone takes the aura along, although the unleashing goes on.
    for (int32 Index = Running.Num() - 1; Index >= 0; --Index)
    {
        if (const FCombatant* Source = Fight.Find(Running[Index].SourceId); !Source || Source->bGone)
        {
            Stop(Running[Index]);
            Running.RemoveAt(Index);
        }
    }
    FollowWeapons(Fight, OwnId, Levels, CameraAt, GroundZ);
    FollowSkins(Fight, OwnId, Levels, CameraAt);
}

void ACombatEffects::FollowSkins(const FCombatEncounter& Fight, const int32 OwnId, const FEffectLevels& Levels, const FVector CameraAt)
{
    if (Set->Skins.IsEmpty() && !Set->SkinHair)
    {
        return;
    }
    TArray<TPair<int32, double>> Seen;
    for (const TPair<int32, FWorn>& Weapon : Weapons)
    {
        const FCombatant* Player = Fight.Find(Weapon.Key);
        FUnleashTimes& Times = Unleashings.FindOrAdd(Weapon.Key).Times;
        Times.Advance(Player && !Player->bGone ? Player->UnleashState : EUnleashState::None, GetWorld()->GetDeltaSeconds());
        if (Times.Channel && Weapon.Value.Figure.IsValid())
        {
            Seen.Emplace(Weapon.Key, FVector::Dist(CameraAt, Weapon.Value.Figure->GetComponentLocation()));
        }
    }
    const TArray<int32> Chosen = ChooseSkins(Seen, OwnId, Levels[EEffectSource::Others]);
    for (TPair<int32, FUnleashing>& Player : Unleashings)
    {
        FUnleashSkin& Skin = Player.Value.Skin;
        if (!Chosen.Contains(Player.Key))
        {
            if (Skin.IsOn())
            {
                Skin.TakeOff();
            }
            continue;
        }
        if (!Skin.IsOn())
        {
            Skin.PutOn(*Weapons[Player.Key].Figure, *Set);
        }
        Skin.Show(GetSkinLight(Player.Value.Times));
    }
}

void ACombatEffects::SetWeapon(const int32 PlayerId, USceneComponent* Blade, const float BladeCm, const TArray<FName>& Reasons, const int32 Stage,
    USkeletalMeshComponent* Figure, TFunction<FBladeStrike()> Strike)
{
    FWorn& Worn = Weapons.FindOrAdd(PlayerId);
    Worn.Blade = Blade;
    Worn.BladeCm = BladeCm;
    Worn.Reasons = Reasons;
    Worn.Stage = FMath::Clamp(Stage, 0, 5);
    Worn.Figure = Figure;
    Worn.Strike = MoveTemp(Strike);
}

FBladeMotion ACombatEffects::GetBladeMotion(const int32 PlayerId) const
{
    const FWorn* Worn = Weapons.Find(PlayerId);
    return Worn ? FBladeMotion{ Worn->Tempo, static_cast<float>(FMath::Min(Worn->Speed.Size() / FullSwing, 1.0)), Worn->Shown, Worn->Force, Worn->Cut } : FBladeMotion();
}

TOptional<FVector> ACombatEffects::GetBodyOffset(const int32 PlayerId, const FVector From) const
{
    static const FName Pelvis(TEXT("pelvis"));
    const FWorn* Worn = Weapons.Find(PlayerId);
    if (!Worn || !Worn->Figure.IsValid() || !Worn->Figure->DoesSocketExist(Pelvis))
    {
        return {};
    }
    const FVector Offset = Worn->Figure->GetSocketLocation(Pelvis) - From;
    return FVector(Offset.X, Offset.Y, 0.0);
}

void ACombatEffects::FollowWeapons(const FCombatEncounter& Fight, const int32 OwnId, const FEffectLevels& Levels, const FVector CameraAt, const double GroundZ)
{
    for (TPair<int32, FWorn>& Weapon : Weapons)
    {
        FWorn& Worn = Weapon.Value;
        FGlow Wanted;
        const FCombatant* Player = Fight.Find(Weapon.Key);
        if (Worn.Blade.IsValid() && Player && !Player->Weapon.IsNone() && !Player->bGone && !Player->IsDefeated())
        {
            Wanted.Reasons = Worn.Reasons;
            Wanted.bUnleashed = Player->UnleashState == EUnleashState::Active;
            Wanted.Level = Levels[Weapon.Key == OwnId ? EEffectSource::Own : EEffectSource::Others];
            if (Wanted.Reasons.IsEmpty() && Wanted.bUnleashed)
            {
                Wanted.Reasons.Add(NAME_None);
            }
        }
        if (Wanted == Worn.Glow)
        {
            continue;
        }
        Worn.Glow = Wanted;
        StopAll(ECombatCue::WeaponGlow, Weapon.Key);
        for (const FName Reason : Wanted.Reasons)
        {
            FCombatCue Cue;
            Cue.Cue = ECombatCue::WeaponGlow;
            Cue.SourceId = Weapon.Key;
            Cue.Subject = Reason;
            Cue.bUnleashed = Wanted.bUnleashed;
            Start(Cue, Fight, OwnId, Levels, CameraAt, GroundZ);
        }
    }
}

void ACombatEffects::StopAll(const ECombatCue Cue, const int32 SourceId)
{
    for (int32 Index = Running.Num() - 1; Index >= 0; --Index)
    {
        if (Running[Index].Cue == Cue && Running[Index].SourceId == SourceId)
        {
            Stop(Running[Index]);
            Running.RemoveAt(Index);
        }
    }
}

TArray<FCombatPart> ACombatEffects::Choose(const FCombatCue& Cue, const bool bOwn, const FEffectLevels& Levels, const double DistanceCm)
{
    TArray<FCombatPart> Parts;
    // A hit with the weapon burns as the blade does; a spell has no part in it.
    const FWorn* Worn = Cue.Cue == ECombatCue::WeaponGlow || (Cue.Cue == ECombatCue::Hit && !Cue.Weapon.IsNone()) ? Weapons.Find(Cue.SourceId) : nullptr;
    const FCombatEffect* Entry = FindCombatEffect(*Set, Cue, Worn ? Worn->Reasons : TArray<FName>());
    if (!Entry)
    {
        return Parts;
    }
    Foreign.RemoveAll([](const TWeakObjectPtr<UFXSystemComponent>& Effect) { return !Effect.IsValid() || !Effect->IsActive(); });
    // shortcut: nobody is in a group yet; Group comes with #142.
    const EEffectSource Source = bOwn ? EEffectSource::Own : EEffectSource::Others;
    const TPair<EEffectLayer, const FCombatEffectLayer*> Stack[] = { { EEffectLayer::Signal, &Entry->Signal }, { EEffectLayer::Body, &Entry->Body },
        { EEffectLayer::Decor, &Entry->Decor }, { EEffectLayer::Extra, &Entry->Extra } };
    for (const TPair<EEffectLayer, const FCombatEffectLayer*>& Layer : Stack)
    {
        // A burning blade walks about, and only its start is checked: the distance then says nothing about later.
        // shortcut: blades far away fill the budget like near ones; check them while they burn once crowds are larger.
        if (!ShowEffectLayer(Layer.Key, Source, Levels, Cue.Cue == ECombatCue::WeaponGlow ? 0.0 : DistanceCm, Foreign.Num()))
        {
            continue;
        }
        const bool bDecor = Layer.Key == EEffectLayer::Decor || Layer.Key == EEffectLayer::Extra;
        FCombatPart& Part = Parts.AddDefaulted_GetRef();
        Part.Effect = Layer.Value->Effect;
        Part.Entry = Entry;
        Part.Stage = Worn ? static_cast<float>(Worn->Stage) : 0.0f;
        Part.Route = bDecor ? &Set->Decor : IsDanger(Cue.Cue) ? &Set->Danger : bOwn ? &Set->Own : &Set->Others;
        Part.Volume = Part.Route->Volume;
        if (!Layer.Value->Sounds.IsEmpty())
        {
            int32& Last = LastTakes.FindOrAdd(Layer.Value, INDEX_NONE);
            Last = PickTake(Layer.Value->Sounds.Num(), Last, Random);
            Part.Sound = Layer.Value->Sounds[Last];
        }
    }
    return Parts;
}

FName RoadsOfJade::FindAnchor(const USceneComponent* Figure, const ECombatAnchor Anchor)
{
    // A figure without a socket for the shield wears it on the forearm.
    const TArray<FName> Names = Anchor == ECombatAnchor::Hip ? TArray<FName>{ TEXT("pelvis") } : Anchor == ECombatAnchor::Hand ? TArray<FName>{ TEXT("hand_r") }
        : Anchor == ECombatAnchor::Shield ? TArray<FName>{ TEXT("Shield"), TEXT("lowerarm_l") } : TArray<FName>();
    const FName* Found = Figure ? Names.FindByPredicate([Figure](const FName Name) { return Figure->DoesSocketExist(Name); }) : nullptr;
    return Found ? *Found : NAME_None;
}

TArray<FVector> RoadsOfJade::GetJoints(const USceneComponent& Figure, const FVector From)
{
    TArray<FVector> Joints;
    for (const TCHAR* Bone : JointBones)
    {
        Joints.Add(Figure.GetSocketLocation(Bone) - From);
    }
    return Joints;
}

void RoadsOfJade::HoldOn(USceneComponent& Effect, const USceneComponent& Figure, const FRotator Facing)
{
    Effect.SetUsingAbsoluteRotation(true);
    // Before it turns: a component that faces there already, but by way of the bone, would keep the turn to the bone.
    Effect.UpdateComponentToWorld();
    Effect.SetWorldRotation(Facing);
    Effect.SetRelativeScale3D(FVector::OneVector / Figure.GetRelativeScale3D());
}

void RoadsOfJade::SetEffectValues(UNiagaraComponent& Effect, const FCombatEffect& Entry)
{
#if !UE_SERVER
    Effect.SetUserParametersToDefaultValues();
    for (const TPair<FName, float>& Value : Entry.Numbers)
    {
        Effect.SetVariableFloat(FName(TEXT("User.") + Value.Key.ToString()), Value.Value);
    }
    for (const TPair<FName, FLinearColor>& Value : Entry.Colors)
    {
        Effect.SetVariableLinearColor(FName(TEXT("User.") + Value.Key.ToString()), Value.Value);
    }
#endif
}

bool ACombatEffects::WaitsForBlade(const FCombatCue& Cue) const
{
    const FWorn* Worn = Cue.Cue == ECombatCue::Hit && !Cue.Weapon.IsNone() ? Weapons.Find(Cue.SourceId) : nullptr;
    return Worn && Worn->Strike && Worn->Strike().ToHit > 0.0f;
}

void ACombatEffects::Start(const FCombatCue& Cue, const FCombatEncounter& Fight, const int32 OwnId, const FEffectLevels& Levels,
    const FVector CameraAt, const double GroundZ)
{
    const bool bOwn = Cue.SourceId == OwnId;
    const bool bLasting = IsLasting(Cue.Cue);
    const bool bJointed = Cue.Cue == ECombatCue::UnleashChannel || Cue.Cue == ECombatCue::UnleashSuccess || Cue.Cue == ECombatCue::UnleashAura;
    // What lasts on the own character moves with it; everything else stays where it happened.
    const bool bGlow = Cue.Cue == ECombatCue::WeaponGlow;
    const FWorn* Worn = bGlow ? Weapons.Find(Cue.SourceId) : nullptr;
    USceneComponent* Carrier = bGlow ? Worn->Blade.Get() : bOwn && bLasting && RootComponent->GetAttachParent() ? RootComponent.Get() : nullptr;
    FCombatPlace Place = bGlow ? FCombatPlace{ FVector::ZeroVector, Carrier->GetComponentRotation(), Worn->BladeCm } : PlaceOf(Cue, Fight, GroundZ);
    if (Carrier)
    {
        // The figure glides after the server's steps; what it carries starts at the figure, not at the step ahead.
        Place.At = Carrier->GetComponentLocation();
    }
    const TArray<FCombatPart> Parts = Choose(Cue, bOwn, Levels, FVector::Dist(CameraAt, Place.At));
    if (Parts.IsEmpty())
    {
        return;
    }
    // On the figure instead: all parts belong to one entry.
    const FWorn* Holder = bGlow ? nullptr : Weapons.Find(Cue.SourceId);
    const FName Bone = Holder ? FindAnchor(Holder->Figure.Get(), Parts[0].Entry->Anchor) : NAME_None;
    if (!Bone.IsNone())
    {
        Carrier = Holder->Figure.Get();
        Place.At = Carrier->GetSocketLocation(Bone);
    }
    FRunning Lasting{ Cue.Cue, Cue.SourceId, Cue.Subject };
    for (const FCombatPart& Part : Parts)
    {
        if (Part.Sound)
        {
            // Built by hand: the class has to be set before it plays, and the engine's helpers play at once.
            UAudioComponent* Sound = NewObject<UAudioComponent>(this);
            Sound->bAutoActivate = false;
            Sound->bAutoDestroy = true;
            Sound->SetSound(Part.Sound);
            Sound->SoundClassOverride = Part.Route->Class;
            Sound->AttenuationSettings = Part.Route->Attenuation;
            if (USoundConcurrency* Limit = GetVoices(*Part.Route, bOwn, bLasting))
            {
                Sound->ConcurrencySet.Add(Limit);
            }
            Sound->SetVolumeMultiplier(Part.Volume);
            Sound->SetWorldLocation(Place.At);
            Sound->RegisterComponent();
            if (Carrier)
            {
                Sound->AttachToComponent(Carrier, FAttachmentTransformRules::KeepWorldTransform, Bone);
            }
            Sound->Play();
            UE_LOG(LogCombatEffects, Verbose, TEXT("%s: %s, playing %d"), *UEnum::GetValueAsString(Cue.Cue), *Part.Sound->GetName(), Sound->IsPlaying());
            if (Sound->IsPlaying())
            {
                Lasting.Sounds.Add(Sound);
            }
            else
            {
                // Without an audio device it would never end by itself.
                Sound->DestroyComponent();
            }
        }
#if !UE_SERVER
        if (UNiagaraSystem* System = Cast<UNiagaraSystem>(Part.Effect))
        {
            // Moments come from the pool; what lasts is destroyed once it has faded.
            const ENCPoolMethod Pool = bLasting ? ENCPoolMethod::None : ENCPoolMethod::AutoRelease;
            UNiagaraComponent* Effect = Carrier
                ? UNiagaraFunctionLibrary::SpawnSystemAttached(System, Carrier, Bone, Place.At, Place.Facing, EAttachLocation::KeepWorldPosition, true, false, Pool)
                : UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, System, Place.At, Place.Facing, FVector::OneVector, true, false, Pool);
            if (Effect && bGlow)
            {
                // It grows and shrinks with the figure, also when it starts while the figure is large.
                Effect->SetRelativeScale3D(FVector::OneVector);
            }
            if (Effect && (bGlow || !Bone.IsNone() || bJointed || Cue.Cue == ECombatCue::Hit))
            {
                // After the pose of the figure and Tick; before them the flames would trail the blade by a frame, the aura
                // the body, and a hit would begin in the middle of its target.
                Effect->SetTickBehavior(ENiagaraTickBehavior::UseComponentTickGroup);
                Effect->SetTickGroup(TG_PostUpdateWork);
            }
            if (Effect)
            {
                SetEffectValues(*Effect, *Part.Entry);
                // What the game knows goes last.
                Effect->SetVariableFloat(TEXT("User.Seconds"), Cue.Seconds);
                Effect->SetVariableFloat(TEXT("User.Length"), Place.LengthCm);
                Effect->SetVariableFloat(TEXT("User.Width"), Place.WidthCm);
                // Always, also 0: moments come from the pool and may still carry the stage of somebody else.
                Effect->SetVariableFloat(TEXT("User.Stufe"), Part.Stage);
                Effect->Activate();
                if (!Bone.IsNone())
                {
                    // Last, because a system attaches itself again when it is activated.
                    HoldOn(*Effect, *Carrier, Place.Facing);
                }
                UE_LOG(LogCombatEffects, Verbose, TEXT("%s: %s, active %d"), *UEnum::GetValueAsString(Cue.Cue), *System->GetName(), Effect->IsActive());
                Lasting.Effects.Add(Effect);
                Jointed.Remove(Effect);
                if (bJointed)
                {
                    Jointed.Add(Effect, Cue.SourceId);
                }
                if (!bOwn)
                {
                    Foreign.Add(Effect);
                }
            }
        }
#endif
    }
    if (Cue.Cue == ECombatCue::Hit)
    {
        FreshHits.Add({ Cue.SourceId, Cue.TargetId, !Cue.Weapon.IsNone(), !Bone.IsNone(), Lasting.Effects });
    }
    if (bLasting)
    {
        Running.Add(MoveTemp(Lasting));
    }
}

void ACombatEffects::Stop(FRunning& Lasting)
{
    for (const TWeakObjectPtr<UFXSystemComponent>& Effect : Lasting.Effects)
    {
        if (Effect.IsValid())
        {
            Effect->Deactivate();
        }
    }
    for (const TWeakObjectPtr<UAudioComponent>& Sound : Lasting.Sounds)
    {
        if (Sound.IsValid())
        {
            Sound->FadeOut(FadeSeconds, 0.0f);
        }
    }
}

bool ACombatEffects::ShowsDangerArea(const FName Attack) const
{
    FCombatCue Cue;
    Cue.Cue = ECombatCue::DangerArea;
    Cue.Subject = Attack;
    const FCombatEffect* Entry = Set ? FindCombatEffect(*Set, Cue) : nullptr;
#if UE_SERVER
    return false;
#else
    return Entry && Cast<UNiagaraSystem>(Entry->Signal.Effect);
#endif
}

bool ACombatEffects::IsRunning(const ECombatCue Cue, const int32 SourceId, const TOptional<FName>& Subject) const
{
    return Running.ContainsByPredicate([&](const FRunning& Lasting)
    {
        return Lasting.Cue == Cue && Lasting.SourceId == SourceId && (!Subject || Lasting.Subject == *Subject);
    });
}
