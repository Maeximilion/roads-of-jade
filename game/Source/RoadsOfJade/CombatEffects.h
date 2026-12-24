#pragma once

#include "CoreMinimal.h"
#include "ArenaStrike.h"
#include "CombatRules.h"
#include "EffectLevels.h"
#include "UnleashSkin.h"
#include "Engine/DataAsset.h"
#include "GameFramework/Actor.h"
#include "CombatEffects.generated.h"

class UFXSystemAsset;
class UFXSystemComponent;
class UAudioComponent;
class UMaterialInterface;
class UNiagaraComponent;
class USkeletalMeshComponent;
class USoundAttenuation;
class USoundBase;
class USoundClass;
class USoundConcurrency;

// Moments of a fight that can be heard and seen (docs/combat-effects.md). The client derives them from the server's
// events; none of them changes the fight. BlueprintType, here and below, lets the scripts that build the set reach it.
UENUM(BlueprintType)
enum class ECombatCue : uint8
{
    // Lasts from Tab to the success or the abort.
    UnleashChannel,
    UnleashAbort,
    UnleashSuccess,
    // Lasts from the success to the end.
    UnleashAura,
    UnleashEnd,
    // A weapon attack of a player, at the attacker; the server reports it together with its hit.
    Swing,
    Hit,
    // A heavy attack of any enemy, at the enemy. Lasts to the impact.
    HeavyWindUp,
    // Its area on the ground, for Uniques only. Lasts to the impact.
    DangerArea,
    HeavyImpact,
    // The blade of a weapon with an element or an upgrade, or of an unleashed player. Lasts as long as it is worn, and
    // starts anew when the unleashing begins or ends.
    WeaponGlow,
};

// What one layer class of an effect plays; both parts are optional.
USTRUCT(BlueprintType)
struct FCombatEffectLayer
{
    GENERATED_BODY()

    // Takes; one is drawn each time, never the same twice in a row.
    UPROPERTY(EditAnywhere, Category = "Effect")
    TArray<TObjectPtr<USoundBase>> Sounds;

    // A Niagara system. It gets the numbers User.Seconds, User.Length and User.Width.
    UPROPERTY(EditAnywhere, Category = "Effect")
    TObjectPtr<UFXSystemAsset> Effect;
};

// What an effect holds on to.
UENUM(BlueprintType)
enum class ECombatAnchor : uint8
{
    // The place of its cue (docs/combat-effects.md).
    Place,
    // Of the figure that causes the cue; the effect moves with it.
    Hip,
    Hand,
    Shield,
};

USTRUCT(BlueprintType)
struct FCombatEffect
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category = "Effect")
    ECombatCue Cue = ECombatCue::Hit;

    // The attack, ability or weapon, for example RoadBanditCleave or Hengdao; for WeaponGlow its reason, for example Fire
    // or Plus7. None for all.
    UPROPERTY(EditAnywhere, Category = "Effect")
    FName Subject;

    // What is hit, from UCombatEffectSet::Surfaces; none for all.
    UPROPERTY(EditAnywhere, Category = "Effect")
    FName Surface;

    // Only while the attacker is unleashed.
    UPROPERTY(EditAnywhere, Category = "Effect")
    bool bUnleashed = false;

    // For Hit: only with a weapon that glows for this reason, for example Fire; none for all.
    UPROPERTY(EditAnywhere, Category = "Effect")
    FName Reason;

    UPROPERTY(EditAnywhere, Category = "Effect")
    ECombatAnchor Anchor = ECombatAnchor::Place;

    // Values for the user parameters of the systems below, without the prefix User. One system with other values is
    // another effect; what is not named here has the default of the system.
    UPROPERTY(EditAnywhere, Category = "Effect")
    TMap<FName, float> Numbers;

    UPROPERTY(EditAnywhere, Category = "Effect")
    TMap<FName, FLinearColor> Colors;

    UPROPERTY(EditAnywhere, Category = "Effect")
    FCombatEffectLayer Signal;

    UPROPERTY(EditAnywhere, Category = "Effect")
    FCombatEffectLayer Body;

    UPROPERTY(EditAnywhere, Category = "Effect")
    FCombatEffectLayer Decor;

    UPROPERTY(EditAnywhere, Category = "Effect")
    FCombatEffectLayer Extra;
};

// How the sounds of one kind are mixed.
USTRUCT(BlueprintType)
struct FCombatSoundRoute
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category = "Sound")
    TObjectPtr<USoundClass> Class;

    UPROPERTY(EditAnywhere, Category = "Sound")
    TObjectPtr<USoundAttenuation> Attenuation;

    // Unset, ACombatEffects gives the route a limit of its own.
    UPROPERTY(EditAnywhere, Category = "Sound")
    TObjectPtr<USoundConcurrency> Concurrency;

    UPROPERTY(EditAnywhere, Category = "Sound")
    float Volume = 1.0f;
};

// All sounds and effects of a fight. The asset and everything it names may live outside the repository.
// The light on the slots of a figure whose names begin like this, all without a name; without a material they stay dark.
USTRUCT(BlueprintType)
struct FCombatSkin
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category = "Unleash")
    FString Slot;

    UPROPERTY(EditAnywhere, Category = "Unleash")
    TObjectPtr<UMaterialInterface> Material;
};

UCLASS()
class UCombatEffectSet : public UDataAsset
{
    GENERATED_BODY()

public:
    // The first entry that fits is played, so special ones stand before general ones.
    UPROPERTY(EditAnywhere, Category = "Effects")
    TArray<FCombatEffect> Effects;

    // Enemy family to surface, for example FieldRat to Fur.
    UPROPERTY(EditAnywhere, Category = "Effects")
    TMap<FName, FName> Surfaces;

    // HeavyWindUp, DangerArea and HeavyImpact, whoever causes them.
    UPROPERTY(EditAnywhere, Category = "Sound")
    FCombatSoundRoute Danger;

    UPROPERTY(EditAnywhere, Category = "Sound")
    FCombatSoundRoute Own;

    UPROPERTY(EditAnywhere, Category = "Sound")
    FCombatSoundRoute Group;

    UPROPERTY(EditAnywhere, Category = "Sound")
    FCombatSoundRoute Others;

    // The Decor and Extra layers of every cue.
    UPROPERTY(EditAnywhere, Category = "Sound")
    FCombatSoundRoute Decor;

    // The light on the body of who unleashes; none without entries. The first that fits a slot counts.
    UPROPERTY(EditAnywhere, Category = "Unleash")
    TArray<FCombatSkin> Skins;

    // The light on hair of strands, which takes no overlay.
    UPROPERTY(EditAnywhere, Category = "Unleash")
    TObjectPtr<UMaterialInterface> SkinHair;
};

namespace RoadsOfJade
{
// A cue as it follows from the events: it starts something, or ends what lasts.
struct FCombatCue
{
    ECombatCue Cue = ECombatCue::Hit;
    bool bEnds = false;
    int32 SourceId = 0;
    int32 TargetId = 0;
    FName Subject;
    // The attacker's weapon if it struck with it.
    FName Weapon;
    FName TargetFamily;
    bool bUnleashed = false;
    // Until the impact or the end; 0 for a moment.
    float Seconds = 0.0f;
    // Which hit of one blow, 0 for the first.
    int32 HitIndex = 0;
};

// The weapon a player struck with; none for a spell, an enemy or nobody.
FName GetStrikingWeapon(const FCombatant* Source, FName AbilityId);

// Reads the server's event log once, with a cursor of its own like the HUD's.
class FCombatCueReader
{
public:
    // Adds the cues of all new events. True for another fight than before: whatever still plays belongs to the old one.
    bool Read(const FCombatEncounter& Fight, TArray<FCombatCue>& OutCues);

private:
    const FCombatEncounter* Seen = nullptr;
    int32 Cursor = 0;
    TSet<int32> Channels;
    TSet<int32> Unleashed;
};

// The first entry that fits the cue, or null. Reasons are those of the weapon that struck.
const FCombatEffect* FindCombatEffect(const UCombatEffectSet& Set, const FCombatCue& Cue, TConstArrayView<FName> Reasons = {});

// A take other than the last one, if there is another.
int32 PickTake(int32 Takes, int32 Last, FRandomStream& Random);

// Where a cue plays: on the ground, +X towards the other side or along the area.
struct FCombatPlace
{
    FVector At = FVector::ZeroVector;
    FRotator Facing = FRotator::ZeroRotator;
    float LengthCm = 0.0f;
    float WidthCm = 0.0f;
};
FCombatPlace PlaceOf(const FCombatCue& Cue, const FCombatEncounter& Fight, double GroundZ);

// One layer of a cue as it is about to play.
struct FCombatPart
{
    USoundBase* Sound = nullptr;
    const FCombatSoundRoute* Route = nullptr;
    float Volume = 1.0f;
    UFXSystemAsset* Effect = nullptr;
    // The stage of the weapon's element, 1 to 5; 0 when it is unknown or the weapon has no part in it.
    float Stage = 0.0f;
    const FCombatEffect* Entry = nullptr;
};

// The bone or socket of a figure for an anchor; none for Place or when the figure has none for it.
FName FindAnchor(const USceneComponent* Figure, ECombatAnchor Anchor);
// For an effect attached to such a bone: it moves with the bone and grows with the figure, but keeps its own direction
// and size; the scale that fits the model into the world is not its own.
void HoldOn(USceneComponent& Effect, const USceneComponent& Figure, FRotator Facing);
// Gives the system the values of this entry and nothing else: systems are used again, also by other entries.
void SetEffectValues(UNiagaraComponent& Effect, const FCombatEffect& Entry);
// The joints of a figure from a place, in the world's axes, in the order of User.G0 to User.G14.
TArray<FVector> GetJoints(const USceneComponent& Figure, FVector From);

// How a blade moves, for the effects on it.
struct FBladeMotion
{
    // Its middle against its base in cm/s, in the world.
    FVector Tempo = FVector::ZeroVector;
    // 0 at rest to 1 at a full swing. The way of the figure does not count: who only runs does not swing.
    float Swing = 0.0f;
    FBladeStrike Strike;
    // How strongly the tip cuts, 0 to 1, in the time of the clip: the stop at the hit does not tear the trail.
    float Force = 0.0f;
    // The direction in the world in which the tip cuts, against the figure; at a hit, where the blade stands, the one it
    // came from. Zero before it has ever moved.
    FVector Cut = FVector::ZeroVector;
};
}

// Plays the sounds and effects of a fight on the client. It only follows the events and decides nothing.
UCLASS(NotPlaceable)
class ACombatEffects : public AActor
{
    GENERATED_BODY()

public:
    ACombatEffects();
    // Tells the effects on the blades how fast they move, once the figures have their pose.
    virtual void Tick(float DeltaSeconds) override;
    // Never on a dedicated server.
    static bool RunsIn(const ENetMode Mode) { return Mode != NM_DedicatedServer; }

    void SetUp(UCombatEffectSet* InSet);
    // This actor rides on OwnFigure and carries what lasts on the player's own character: the pawn itself is hidden while
    // a local model stands in for it, and would hide everything attached to it.
    void Follow(const RoadsOfJade::FCombatEncounter& Fight, int32 OwnId, const RoadsOfJade::FEffectLevels& Levels, USceneComponent* OwnFigure,
        FVector CameraAt, double GroundZ);

    // The blade of a player's weapon (AArenaFigures::GetBlade) and why it glows; null when it is put away. Stage is that
    // of its element, 1 to 5 or 0 for unknown; Figure is the model of who holds it and
    // Strike tells what the blade does, both optional.
    void SetWeapon(int32 PlayerId, USceneComponent* Blade, float BladeCm, const TArray<FName>& Reasons, int32 Stage = 0,
        USkeletalMeshComponent* Figure = nullptr, TFunction<RoadsOfJade::FBladeStrike()> Strike = {});
    RoadsOfJade::FBladeMotion GetBladeMotion(int32 PlayerId) const;
    // Tells where a hit of the first on the second shows, struck with the weapon or not. Without it, or where it is unset,
    // a hit shows in the middle of its target.
    void SetHitPoints(TFunction<TOptional<FVector>(int32, int32, bool)> InHitPoints) { HitPoints = MoveTemp(InHitPoints); }
    // From this place on the ground to the body of who holds the weapon, level and in the world's axes: a lunge takes the
    // body away from the feet's place. Unset without a figure that has a pelvis.
    TOptional<FVector> GetBodyOffset(int32 PlayerId, FVector From) const;

    // What the set and the effect levels give for a cue; draws the takes.
    TArray<RoadsOfJade::FCombatPart> Choose(const RoadsOfJade::FCombatCue& Cue, bool bOwn, const RoadsOfJade::FEffectLevels& Levels, double DistanceCm);

    // Whether the set draws the ground area of this attack itself, so the arena's placeholder can go.
    bool ShowsDangerArea(FName Attack) const;
    bool IsRunning(ECombatCue Cue, int32 SourceId, const TOptional<FName>& Subject = {}) const;
    int32 GetAwaited() const { return Awaited.Num(); }
    // How many sounds of this route may play at once, and which one gives way; null for no limit.
    USoundConcurrency* GetVoices(const FCombatSoundRoute& Route, bool bOwn, bool bLasting) const;

private:
    struct FRunning
    {
        ECombatCue Cue;
        int32 SourceId;
        FName Subject;
        TArray<TWeakObjectPtr<UFXSystemComponent>> Effects;
        TArray<TWeakObjectPtr<UAudioComponent>> Sounds;
    };

    void Start(const RoadsOfJade::FCombatCue& Cue, const RoadsOfJade::FCombatEncounter& Fight, int32 OwnId,
        const RoadsOfJade::FEffectLevels& Levels, FVector CameraAt, double GroundZ);
    void StopAll(ECombatCue Cue, int32 SourceId);
    bool WaitsForBlade(const RoadsOfJade::FCombatCue& Cue) const;
    static void Stop(FRunning& Lasting);

    struct FGlow
    {
        TArray<FName> Reasons;
        bool bUnleashed = false;
        RoadsOfJade::EEffectLevel Level = RoadsOfJade::EEffectLevel::Standard;

        bool operator==(const FGlow&) const = default;
    };
    // The glow is a state of the player, not an event of the fight.
    void FollowWeapons(const RoadsOfJade::FCombatEncounter& Fight, int32 OwnId, const RoadsOfJade::FEffectLevels& Levels, FVector CameraAt, double GroundZ);

    UPROPERTY()
    TObjectPtr<UCombatEffectSet> Set;

    // Limits for the routes without one: danger, own, all others, decoration, and what lasts of all others. Each counts
    // for itself, so a crowd never takes a voice from a warning or from the player. What lasts on the player has no limit:
    // it is only one figure's, and a stopped aura would not start again.
    UPROPERTY()
    TObjectPtr<USoundConcurrency> Voices[5];

    RoadsOfJade::FCombatCueReader Cues;
    TArray<FRunning> Running;
    // Hits the blade has not landed yet.
    TArray<RoadsOfJade::FCombatCue> Awaited;
    // Effects of the group and others that still play, for the limits of ShowEffectLayer.
    TArray<TWeakObjectPtr<UFXSystemComponent>> Foreign;
    TMap<const FCombatEffectLayer*, int32> LastTakes;
    FRandomStream Random{ 1 };

    struct FWorn
    {
        TWeakObjectPtr<USceneComponent> Blade;
        float BladeCm = 0.0f;
        TArray<FName> Reasons;
        int32 Stage = 0;
        TWeakObjectPtr<USkeletalMeshComponent> Figure;
        TFunction<RoadsOfJade::FBladeStrike()> Strike;
        // What glows now.
        FGlow Glow;
        // Middle and base of the blade and the figure in the last frame, and the smoothed speed of the middle in cm/s
        // against the figure and against the base.
        struct FPlaces
        {
            FVector Middle;
            FVector Base;
            FVector Tip;
            FVector Figure;
        };
        TOptional<FPlaces> Last;
        FVector Speed = FVector::ZeroVector;
        FVector Tempo = FVector::ZeroVector;
        FVector Cut = FVector::ZeroVector;
        RoadsOfJade::FBladeStrike Shown;
        float Force = 0.0f;
    };
    TMap<int32, FWorn> Weapons;

    // Hits of this frame. They begin before the figures have their pose, and move to the blade once it is there.
    struct FFreshHit
    {
        int32 SourceId;
        int32 TargetId;
        bool bWeapon;
        // An effect on the figure of who strikes stays there and only learns the direction of the blow.
        bool bHeld;
        TArray<TWeakObjectPtr<UFXSystemComponent>> Effects;
    };
    TArray<FFreshHit> FreshHits;

    // Who unleashes, and the light on them.
    struct FUnleashing
    {
        RoadsOfJade::FUnleashTimes Times;
        RoadsOfJade::FUnleashSkin Skin;
    };
    TMap<int32, FUnleashing> Unleashings;
    void FollowSkins(const RoadsOfJade::FCombatEncounter& Fight, int32 OwnId, const RoadsOfJade::FEffectLevels& Levels, FVector CameraAt);
    // Effects of the unleashing, and whose joints they follow. One entry each, because the pool may give an effect to
    // somebody else before it is seen to have ended.
    TMap<TWeakObjectPtr<UFXSystemComponent>, int32> Jointed;
    TFunction<TOptional<FVector>(int32, int32, bool)> HitPoints;
    void PlaceHits();
};
