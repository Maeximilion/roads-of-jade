#include "CombatEffects.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Components/AudioComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"
#include "Sound/SoundConcurrency.h"
#include "SoundLevel.h"
#include "Particles/ParticleSystem.h"
#if !UE_SERVER
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#endif
#include "Sound/SoundWave.h"

namespace RoadsOfJade::CombatEffectsTests
{
namespace
{
constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

const FName Hengdao(TEXT("Hengdao"));
const FName Cut(TEXT("HengdaoCut"));
const FName FireBolt(TEXT("FireBolt"));
const FName RoadBandit(TEXT("RoadBandit"));
const FName Ershu(TEXT("Ershu"));

// A fight at 2 m whose enemy only knows light (0) or heavy (1) attacks, read by a client from its first moment.
struct FScene
{
    FScene(const FName Family, const int32 AttackIndex, const int32 Level = 12)
        : Content(OnlyAttack(Family, AttackIndex)), Fight(GetBaseCombatRules(), Content, 1)
    {
        FCharacterProfile Character = FCharacterProfile::Create(FName(TEXT("China"))).GetValue();
        verify(Character.TryEquipWeapon(Hengdao));
        Character.Progress.Level = Level;
        verify(Character.TrySetChinaMasteries({ { Hengdao, 1 } }, { { FName(TEXT("Fire")), 1 } }));
        Player = Fight.AddPlayer(Character, FIntPoint::ZeroValue);
        FSpawnZone Zone;
        Zone.Family = Family;
        Zone.Level = 12;
        Zone.bUnique = Family == Ershu;
        Zone.Candidates = { { 200, 0 } };
        Enemy = Fight.AddSpawnZone(Zone)[0];
        Fight.SelectTarget(Player, Enemy, 0);
        Next();
    }

    static FEncounterContent OnlyAttack(const FName Family, const int32 AttackIndex)
    {
        FEncounterContent Result = GetChinaEncounterContent();
        Result.Rates = { 0, 0, 0, 0 };
        FEnemyFamily& Entry = *Result.Families.FindByPredicate([Family](const FEnemyFamily& Each) { return Each.Id == Family; });
        for (int32 Index = 0; Index < Entry.Attacks.Num(); ++Index)
        {
            Entry.Attacks[Index].Weight = Index == AttackIndex ? 1 : 0;
        }
        return Result;
    }

    // The new cues as text: "+" starts, "-" ends.
    FString Next()
    {
        TArray<FCombatCue> Cues;
        Reader.Read(Fight, Cues);
        FString Text;
        for (const FCombatCue& Cue : Cues)
        {
            Text += (Cue.bEnds ? TEXT("-") : TEXT("+")) + StaticEnum<ECombatCue>()->GetNameStringByValue(static_cast<int64>(Cue.Cue)) + TEXT(" ");
            Last = Cue;
        }
        return Text.TrimEnd();
    }

    FEncounterContent Content;
    FCombatEncounter Fight;
    FCombatCueReader Reader;
    FCombatCue Last;
    int32 Player = 0;
    int32 Enemy = 0;
};

FCombatEffect Entry(const ECombatCue Cue, const FName Subject = NAME_None, const FName Surface = NAME_None, const bool bUnleashed = false)
{
    FCombatEffect Result;
    Result.Cue = Cue;
    Result.Subject = Subject;
    Result.Surface = Surface;
    Result.bUnleashed = bUnleashed;
    return Result;
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatCueTest, "RoadsOfJade.CombatEffects.Cues", TestFlags)

bool FCombatCueTest::RunTest(const FString& Parameters)
{
    {
        // The unleashing from Tab to its end.
        FScene Scene(RoadBandit, 0);
        Scene.Fight.SetOrbs(Scene.Player, 5);
        Scene.Fight.Unleash(Scene.Player, 0);
        TestEqual(TEXT("Tab"), Scene.Next(), TEXT("+UnleashChannel"));
        TestEqual(TEXT("The channel names its length"), Scene.Last.Seconds, 1.5f);
        TestEqual(TEXT("Nothing is read twice"), Scene.Next(), TEXT(""));
        Scene.Fight.AdvanceTo(1500);
        TestEqual(TEXT("Success"), Scene.Next(), TEXT("-UnleashChannel +UnleashSuccess +UnleashAura"));
        Scene.Fight.StartAbility(Scene.Player, Cut, 2000);
        TestEqual(TEXT("A cut"), Scene.Next(), TEXT("+Swing +Hit"));
        TestTrue(TEXT("The blow is unleashed and names weapon and target"), Scene.Last.bUnleashed && Scene.Last.Weapon == Hengdao
            && Scene.Last.Subject == Cut && Scene.Last.TargetFamily == RoadBandit);
        Scene.Fight.RemoveFromZone(Scene.Enemy, 2000);
        Scene.Next();
        Scene.Fight.AdvanceTo(61500);
        TestEqual(TEXT("End"), Scene.Next(), TEXT("-UnleashAura +UnleashEnd"));
    }
    {
        // One blow of the basic attack: sound, number and flinch come with each of its two hits.
        FScene Scene(RoadBandit, 0);
        Scene.Next();
        Scene.Fight.StartAttack(Scene.Player, 0);
        TestTrue(TEXT("The first hit"), Scene.Next() == TEXT("+Swing +Hit") && Scene.Last.HitIndex == 0);
        Scene.Fight.AdvanceTo(350);
        TestTrue(TEXT("The second one, and it says so"), Scene.Next() == TEXT("+Swing +Hit") && Scene.Last.HitIndex == 1);
    }
    // Leaving and dying during the channel abort it; no success follows.
    for (const bool bDies : { false, true })
    {
        FScene Scene(RoadBandit, 0);
        Scene.Fight.SetOrbs(Scene.Player, 5);
        const int32 Brute = Scene.Fight.AddNonPlayer({ ECombatantKind::Enemy, { 0, 100 }, 1000, 100000, 250, 1000 });
        if (bDies)
        {
            Scene.Fight.SelectTarget(Scene.Player, Brute, 0);
            Scene.Fight.StartAbility(Scene.Player, Cut, 0);
        }
        Scene.Next();
        Scene.Fight.Unleash(Scene.Player, 100);
        Scene.Next();
        bDies ? Scene.Fight.AdvanceTo(1000) : Scene.Fight.RemoveFromZone(Scene.Player, 1000);
        TestEqual(TEXT("Aborted"), Scene.Next(), bDies ? TEXT("+Hit -UnleashChannel +UnleashAbort") : TEXT("-UnleashChannel +UnleashAbort"));
        Scene.Fight.AdvanceTo(5000);
        TestFalse(TEXT("No success after the abort"), Scene.Next().Contains(TEXT("UnleashSuccess")));
    }
    {
        // A spell hits without a swing.
        FScene Scene(RoadBandit, 0);
        Scene.Fight.StartAbility(Scene.Player, FireBolt, 0);
        Scene.Fight.AdvanceTo(1000);
        TestEqual(TEXT("Fire bolt"), Scene.Next(), TEXT("+Hit"));
        TestFalse(TEXT("Not unleashed"), Scene.Last.bUnleashed);
        Scene.Fight.AdvanceTo(3000);
        TestEqual(TEXT("A light attack gives no warning"), Scene.Next(), TEXT("+Hit"));
    }
    // Heavy attacks: everyone can be heard and seen winding up, only a Unique shows the ground.
    for (const FName Family : { RoadBandit, Ershu })
    {
        const TCHAR* Start = Family == Ershu ? TEXT("+Swing +Hit +HeavyWindUp +DangerArea") : TEXT("+Swing +Hit +HeavyWindUp");
        FScene Scene(Family, 1);
        Scene.Fight.StartAbility(Scene.Player, Cut, 0);
        Scene.Fight.AdvanceTo(1500);
        TestEqual(TEXT("Wind-up"), Scene.Next(), Start);
        TestEqual(TEXT("Time to the impact"), Scene.Last.Seconds, 1.5f);
        Scene.Fight.MoveCombatant(Scene.Player, { -2000, 0 }, 1600);
        Scene.Fight.AdvanceTo(3000);
        TestEqual(TEXT("Impact, also into the void"), Scene.Next(), TEXT("-HeavyWindUp -DangerArea +HeavyImpact"));

        FScene Removed(Family, 1);
        Removed.Fight.StartAbility(Removed.Player, Cut, 0);
        Removed.Fight.AdvanceTo(1500);
        Removed.Next();
        Removed.Fight.RemoveFromZone(Removed.Enemy, 1600);
        TestEqual(TEXT("No impact of a removed enemy"), Removed.Next(), TEXT("-HeavyWindUp -DangerArea"));
    }
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatEffectChoiceTest, "RoadsOfJade.CombatEffects.Choice", TestFlags)

bool FCombatEffectChoiceTest::RunTest(const FString& Parameters)
{
    UCombatEffectSet* Set = NewObject<UCombatEffectSet>();
    Set->Surfaces = { { RoadBandit, FName(TEXT("Armor")) }, { Ershu, FName(TEXT("Fur")) } };
    Set->Effects = {
        Entry(ECombatCue::Hit, Hengdao, FName(TEXT("Fur")), true),
        Entry(ECombatCue::Hit, Hengdao, FName(TEXT("Fur"))),
        Entry(ECombatCue::Hit, Cut),
        Entry(ECombatCue::Hit),
        Entry(ECombatCue::Swing, Hengdao),
    };
    const auto Index = [Set](const ECombatCue Kind, const FName Subject, const FName Weapon, const FName Family, const bool bUnleashed)
    {
        FCombatCue Cue;
        Cue.Cue = Kind;
        Cue.Subject = Subject;
        Cue.Weapon = Weapon;
        Cue.TargetFamily = Family;
        Cue.bUnleashed = bUnleashed;
        const FCombatEffect* Found = FindCombatEffect(*Set, Cue);
        return Found ? static_cast<int32>(Found - Set->Effects.GetData()) : INDEX_NONE;
    };
    const FName Basic(TEXT("HengdaoBasic"));
    TestEqual(TEXT("Weapon, surface and unleashed"), Index(ECombatCue::Hit, Basic, Hengdao, Ershu, true), 0);
    TestEqual(TEXT("The same blow without the unleashing"), Index(ECombatCue::Hit, Basic, Hengdao, Ershu, false), 1);
    TestEqual(TEXT("One ability on any surface"), Index(ECombatCue::Hit, Cut, Hengdao, RoadBandit, false), 2);
    TestEqual(TEXT("Everything else"), Index(ECombatCue::Hit, FireBolt, NAME_None, NAME_None, true), 3);
    TestEqual(TEXT("Another cue"), Index(ECombatCue::Swing, Basic, Hengdao, Ershu, true), 4);
    // Fire flies only from a burning weapon: not from a plain one, an upgrade or an enemy.
    FCombatEffect Burning = Entry(ECombatCue::Hit);
    Burning.Reason = TEXT("Fire");
    Set->Effects.Insert(Burning, 0);
    FCombatCue Blow;
    Blow.Weapon = Hengdao;
    const auto Burns = [&](const TArray<FName>& Reasons) { return FindCombatEffect(*Set, Blow, Reasons) == Set->Effects.GetData(); };
    TestTrue(TEXT("A burning weapon"), Burns({ TEXT("Plus7"), TEXT("Fire") }));
    TestFalse(TEXT("An upgraded one"), Burns({ TEXT("Plus7") }));
    TestFalse(TEXT("A plain one"), Burns({}));
    Set->Effects.RemoveAt(0);
    TestEqual(TEXT("Nothing for it: silence"), Index(ECombatCue::HeavyImpact, NAME_None, NAME_None, NAME_None, false), static_cast<int32>(INDEX_NONE));

    // Takes: every one comes, none twice in a row.
    FRandomStream Random(7);
    TestEqual(TEXT("A single take repeats"), PickTake(1, 0, Random), 0);
    for (const int32 Takes : { 2, 3, 5 })
    {
        int32 Last = INDEX_NONE;
        TSet<int32> Heard;
        bool bRepeated = false;
        for (int32 Round = 0; Round < 200; ++Round)
        {
            const int32 Take = PickTake(Takes, Last, Random);
            bRepeated |= Take == Last || Take < 0 || Take >= Takes;
            Heard.Add(Take);
            Last = Take;
        }
        TestTrue(FString::Printf(TEXT("%d takes"), Takes), !bRepeated && Heard.Num() == Takes);
    }
    TestTrue(TEXT("Clients play"), ACombatEffects::RunsIn(NM_Standalone) && ACombatEffects::RunsIn(NM_Client));
    TestFalse(TEXT("A dedicated server starts nothing"), ACombatEffects::RunsIn(NM_DedicatedServer));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatEffectPartsTest, "RoadsOfJade.CombatEffects.Parts", TestFlags)

bool FCombatEffectPartsTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    ACombatEffects* Effects = World->SpawnActor<ACombatEffects>();
    UCombatEffectSet* Set = NewObject<UCombatEffectSet>();
    Set->Own.Volume = 0.8f;
    Set->Others.Volume = 0.4f;
    Set->Danger.Volume = 1.0f;
    Set->Decor.Volume = 0.2f;
    for (const ECombatCue Kind : { ECombatCue::Hit, ECombatCue::HeavyWindUp })
    {
        FCombatEffect& Added = Set->Effects.Add_GetRef(Entry(Kind));
        for (FCombatEffectLayer* Layer : { &Added.Signal, &Added.Body, &Added.Decor, &Added.Extra })
        {
            Layer->Sounds = { NewObject<USoundWave>(), NewObject<USoundWave>() };
        }
    }
    Effects->SetUp(Set);

    // Volumes by layer: the route of who causes it, danger before all, decoration on its own.
    const auto Volumes = [Effects](const ECombatCue Kind, const bool bOwn, const EEffectLevel Level)
    {
        FCombatCue Cue;
        Cue.Cue = Kind;
        FString Text;
        for (const FCombatPart& Part : Effects->Choose(Cue, bOwn, { { Level, EEffectLevel::Ultra, Level } }, 0.0))
        {
            Text += FString::Printf(TEXT("%.1f "), Part.Volume);
        }
        return Text.TrimEnd();
    };
    TestEqual(TEXT("Own hit, everything"), Volumes(ECombatCue::Hit, true, EEffectLevel::Ultra), TEXT("0.8 0.8 0.2 0.2"));
    TestEqual(TEXT("Own hit, Standard has no extra"), Volumes(ECombatCue::Hit, true, EEffectLevel::Standard), TEXT("0.8 0.8 0.2"));
    TestEqual(TEXT("Another's hit, signal only"), Volumes(ECombatCue::Hit, false, EEffectLevel::SignalsOnly), TEXT("0.4"));
    TestEqual(TEXT("Danger is as loud from anyone"), Volumes(ECombatCue::HeavyWindUp, false, EEffectLevel::SignalsOnly), TEXT("1.0"));
    FCombatCue Hit;
    const USoundBase* Last = nullptr;
    for (int32 Round = 0; Round < 10; ++Round)
    {
        const USoundBase* Take = Effects->Choose(Hit, true, FEffectLevels(), 0.0)[0].Sound;
        TestTrue(TEXT("Never the same take twice in a row"), Take && Take != Last);
        Last = Take;
    }

    // Places: the numbers of the contract with the assets.
    FScene Scene(Ershu, 1);
    Scene.Fight.StartAbility(Scene.Player, Cut, 0);
    Scene.Fight.MoveCombatant(Scene.Player, { 200, 200 }, 1400);
    Scene.Fight.AdvanceTo(1500);
    Scene.Fight.MoveCombatant(Scene.Player, { 500, 0 }, 1600);
    const auto At = [&Scene](const ECombatCue Kind, const int32 SourceId, const int32 TargetId)
    {
        FCombatCue Cue;
        Cue.Cue = Kind;
        Cue.SourceId = SourceId;
        Cue.TargetId = TargetId;
        return PlaceOf(Cue, Scene.Fight, -90.0);
    };
    const FCombatPlace Blow = At(ECombatCue::Hit, Scene.Player, Scene.Enemy);
    TestTrue(TEXT("A hit is 1 m up at the target, along the blow"), Blow.At.Equals(FVector(200.0, 0.0, 10.0)) && FMath::IsNearlyEqual(FMath::Abs(Blow.Facing.Yaw), 180.0, 0.01));
    TestTrue(TEXT("A swing is on the ground at the attacker"), At(ECombatCue::Swing, Scene.Player, Scene.Enemy).At.Equals(FVector(500.0, 0.0, -90.0)));
    const FCombatPlace Lane = At(ECombatCue::DangerArea, Scene.Enemy, Scene.Player);
    TestTrue(TEXT("The lane keeps its locked place and direction"), Lane.At.Equals(FVector(200.0, 0.0, -90.0)) && FMath::IsNearlyEqual(Lane.Facing.Yaw, 90.0, 0.01));
    TestTrue(TEXT("with its length and full width"), Lane.LengthCm == 600.0f && Lane.WidthCm == 200.0f);
    FScene Round(RoadBandit, 1);
    Round.Fight.StartAbility(Round.Player, Cut, 0);
    Round.Fight.AdvanceTo(1500);
    FCombatCue Impact;
    Impact.Cue = ECombatCue::HeavyImpact;
    Impact.SourceId = Round.Enemy;
    Impact.TargetId = Round.Player;
    const FCombatPlace Circle = PlaceOf(Impact, Round.Fight, -90.0);
    TestTrue(TEXT("A circle has its diameter twice"), Circle.LengthCm == 600.0f && Circle.WidthCm == 600.0f && Circle.At.Equals(FVector(200.0, 0.0, -90.0)));

    // The placeholder goes only for an effect that is really the one to play.
    const FName Glide(TEXT("ErshuGlideStrike"));
    TestFalse(TEXT("No entry"), Effects->ShowsDangerArea(Glide));
    FCombatEffect Area = Entry(ECombatCue::DangerArea, Glide);
    Area.Signal.Effect = NewObject<UParticleSystem>();
    Set->Effects.Add(Area);
    TestFalse(TEXT("Only a Niagara system is played"), Effects->ShowsDangerArea(Glide));
#if !UE_SERVER
    Set->Effects.Last().Signal.Effect = NewObject<UNiagaraSystem>();
    TestTrue(TEXT("An entry with an effect"), Effects->ShowsDangerArea(Glide));
#endif
    TestFalse(TEXT("Not for another attack"), Effects->ShowsDangerArea(TEXT("RoadBanditCleave")));
    Set->Effects.Insert(Entry(ECombatCue::DangerArea), 0);
    TestFalse(TEXT("A general entry before it plays instead"), Effects->ShowsDangerArea(Glide));
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatEffectLastingTest, "RoadsOfJade.CombatEffects.Lasting", TestFlags)

bool FCombatEffectLastingTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    ACombatEffects* Effects = World->SpawnActor<ACombatEffects>();
    UCombatEffectSet* Set = NewObject<UCombatEffectSet>();
    USoundWave* Tone = LoadObject<USoundWave>(nullptr, TEXT("/Engine/EngineSounds/WhiteNoise.WhiteNoise"));
    for (const ECombatCue Kind : { ECombatCue::UnleashChannel, ECombatCue::UnleashAura, ECombatCue::Swing, ECombatCue::HeavyWindUp })
    {
        Set->Effects.Add_GetRef(Entry(Kind)).Signal.Sounds = { Tone };
    }
    Effects->SetUp(Set);
    const auto Sounds = [Effects]
    {
        TInlineComponentArray<UAudioComponent*> Found(Effects);
        return Found;
    };

    FScene Scene(RoadBandit, 1);
    // A hidden pawn, as with a local model: what lasts must hang on the visible actor of the effects and move with the pawn.
    AActor* Pawn = World->SpawnActor<AActor>();
    USceneComponent* Figure = NewObject<USceneComponent>(Pawn);
    Pawn->SetRootComponent(Figure);
    Figure->RegisterComponent();
    Pawn->SetActorLocation(FVector(40.0, 0.0, 0.0));
    Pawn->SetActorHiddenInGame(true);
    const auto Follow = [&](const FCombatEncounter& Fight) { Effects->Follow(Fight, Scene.Player, FEffectLevels(), Figure, FVector::ZeroVector, -90.0); };
    Follow(Scene.Fight);
    Scene.Fight.SetOrbs(Scene.Player, 5);
    Scene.Fight.Unleash(Scene.Player, 0);
    Follow(Scene.Fight);
    TestTrue(TEXT("The channel lasts"), Effects->IsRunning(ECombatCue::UnleashChannel, Scene.Player));
    const TWeakObjectPtr<UAudioComponent> Channel = Sounds().IsEmpty() ? nullptr : Sounds()[0];
    // Only with an audio device: without one no component may stay behind.
    TestTrue(TEXT("One sound that plays, or none at all"), Sounds().Num() <= 1 && (!Channel.IsValid() || Channel->GetPlayState() == EAudioComponentPlayState::Playing));
    Pawn->SetActorLocation(FVector(140.0, 50.0, 0.0));
    TestTrue(TEXT("The carrier is on the ground under the pawn, follows it and is not hidden"),
        Effects->GetActorLocation().Equals(FVector(140.0, 50.0, -90.0)) && !Effects->IsHidden());
    TestTrue(TEXT("and carries the sound"), !Channel.IsValid() || (Channel->GetAttachParent() == Effects->GetRootComponent()
        && Channel->GetComponentLocation().Equals(FVector(140.0, 50.0, -90.0))));
    Scene.Fight.AdvanceTo(1500);
    Follow(Scene.Fight);
    TestTrue(TEXT("The success ends it and the aura lasts"), !Effects->IsRunning(ECombatCue::UnleashChannel, Scene.Player)
        && Effects->IsRunning(ECombatCue::UnleashAura, Scene.Player));
    if (Channel.IsValid())
    {
        TestTrue(TEXT("The channel can no longer be heard"), Channel->GetPlayState() != EAudioComponentPlayState::Playing);
    }
    AddInfo(Channel.IsValid() ? TEXT("Checked with sound") : TEXT("No audio device: fading out was not checked"));
    Scene.Fight.StartAbility(Scene.Player, Cut, 2000);
    Scene.Fight.AdvanceTo(3500);
    Follow(Scene.Fight);
    TestTrue(TEXT("The wind-up lasts, a swing does not"), Effects->IsRunning(ECombatCue::HeavyWindUp, Scene.Enemy)
        && !Effects->IsRunning(ECombatCue::Swing, Scene.Player));

    // Leaving takes the aura along, and its end elsewhere is silent.
    Scene.Fight.RemoveFromZone(Scene.Player, 4000);
    Follow(Scene.Fight);
    TestFalse(TEXT("No aura without its player"), Effects->IsRunning(ECombatCue::UnleashAura, Scene.Player));
    Scene.Next();
    Scene.Fight.AdvanceTo(61500);
    TestEqual(TEXT("The end of an absent player"), Scene.Next().Right(12), TEXT("-UnleashAura"));

    // Another fight stops everything and does not replay its past.
    FScene Second(RoadBandit, 1);
    Follow(Second.Fight);
    Second.Fight.StartAbility(Second.Player, Cut, 0);
    Second.Fight.AdvanceTo(1500);
    Follow(Second.Fight);
    TestTrue(TEXT("A wind-up in the second fight"), Effects->IsRunning(ECombatCue::HeavyWindUp, Second.Enemy));
    FScene Third(RoadBandit, 0);
    Third.Fight.SetOrbs(Third.Player, 5);
    Third.Fight.Unleash(Third.Player, 0);
    Follow(Third.Fight);
    TestFalse(TEXT("A new fight starts in silence"), Effects->IsRunning(ECombatCue::UnleashChannel, Third.Player)
        || Effects->IsRunning(ECombatCue::HeavyWindUp, Second.Enemy));
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatEffectWeaponTest, "RoadsOfJade.CombatEffects.WeaponGlow", TestFlags)

bool FCombatEffectWeaponTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    const FName Fire(TEXT("Fire"));
    const FName Plus7(TEXT("Plus7"));
    ACombatEffects* Effects = World->SpawnActor<ACombatEffects>();
    UCombatEffectSet* Set = NewObject<UCombatEffectSet>();
    // Fire only has a version for the unleashed blade, so whether it runs tells which version is asked for.
    Set->Effects = { Entry(ECombatCue::WeaponGlow, Fire, NAME_None, true), Entry(ECombatCue::WeaponGlow, Plus7) };
    Set->Effects.Last().Signal.Sounds = { LoadObject<USoundWave>(nullptr, TEXT("/Engine/EngineSounds/WhiteNoise.WhiteNoise")) };
    Effects->SetUp(Set);
    AActor* Figure = World->SpawnActor<AActor>();
    USceneComponent* Body = NewObject<USceneComponent>(Figure);
    Figure->SetRootComponent(Body);
    Body->RegisterComponent();
    USceneComponent* Blade = NewObject<USceneComponent>(Figure);
    Blade->SetupAttachment(Body);
    Blade->RegisterComponent();

    FEffectLevels Levels;
    TUniquePtr<FScene> Scene = MakeUnique<FScene>(RoadBandit, 0);
    const auto Glows = [&]
    {
        Effects->Follow(Scene->Fight, Scene->Player, Levels, Body, FVector::ZeroVector, -90.0);
        const auto Runs = [&](const FName Reason) { return Effects->IsRunning(ECombatCue::WeaponGlow, Scene->Player, Reason); };
        return FString(Runs(Fire) ? TEXT("Fire ") : TEXT("")) + (Runs(Plus7) ? TEXT("Plus7 ") : TEXT("")) + (Runs(NAME_None) ? TEXT("Bare") : TEXT(""));
    };
    TestEqual(TEXT("No weapon in the hand"), Glows(), TEXT(""));
    Effects->SetWeapon(Scene->Player, Blade, 64.0f, { Fire, Plus7 });
    TestEqual(TEXT("Worn"), Glows(), TEXT("Plus7 "));
    TInlineComponentArray<UAudioComponent*> Sounds(Effects);
    // Only with an audio device, as in the test above.
    TestTrue(TEXT("It hangs on the blade, not on the figure"), Sounds.IsEmpty() || Sounds[0]->GetAttachParent() == Blade);
    AddInfo(Sounds.IsEmpty() ? TEXT("No audio device: the place was not checked") : TEXT("Checked with sound"));
    Scene->Fight.SetOrbs(Scene->Player, 5);
    Scene->Fight.Unleash(Scene->Player, 0);
    TestEqual(TEXT("The channel changes nothing"), Glows(), TEXT("Plus7 "));
    Scene->Fight.AdvanceTo(1500);
    TestEqual(TEXT("Unleashed: both reasons at once"), Glows(), TEXT("Fire Plus7 "));
    Effects->SetWeapon(Scene->Player, nullptr, 0.0f, {});
    TestEqual(TEXT("Put away"), Glows(), TEXT(""));
    // Without an element or an upgrade only the unleashing makes the blade glow.
    Set->Effects.Add(Entry(ECombatCue::WeaponGlow, NAME_None, NAME_None, true));
    Effects->SetWeapon(Scene->Player, Blade, 64.0f, {});
    TestEqual(TEXT("A plain unleashed blade"), Glows(), TEXT("Bare"));
    Scene->Fight.AdvanceTo(61500);
    TestEqual(TEXT("and after the end"), Glows(), TEXT(""));

    Effects->SetWeapon(Scene->Player, Blade, 64.0f, { Plus7 });
    TestEqual(TEXT("Worn again"), Glows(), TEXT("Plus7 "));
    TUniquePtr<FScene> First = MoveTemp(Scene);
    Scene = MakeUnique<FScene>(RoadBandit, 0);
    TestEqual(TEXT("It glows on in the next fight"), Glows(), TEXT("Plus7 "));
    const int32 Brute = Scene->Fight.AddNonPlayer({ ECombatantKind::Enemy, { 0, 100 }, 1000, 100000, 250, 1000 });
    Scene->Fight.SelectTarget(Scene->Player, Brute, 0);
    Scene->Fight.StartAbility(Scene->Player, Cut, 0);
    Scene->Fight.AdvanceTo(1000);
    TestTrue(TEXT("The player is defeated"), Scene->Fight.Find(Scene->Player)->IsDefeated());
    TestEqual(TEXT("Death ends it"), Glows(), TEXT(""));

    First = MoveTemp(Scene);
    Scene = MakeUnique<FScene>(RoadBandit, 0);
    Scene->Fight.SetOrbs(Scene->Player, 5);
    Scene->Fight.Unleash(Scene->Player, 0);
    Scene->Fight.AdvanceTo(1500);
    TestEqual(TEXT("Unleashed once more"), Glows(), TEXT("Plus7 "));
    Scene->Fight.RemoveFromZone(Scene->Player, 2000);
    TestEqual(TEXT("Leaving ends it"), Glows(), TEXT(""));
    Scene->Fight.AdvanceTo(61500);
    TestEqual(TEXT("The end of the unleashing brings nothing back"), Glows(), TEXT(""));

    Scene = MakeUnique<FScene>(RoadBandit, 0);
    TestEqual(TEXT("Another fight"), Glows(), TEXT("Plus7 "));
    // Whether it starts anew shows in what the set holds by then.
    Set->Effects.Reset();
    TestEqual(TEXT("The same level lets it run"), Glows(), TEXT("Plus7 "));
    Levels[EEffectSource::Own] = EEffectLevel::Ultra;
    TestEqual(TEXT("Another level starts it anew"), Glows(), TEXT(""));

    // Another player's weapon: its own unleashing and the level for others decide, not the player's.
    Set->Effects = { Entry(ECombatCue::WeaponGlow, Fire, NAME_None, true), Entry(ECombatCue::WeaponGlow, Plus7) };
    Scene = MakeUnique<FScene>(RoadBandit, 0);
    FCharacterProfile Character = FCharacterProfile::Create(FName(TEXT("China"))).GetValue();
    verify(Character.TryEquipWeapon(Hengdao));
    const int32 Other = Scene->Fight.AddPlayer(Character, { 0, 500 });
    Effects->SetWeapon(Other, Blade, 64.0f, { Fire });
    const auto OtherGlows = [&]
    {
        const FString Own = Glows();
        return Own + (Effects->IsRunning(ECombatCue::WeaponGlow, Other) ? TEXT("other") : TEXT(""));
    };
    TestEqual(TEXT("Only the own one glows"), OtherGlows(), TEXT("Plus7 "));
    Scene->Fight.SetOrbs(Other, 5);
    Scene->Fight.Unleash(Other, 0);
    Scene->Fight.AdvanceTo(1500);
    TestEqual(TEXT("The other one is unleashed"), OtherGlows(), TEXT("Plus7 other"));
    Set->Effects.Reset();
    Levels[EEffectSource::Others] = EEffectLevel::Ultra;
    TestEqual(TEXT("The level for others starts only theirs anew"), OtherGlows(), TEXT("Plus7 "));
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatEffectVoicesTest, "RoadsOfJade.CombatEffects.Voices", TestFlags)

bool FCombatEffectVoicesTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    ACombatEffects* Effects = World->SpawnActor<ACombatEffects>();
    UCombatEffectSet* Set = NewObject<UCombatEffectSet>();
    Effects->SetUp(Set);
    int32 Sum = 0;
    TSet<USoundConcurrency*> Limits;
    for (const FCombatSoundRoute* Route : { &Set->Danger, &Set->Own, &Set->Others, &Set->Decor })
    {
        for (const bool bOwn : { false, true })
        {
            for (const bool bLasting : { false, true })
            {
                USoundConcurrency* Voices = Effects->GetVoices(*Route, bOwn, bLasting);
                const bool bFree = bOwn && bLasting && Route != &Set->Danger;
                TestEqual(TEXT("Only what lasts on the player has no limit"), Voices == nullptr, bFree);
                if (Voices && !Limits.Contains(Voices))
                {
                    Sum += Voices->Concurrency.GetMaxCount();
                    Limits.Add(Voices);
                }
            }
        }
    }
    TestEqual(TEXT("Warnings, own blows, those of others, decoration and what lasts of others count apart"), Limits.Num(), 5);
    TestEqual(TEXT("and leave 7 of the engine's 32 voices to what lasts on the player"), Sum, 25);
    const auto Voices = [&](const FCombatSoundRoute& Route, const bool bOwn, const bool bLasting) { return Effects->GetVoices(Route, bOwn, bLasting); };
    TestTrue(TEXT("The group shares with the others"), Voices(Set->Group, false, false) == Voices(Set->Others, false, false));
    TestTrue(TEXT("A lasting warning stays with the warnings"), Voices(Set->Danger, false, true) == Voices(Set->Danger, false, false));
    Set->Own.Concurrency = NewObject<USoundConcurrency>();
    TestTrue(TEXT("The set may bring its own limit"), Voices(Set->Own, true, true) == Set->Own.Concurrency);

    // The level of a recording: a tone at half scale, then one sample too loud.
    TArray<float> Samples;
    for (int32 Index = 0; Index < 48000; ++Index)
    {
        Samples.Add(0.5f * FMath::Sin(UE_TWO_PI * 1000.0f * Index / 48000.0f));
    }
    FSoundLevel Level = MeasureLevel(Samples, 1, 48000.0f);
    TestTrue(TEXT("Half scale"), FMath::IsNearlyEqual(Level.PeakDb, -6.0f, 0.1f) && FMath::IsNearlyEqual(Level.LoudestDb, -9.0f, 0.1f) && Level.Overloaded == 0);
    Samples[100] = -1.2f;
    Level = MeasureLevel(Samples, 1, 48000.0f);
    TestTrue(TEXT("Too loud"), Level.PeakDb > 1.0f && Level.Overloaded == 1);
    TestEqual(TEXT("Silence"), MeasureLevel({}, 2, 48000.0f).PeakDb, FSoundLevel::SilenceDb);
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatEffectWaitTest, "RoadsOfJade.CombatEffects.HitWaitsForBlade", TestFlags)

bool FCombatEffectWaitTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    ACombatEffects* Effects = World->SpawnActor<ACombatEffects>();
    UCombatEffectSet* Set = NewObject<UCombatEffectSet>();
    Set->Effects.Add_GetRef(Entry(ECombatCue::Hit)).Signal.Sounds = { NewObject<USoundWave>(), NewObject<USoundWave>() };
    Effects->SetUp(Set);
    AActor* Body = World->SpawnActor<AActor>();
    USceneComponent* Blade = NewObject<USceneComponent>(Body);
    Body->SetRootComponent(Blade);
    Blade->RegisterComponent();

    TUniquePtr<FScene> Scene = MakeUnique<FScene>(RoadBandit, 0);
    float ToHit = 0.05f;
    Effects->SetWeapon(Scene->Player, Blade, 64.0f, {}, 0, nullptr, [&ToHit] { FBladeStrike Strike; Strike.ToHit = ToHit; return Strike; });
    const auto Follow = [&] { Effects->Follow(Scene->Fight, Scene->Player, FEffectLevels(), nullptr, FVector::ZeroVector, -90.0); return Effects->GetAwaited(); };
    // Two takes alternate, so the next one tells whether a hit has played since the last.
    const auto Take = [&]
    {
        FCombatCue Cue;
        Cue.Weapon = Hengdao;
        const TArray<FCombatPart> Parts = Effects->Choose(Cue, true, FEffectLevels(), 0.0);
        return Parts.IsEmpty() ? nullptr : Parts[0].Sound;
    };
    Follow();
    const USoundBase* First = Take();
    TestNotNull(TEXT("A hit has a sound"), First);
    Scene->Fight.StartAbility(Scene->Player, Cut, 0);
    TestEqual(TEXT("A sudden hit waits"), Follow(), 1);
    TestEqual(TEXT("as long as the blade is on its way"), Follow(), 1);
    ToHit = 0.0f;
    TestEqual(TEXT("The blade has landed"), Follow(), 0);
    TestTrue(TEXT("and the hit has played, once"), Take() == First && Take() != First);

    // The attack hits and in the next moment an ability, which takes the blade.
    Scene = MakeUnique<FScene>(RoadBandit, 0);
    Follow();
    ToHit = 0.05f;
    Scene->Fight.StartAttack(Scene->Player, 0);
    TestEqual(TEXT("The attack waits"), Follow(), 1);
    Scene->Fight.StartAbility(Scene->Player, Cut, 0);
    TestEqual(TEXT("Only the ability waits for the new strike"), Follow(), 1);
    ToHit = 0.0f;
    Follow();

    // Nothing waits for a blade that is there already, and nothing survives the fight.
    Scene = MakeUnique<FScene>(RoadBandit, 0);
    Follow();
    Scene->Fight.StartAbility(Scene->Player, Cut, 0);
    TestEqual(TEXT("A foreseen hit plays at once"), Follow(), 0);
    Scene = MakeUnique<FScene>(RoadBandit, 0);
    Follow();
    ToHit = 0.05f;
    Scene->Fight.StartAbility(Scene->Player, Cut, 0);
    TestEqual(TEXT("Waiting again"), Follow(), 1);
    TUniquePtr<FScene> Old = MoveTemp(Scene);
    Scene = MakeUnique<FScene>(RoadBandit, 0);
    TestEqual(TEXT("Another fight forgets it"), Follow(), 0);
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}

#if !UE_SERVER
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatEffectValuesTest, "RoadsOfJade.CombatEffects.Values", TestFlags)

bool FCombatEffectValuesTest::RunTest(const FString& Parameters)
{
    // A system with a length and a colour of its own, used by two entries one after the other.
    const FNiagaraVariable Seconds(FNiagaraTypeDefinition::GetFloatDef(), TEXT("User.Dauer"));
    const FNiagaraVariable Color(FNiagaraTypeDefinition::GetColorDef(), TEXT("User.Farbe"));
    UNiagaraSystem* System = NewObject<UNiagaraSystem>();
    System->GetExposedParameters().SetParameterValue(2.0f, Seconds, true);
    System->GetExposedParameters().SetParameterValue(FLinearColor::Red, Color, true);
    UNiagaraComponent* Effect = NewObject<UNiagaraComponent>();
    Effect->SetAsset(System);
    const auto Has = [&](const float WantedSeconds, const FLinearColor WantedColor)
    {
        return Effect->GetOverrideParameters().GetParameterValueOrDefault(Seconds, -1.0f) == WantedSeconds
            && Effect->GetOverrideParameters().GetParameterValueOrDefault(Color, FLinearColor::Black) == WantedColor;
    };
    FCombatEffect Steel;
    Steel.Numbers = { { TEXT("Dauer"), 5.0f } };
    Steel.Colors = { { TEXT("Farbe"), FLinearColor::Blue } };
    FCombatEffect Bronze;
    Bronze.Colors = { { TEXT("Farbe"), FLinearColor::Green } };
    SetEffectValues(*Effect, Steel);
    TestTrue(TEXT("Both values of the first"), Has(5.0f, FLinearColor::Blue));
    SetEffectValues(*Effect, Bronze);
    TestTrue(TEXT("The second keeps nothing of it"), Has(2.0f, FLinearColor::Green));
    SetEffectValues(*Effect, FCombatEffect());
    TestTrue(TEXT("An entry without values looks as the system was made"), Has(2.0f, FLinearColor::Red));

    // Where it holds on to a figure.
    USkeletalMesh* Body = LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/Tutorial/SubEditors/TutorialAssets/Character/TutorialTPP.TutorialTPP"));
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    AActor* Actor = World->SpawnActor<AActor>();
    USceneComponent* Root = NewObject<USceneComponent>(Actor);
    Actor->SetRootComponent(Root);
    Root->RegisterComponent();
    USkeletalMeshComponent* Figure = NewObject<USkeletalMeshComponent>(Actor);
    Figure->SetupAttachment(Root);
    TestTrue(TEXT("Nobody has no hand"), FindAnchor(nullptr, ECombatAnchor::Hand).IsNone() && FindAnchor(Figure, ECombatAnchor::Hand).IsNone());
    Figure->SetSkeletalMesh(Body);
    Figure->SetRelativeScale3D(FVector(0.5));
    Figure->RegisterComponent();
    Figure->RefreshBoneTransforms();
    TestTrue(TEXT("Hip, hand and, without a socket for it, the forearm with the shield"), FindAnchor(Figure, ECombatAnchor::Hip) == TEXT("pelvis")
        && FindAnchor(Figure, ECombatAnchor::Hand) == TEXT("hand_r") && FindAnchor(Figure, ECombatAnchor::Shield) == TEXT("lowerarm_l"));
    TestTrue(TEXT("The place of the cue is no bone"), FindAnchor(Figure, ECombatAnchor::Place).IsNone());

    // Without a renderer no system can be started here, so this one is attached by hand as the engine would.
    const FName Hand = FindAnchor(Figure, ECombatAnchor::Hand);
    USceneComponent* Held = NewObject<USceneComponent>(Actor);
    Held->SetupAttachment(Figure, Hand);
    Held->RegisterComponent();
    const FRotator Facing(0.0, 30.0, 0.0);
    // The engine places it so already, and turns it with the bone from then on.
    Held->SetWorldRotation(Facing);
    HoldOn(*Held, *Figure, Facing);
    TestTrue(TEXT("In the hand, in its own size and direction"), Held->GetComponentLocation().Equals(Figure->GetSocketLocation(Hand), 0.1)
        && Held->GetComponentScale().Equals(FVector::OneVector, 0.01) && Held->GetComponentRotation().Equals(Facing, 0.1));
    Root->SetWorldTransform(FTransform(FRotator(0.0, 90.0, 0.0), FVector(300.0, 0.0, 0.0), FVector(1.12)));
    TestTrue(TEXT("It moves and grows with the figure"), Held->GetComponentLocation().Equals(Figure->GetSocketLocation(Hand), 0.1) && Held->GetComponentScale().Equals(FVector(1.12), 0.01));
    TestTrue(TEXT("but does not turn with it"), Held->GetComponentRotation().Equals(Facing, 0.1));
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}
#endif

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatEffectBladeTest, "RoadsOfJade.CombatEffects.Blade", TestFlags)

bool FCombatEffectBladeTest::RunTest(const FString& Parameters)
{
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
    ACombatEffects* Effects = World->SpawnActor<ACombatEffects>();
    UCombatEffectSet* Set = NewObject<UCombatEffectSet>();
    Set->Effects = { Entry(ECombatCue::WeaponGlow), Entry(ECombatCue::Hit), Entry(ECombatCue::Swing) };
    Effects->SetUp(Set);
    AActor* Actor = World->SpawnActor<AActor>();
    USkeletalMeshComponent* Figure = NewObject<USkeletalMeshComponent>(Actor);
    Actor->SetRootComponent(Figure);
    Figure->RegisterComponent();
    USceneComponent* Blade = NewObject<USceneComponent>(Actor);
    Blade->SetupAttachment(Figure);
    Blade->SetRelativeLocation(FVector(40.0, 0.0, 100.0));
    Blade->RegisterComponent();
    constexpr int32 Own = 1;
    constexpr int32 Other = 2;

    // The stage goes to the glow and to hits with the weapon, of the one who wears it.
    const auto Stage = [Effects](const ECombatCue Kind, const int32 Source, const bool bWeapon)
    {
        FCombatCue Cue;
        Cue.Cue = Kind;
        Cue.SourceId = Source;
        Cue.Weapon = bWeapon ? Hengdao : NAME_None;
        const TArray<FCombatPart> Parts = Effects->Choose(Cue, true, {}, 0.0);
        return Parts.IsEmpty() ? -1.0f : Parts[0].Stage;
    };
    Effects->SetWeapon(Own, Blade, 60.0f, {}, 4, Figure);
    Effects->SetWeapon(Other, Blade, 60.0f, {}, 9, Figure);
    TestEqual(TEXT("The blade"), Stage(ECombatCue::WeaponGlow, Own, false), 4.0f);
    TestEqual(TEXT("A hit with it"), Stage(ECombatCue::Hit, Own, true), 4.0f);
    TestEqual(TEXT("not one of a spell"), Stage(ECombatCue::Hit, Own, false), 0.0f);
    TestEqual(TEXT("nor another moment"), Stage(ECombatCue::Swing, Own, true), 0.0f);
    TestEqual(TEXT("nor somebody without a blade"), Stage(ECombatCue::Hit, 3, true), 0.0f);
    TestEqual(TEXT("There is no stage above 5"), Stage(ECombatCue::Hit, Other, true), 5.0f);
    Effects->SetWeapon(Own, Blade, 60.0f, {}, 0, Figure);
    TestEqual(TEXT("Unknown stays 0"), Stage(ECombatCue::Hit, Own, true), 0.0f);
    // Its reasons choose the entry: only a burning weapon finds this one.
    Set->Effects[1].Reason = TEXT("Fire");
    Effects->SetWeapon(Own, Blade, 60.0f, { TEXT("Fire") }, 3, Figure);
    TestEqual(TEXT("A hit with fire"), Stage(ECombatCue::Hit, Own, true), 3.0f);
    TestEqual(TEXT("A plain weapon strikes none"), Stage(ECombatCue::Hit, Other, true), -1.0f);
    TestEqual(TEXT("nor does a spell of who wears it"), Stage(ECombatCue::Hit, Own, false), -1.0f);
    Set->Effects[1].Reason = NAME_None;
    Effects->SetWeapon(Own, Blade, 60.0f, {}, 0, Figure);

    // The aura follows the body, also in a lunge of a turned and grown figure, but stays on the ground.
    TestFalse(TEXT("A figure without a pelvis has no body"), Effects->GetBodyOffset(Own, FVector::ZeroVector).IsSet());
    USkeletalMeshComponent* Body = NewObject<USkeletalMeshComponent>(Actor);
    Body->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr, TEXT("/Engine/Tutorial/SubEditors/TutorialAssets/Character/TutorialTPP.TutorialTPP")));
    Body->SetWorldLocation(FVector(100.0, 200.0, 5.0));
    Body->RegisterComponent();
    // This world does not tick, so the bones take their place by hand.
    Body->RefreshBoneTransforms();
    Effects->SetWeapon(Other, Blade, 60.0f, {}, 0, Body);
    const auto Offset = [&] { return Effects->GetBodyOffset(Other, FVector(90.0, 140.0, 0.0)).Get(FVector::OneVector * 1.0e6); };
    TestTrue(TEXT("Upright the body is above the feet"), Offset().Equals(FVector(10.0, 60.0, 0.0), 10.0) && Offset().Z == 0.0);
    // The whole figure leans over: its pelvis comes to lie beside the feet, as far as it was up.
    const double Up = Body->GetSocketLocation(TEXT("pelvis")).Z - 5.0;
    Body->SetWorldRotation(FRotator(-90.0, 0.0, 0.0));
    TestTrue(TEXT("Leaning it is beside them"), Up > 50.0 && Offset().Equals(FVector(10.0 + Up, 60.0, 0.0), 10.0) && Offset().Z == 0.0);
    TestFalse(TEXT("Nobody without a weapon"), Effects->GetBodyOffset(3, FVector::ZeroVector).IsSet());

    // How it moves, at 60 pictures a second.
    constexpr float Frame = 1.0f / 60.0f;
    const auto Play = [&](const int32 Frames, const TFunctionRef<void()> Step)
    {
        for (int32 Index = 0; Index < Frames; ++Index)
        {
            Step();
            Effects->Tick(Frame);
        }
        return Effects->GetBladeMotion(Own);
    };
    TestEqual(TEXT("At rest"), Play(2, [] {}).Swing, 0.0f);
    const FBladeMotion Runs = Play(10, [Figure] { Figure->AddWorldOffset(FVector(1000.0 / 60.0, 0.0, 0.0)); });
    TestTrue(TEXT("Running is no swing, however fast"), Runs.Swing < 0.01f && Runs.Tempo.IsNearlyZero(1.0));
    Play(1, [Figure] { Figure->SetWorldLocation(FVector(-5000.0, 0.0, 0.0)); });
    TestTrue(TEXT("nor is a restart elsewhere"), Effects->GetBladeMotion(Own).Swing < 0.01f && Effects->GetBladeMotion(Own).Tempo.IsNearlyZero(1.0));
    // Around its base with 20 rad/s: the point at 60% of 60 cm goes 720 cm/s.
    const FBladeMotion Turns = Play(20, [Blade] { Blade->AddLocalRotation(FRotator(0.0, FMath::RadiansToDegrees(20.0 / 60.0), 0.0)); });
    TestTrue(TEXT("A turn in the hand"), Turns.Tempo.Size() > 600.0 && Turns.Tempo.Size() < 720.0);
    const FBladeMotion Thrusts = Play(20, [Blade] { Blade->AddRelativeLocation(FVector(0.0, 0.0, 1100.0 / 60.0)); });
    TestEqual(TEXT("A full swing of the arm"), Thrusts.Swing, 1.0f, 0.01f);
    TestTrue(TEXT("does not turn the blade against its base"), Thrusts.Tempo.IsNearlyZero(1.0));
    TestEqual(TEXT("Nobody without a blade swings"), Effects->GetBladeMotion(3).Swing, 0.0f);
    TestTrue(TEXT("or cuts anywhere"), Effects->GetBladeMotion(3).Cut.IsZero());
    TestEqual(TEXT("Nobody told what the blade does"), Effects->GetBladeMotion(Own).Strike.Number, FBladeStrike::Unknown);

    // The trail: the tip at 700 cm/s is halfway between its first and its full speed.
    FBladeStrike Now{ FBladeStrike::None };
    Effects->SetWeapon(Own, Blade, 60.0f, {}, 0, Figure, [&Now] { return Now; });
    const auto Go = [&](const float ClipSeconds, const double CmPerSecond)
    {
        Now.Time += ClipSeconds;
        Blade->AddRelativeLocation(FVector(0.0, 0.0, CmPerSecond * ClipSeconds));
        Figure->AddWorldOffset(FVector(1000.0 * Frame, 0.0, 0.0));
        Effects->Tick(Frame);
        return Effects->GetBladeMotion(Own);
    };
    const FBladeMotion WindUp = Go(Frame, 700.0);
    TestTrue(TEXT("The way back leaves no trail"), WindUp.Strike.Number == FBladeStrike::None && WindUp.Force == 0.0f);
    Now.Number = 7;
    Now.bBig = true;
    Go(Frame, 700.0);
    const FBladeMotion Cuts = Go(Frame, 700.0);
    TestTrue(TEXT("The cut does"), Cuts.Strike.Number == 7 && Cuts.Strike.bBig);
    TestEqual(TEXT("with the speed of the tip, not of the runner"), Cuts.Force, 0.5f, 0.01f);
    TestTrue(TEXT("upwards, whoever runs meanwhile"), Cuts.Cut.Equals(FVector::UpVector, 0.01));
    TestEqual(TEXT("The stop at the hit does not weaken it"), Go(Frame * 0.06f, 700.0).Force, 0.5f, 0.02f);
    TestTrue(TEXT("nor does it lose its direction"), Go(Frame * 0.06f, -700.0).Cut.Equals(FVector::UpVector, 0.01));
    TestEqual(TEXT("nor does a clip that waits"), Go(0.0f, 700.0).Force, 0.5f, 0.02f);
    Figure->AddWorldRotation(FRotator(0.0, 10.0, 0.0));
    TestEqual(TEXT("nor does a figure that turns meanwhile strengthen it"), Go(Frame * 0.06f, 700.0).Force, 0.5f, 0.02f);
    // Around its base: only the tip goes 700 cm/s, the middle 420 and the base not at all.
    Blade->AddLocalRotation(FRotator(0.0, FMath::RadiansToDegrees(700.0 / 60.0 * Frame), 0.0));
    TestEqual(TEXT("It is the tip that counts"), Go(Frame, 0.0).Force, 0.5f, 0.02f);
    TestEqual(TEXT("A slow tip has none"), Go(Frame, 200.0).Force, 0.0f, 0.01f);
    Now.Number = FBladeStrike::None;
    TestEqual(TEXT("It ends with the cut"), Go(Frame, 1500.0).Force, 0.0f);

    // How far away a blade began to burn does not matter, how far away a hit is does.
    const auto Layers = [Effects](const ECombatCue Kind, const double DistanceCm)
    {
        FCombatCue Cue;
        Cue.Cue = Kind;
        return Effects->Choose(Cue, false, { { EEffectLevel::Ultra, EEffectLevel::Ultra, EEffectLevel::Ultra } }, DistanceCm).Num();
    };
    TestEqual(TEXT("A blade far away"), Layers(ECombatCue::WeaponGlow, 1.0e6), 4);
    TestEqual(TEXT("A hit far away"), Layers(ECombatCue::Hit, 1.0e6), 2);
    GEngine->DestroyWorldContext(World);
    World->DestroyWorld(false);
    return true;
}
}

#endif
