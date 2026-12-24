#include "ArenaStrike.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "ActionBars.h"
#include "CombatRules.h"
#include "Misc/AutomationTest.h"
#include "ReferenceSkeleton.h"

namespace RoadsOfJade::ArenaStrikeTests
{
constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;
constexpr float Frame = 0.01f;

TArray<FArenaStrike> ThreeStrikes()
{
    const auto Strike = [](const float Start, const float Hit, const float End, const float Hold)
    {
        FArenaStrike Made;
        Made.Start = Start;
        Made.Hit = Hit;
        Made.End = End;
        Made.HoldSeconds = Hold;
        return Made;
    };
    return { Strike(0.0f, 0.5f, 0.7f, 0.04f), Strike(0.7f, 0.9f, 1.2f, 0.04f), Strike(1.2f, 1.7f, 2.9f, 0.1f) };
}

// The order is random; the tests that follow single strikes take one in which they happen to come in turn.
FArenaStrikes InTurn(const TArray<FArenaStrike>& Strikes)
{
    for (int32 Seed = 0;; ++Seed)
    {
        FArenaStrikes Try(Seed);
        bool bInTurn = true;
        for (int32 Blow = 0; Blow < 9 && bInTurn; ++Blow)
        {
            Try.Land(Strikes, false);
            const FArenaStrike& Wanted = Strikes[Blow % Strikes.Num()];
            bInTurn = Try.GetPose().Time >= Wanted.Start && Try.GetPose().Time < Wanted.Hit;
        }
        if (bInTurn)
        {
            return FArenaStrikes(Seed);
        }
    }
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaStrikeOrderTest, "RoadsOfJade.CombatArena.StrikeOrder", TestFlags)

bool FArenaStrikeOrderTest::RunTest(const FString& Parameters)
{
    const TArray<FArenaStrike> Strikes = ThreeStrikes();
    const auto Shown = [&Strikes](const FArenaStrikes& Player)
    {
        return Strikes.IndexOfByPredicate([&](const FArenaStrike& Strike) { return Player.GetPose().Time >= Strike.Start && Player.GetPose().Time < Strike.Hit; });
    };
    FArenaStrikes Player(5);
    FRandomStream When(1);
    TSet<TPair<int32, int32>> Pairs;
    int32 Last = INDEX_NONE;
    bool bRepeats = false;
    bool bAbilityIsBig = true;
    for (int32 Blow = 0; Blow < 400; ++Blow)
    {
        const bool bAbility = When.RandHelper(4) == 0;
        const bool bBig = Player.Land(Strikes, bAbility);
        const int32 Now = Shown(Player);
        bAbilityIsBig &= !bAbility || (bBig && Now == 2);
        bRepeats |= !bAbility && Now == Last;
        Pairs.Add({ Last, Now });
        Last = Now;
    }
    TestFalse(TEXT("The attack never shows the same strike twice in a row, also not after an ability"), bRepeats);
    TestTrue(TEXT("An ability is always the big one"), bAbilityIsBig);
    TestTrue(TEXT("Otherwise any strike follows any other"), Pairs.Contains({ 0, 1 }) && Pairs.Contains({ 0, 2 }) && Pairs.Contains({ 1, 0 })
        && Pairs.Contains({ 1, 2 }) && Pairs.Contains({ 2, 0 }) && Pairs.Contains({ 2, 1 }));
    TSet<int32> Firsts;
    for (int32 Seed = 0; Seed < 50; ++Seed)
    {
        FArenaStrikes Fresh(Seed);
        Fresh.Land(Strikes, false);
        Firsts.Add(Shown(Fresh));
    }
    TestEqual(TEXT("and any can be the first"), Firsts.Num(), 3);
    FArenaStrikes Single(1);
    const TArray<FArenaStrike> One = { Strikes[0] };
    Single.Land(One, false);
    TestFalse(TEXT("A single strike has to repeat"), !Single.Land(One, false));

    // The second hit of a blow waits for the second cut, as the first one waits for the first.
    TArray<FArenaStrike> Twice = Strikes;
    for (FArenaStrike& Strike : Twice)
    {
        Strike.SecondHit = Strike.Hit + 0.1f;
    }
    FArenaStrikes Again = InTurn(Strikes);
    Again.Land(Twice, false);
    TestTrue(TEXT("The first hit waits for the blade"), Again.GetToHit(Twice) > 0.0f && Again.GetToHit(Twice) < 0.1f);
    for (int32 Step = 0; Step < 7; ++Step)
    {
        Again.Advance(Twice, {}, Frame);
    }
    TestEqual(TEXT("It has landed"), Again.GetToHit(Twice), 0.0f);
    TestFalse(TEXT("A small strike stays small"), Again.LandAgain(Twice));
    TestTrue(TEXT("The second hit waits for its own cut"), Again.GetToHit(Twice) > 0.0f && Again.GetToHit(Twice) <= 0.1f);
    for (int32 Step = 0; Step < 14; ++Step)
    {
        Again.Advance(Twice, {}, Frame);
    }
    TestEqual(TEXT("and lands too"), Again.GetToHit(Twice), 0.0f);
    Again.Land(Twice, true);
    for (int32 Step = 0; Step < 7; ++Step)
    {
        Again.Advance(Twice, {}, Frame);
    }
    TestFalse(TEXT("After an ability took the blade"), Again.LandAgain(Twice));
    TestEqual(TEXT("the second hit waits for nothing"), Again.GetToHit(Twice), 0.0f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaStrikeTimeTest, "RoadsOfJade.CombatArena.StrikeMeetsHit", TestFlags)

bool FArenaStrikeTimeTest::RunTest(const FString& Parameters)
{
    const TArray<FArenaStrike> Strikes = ThreeStrikes();
    FArenaStrikes Player = InTurn(Strikes);
    const FArenaStrikePose& Pose = Player.GetPose();
    const auto Wait = [&](const float From, const float To, const bool bAbility = false)
    {
        for (float Left = From; Left > To; Left -= Frame)
        {
            Player.Advance(Strikes, FComingBlow{ Left, bAbility }, Frame);
        }
    };

    // The first blow of an attack comes without a warning.
    TestFalse(TEXT("The first strike is a small one"), Player.Land(Strikes, false));
    TestTrue(TEXT("It starts just before the hit"), Pose.Time > 0.4f && Pose.Time < 0.5f);
    TestEqual(TEXT("and tells how long the blade still takes"), Player.GetBlade(Strikes).ToHit, 0.5f - Pose.Time);
    TestTrue(TEXT("which is not long"), Player.GetToHit(Strikes) > 0.0f && Player.GetToHit(Strikes) < 0.1f);
    for (int32 Step = 0; Step < 7; ++Step)
    {
        Player.Advance(Strikes, FComingBlow{ 1.5f }, Frame);
    }
    TestEqual(TEXT("The movement almost stands still at the hit"), Pose.Time, 0.5f, 0.005f);
    TestEqual(TEXT("The blade has landed"), Player.GetToHit(Strikes), 0.0f);
    TestEqual(TEXT("and covers the run"), Pose.Weight, 1.0f);
    for (int32 Step = 0; Step < 60; ++Step)
    {
        Player.Advance(Strikes, FComingBlow{ 1.0f }, Frame);
    }
    TestEqual(TEXT("Then the strike fades out"), Pose.Weight, 0.0f);

    // Every further one is known in advance and winds up.
    Wait(0.6f, 0.21f);
    TestEqual(TEXT("Nothing before the wind-up is due"), Pose.Weight, 0.0f);
    Wait(0.2f, 0.005f);
    TestEqual(TEXT("The second strike arrives with the hit"), Pose.Time, 0.9f, 0.011f);
    TestEqual(TEXT("Nothing waits for a foreseen one"), Player.GetToHit(Strikes), 0.0f);
    TestFalse(TEXT("The second is small too"), Player.Land(Strikes, false));
    TestEqual(TEXT("The hit changes nothing about its place"), Pose.Time, 0.9f, 0.011f);
    Wait(1.5f, 0.005f);
    TestTrue(TEXT("The third is the big one"), Player.Land(Strikes, false));
    for (int32 Step = 0; Step < 10; ++Step)
    {
        Player.Advance(Strikes, FComingBlow{ 1.5f }, Frame);
    }
    TestTrue(TEXT("The big one stands longer"), Pose.Time >= 1.7f && Pose.Time < 1.72f);

    // The server's clock cuts the milliseconds, so a foreseen blade stands a little short when its hit is reported.
    {
        FArenaStrikes Short = InTurn(Strikes);
        Short.Advance(Strikes, FComingBlow{ 0.017f }, 1.0f / 60.0f);
        Short.Land(Strikes, false);
        FArenaFlinch Foe;
        Foe.Hit(false, Short.GetToHit(Strikes));
        Short.Advance(Strikes, {}, 1.0f / 60.0f);
        Foe.Advance(1.0f / 60.0f);
        TestEqual(TEXT("A foreseen hit waits for nothing"), Short.GetToHit(Strikes), 0.0f);
        Foe.Advance(0.01f);
        TestTrue(TEXT("nor does the flinch"), Foe.GetBlow() > 0.05);
    }

    // The target leaves during the wind-up of the first strike, which comes next.
    Wait(1.4f, 0.3f);
    TestTrue(TEXT("Winds up"), Pose.Time > 0.1f && Pose.Time < 0.5f);
    const float Stopped = Pose.Time;
    for (int32 Step = 0; Step < 30; ++Step)
    {
        Player.Advance(Strikes, {}, Frame);
    }
    TestTrue(TEXT("No blow without a target"), Pose.Weight == 0.0f && Pose.Time == Stopped);

    // An ability strikes at once and leaves the order of the attack alone: the second strike was next and stays it.
    Wait(0.45f, 0.005f);
    Player.Land(Strikes, false);
    Wait(1.5f, 0.1f);
    TestTrue(TEXT("The second strike winds up"), Pose.Time > 0.75f && Pose.Time < 0.85f);
    TestTrue(TEXT("An ability is the big strike"), Player.Land(Strikes, true) && Pose.Time > 1.6f);
    TestTrue(TEXT("It takes over from the wind-up"), Pose.OldWeight > 0.0f && Pose.OldTime < 0.9f);
    Wait(1.5f, 0.02f);
    TestTrue(TEXT("The attack goes on with the second"), Pose.Time > 0.85f && Pose.Time < 0.9f);
    TestTrue(TEXT("Even just before its hit an ability is the big one"), Player.Land(Strikes, true) && Pose.Time > 1.6f);

    // The end of a cast and a queued ability are known in advance as well.
    Wait(1.5f, 0.3f, true);
    TestTrue(TEXT("The big strike winds up"), Pose.Time > 1.3f && Pose.Time < 1.5f);
    Wait(0.3f, 0.005f, true);
    TestTrue(TEXT("and lands with the hit"), Player.Land(Strikes, true) && FMath::IsNearlyEqual(Pose.Time, 1.7f, 0.011f));

    // Two blows in one frame, and one just after a wind-up began: what still covers the figure stays below.
    Wait(1.5f, 1.2f);
    const float Before = Pose.Time;
    Player.Land(Strikes, false);
    TestTrue(TEXT("The ability still strikes"), Player.Land(Strikes, true) && Pose.Time > 1.6f);
    TestTrue(TEXT("and takes over from what was seen"), Pose.OldWeight == 1.0f && Pose.OldTime == Before);

    // The window in which the blade cuts, for the trail: one number per strike, none outside.
    TArray<FArenaStrike> Cutting = Strikes;
    Cutting[0].SwingStart = 0.3f;
    Cutting[0].SwingEnd = 0.6f;
    Cutting[2].SwingStart = 1.5f;
    Cutting[2].SwingEnd = 1.8f;
    FArenaStrikes Cutter = InTurn(Cutting);
    TestEqual(TEXT("Without windows nothing is known"), Cutter.GetBlade(Strikes).Number, FBladeStrike::Unknown);
    TestEqual(TEXT("At rest it does not cut"), Cutter.GetBlade(Cutting).Number, FBladeStrike::None);
    const auto Play = [&](const float Seconds, const TOptional<FComingBlow>& Blow, const float From, const float To, const bool bBig)
    {
        TSet<int32> Numbers;
        TOptional<FComingBlow> Coming = Blow;
        for (float Left = Seconds; Left > 0.0f; Left -= Frame)
        {
            if (Coming)
            {
                Coming->Seconds = Left;
            }
            Cutter.Advance(Cutting, Coming, Frame);
            const FBladeStrike Blade = Cutter.GetBlade(Cutting);
            const bool bIn = Blade.Time >= From && Blade.Time < To;
            TestEqual(FString::Printf(TEXT("A number exactly within the window, at %.3f s"), Blade.Time), Blade.Number > 0, bIn);
            TestEqual(TEXT("Big only while the big strike cuts"), Blade.bBig, bIn && bBig);
            Numbers.Add(Blade.Number);
        }
        TestTrue(TEXT("Both sides of the window were seen"), Numbers.Contains(FBladeStrike::None) && Numbers.Num() > 1);
        Numbers.Remove(FBladeStrike::None);
        return Numbers;
    };
    TSet<int32> First = Play(0.5f, FComingBlow(), 0.3f, 0.6f, false);
    Cutter.Land(Cutting, false);
    First.Append(Play(0.35f, {}, 0.3f, 0.6f, false));
    TestEqual(TEXT("One number for the whole strike"), First.Num(), 1);
    Cutter.Land(Cutting, true);
    const TSet<int32> Second = Play(0.6f, {}, 1.5f, 1.8f, true);
    TestTrue(TEXT("Another one for the next"), Second.Num() == 1 && First.Intersect(Second).IsEmpty());
    Cutter.Land(Cutting, false);
    TestTrue(TEXT("A strike with a window tells its time to the hit too"), Cutter.GetToHit(Cutting) > 0.0f
        && Cutter.GetBlade(Cutting).ToHit == Cutter.GetToHit(Cutting));
    Cutter.Advance(Cutting, {}, Frame);
    TestEqual(TEXT("A strike without a window of its own is unknown"), Cutter.GetBlade(Cutting).Number, FBladeStrike::Unknown);

    // Two cuts in one strike: a trail each, nothing on the way back between them, and still one hit.
    FArenaStrike Double;
    Double.Hit = 0.37f;
    Double.End = 1.2f;
    Double.SwingStart = 0.3f;
    Double.SwingEnd = 0.45f;
    Double.SecondSwingStart = 0.65f;
    Double.SecondSwingEnd = 0.8f;
    const TArray<FArenaStrike> Doubles = { Double };
    FArenaStrikes Twice;
    TArray<int32> Seen;
    const auto Run = [&](const float Seconds)
    {
        for (float Left = Seconds; Left > 0.0f; Left -= Frame)
        {
            Twice.Advance(Doubles, FComingBlow{ Left }, Frame);
            if (const int32 Now = Twice.GetBlade(Doubles).Number; Seen.IsEmpty() || Seen.Last() != Now)
            {
                Seen.Add(Now);
            }
        }
        Twice.Land(Doubles, false);
    };
    Run(0.37f);
    // At the pace of the attack the next strike follows without a gap.
    Run(1.2f);
    constexpr int32 None = FBladeStrike::None;
    TestTrue(TEXT("Cut, back, cut, back, and the next strike cuts again"), Seen.Num() == 6 && Seen[0] == None && Seen[2] == None && Seen[4] == None);
    TestTrue(TEXT("Every cut has a number of its own"), Seen.Num() == 6 && Seen[1] > 0 && Seen[3] > 0 && Seen[5] > 0
        && Seen[1] != Seen[3] && Seen[3] != Seen[5] && Seen[1] != Seen[5]);
    Twice.Land(Doubles, true);
    TestEqual(TEXT("A sudden blow waits for the hit only"), Twice.GetToHit(Doubles), Double.Hit - Twice.GetPose().Time);

    FArenaStrikes Bare;
    TestTrue(TEXT("Without a clip an ability still throws the opponent back"), Bare.Land({}, true));
    TestFalse(TEXT("and the attack does not"), Bare.Land({}, false));
    Bare.Advance({}, FComingBlow{ 0.1f }, Frame);
    TestEqual(TEXT("and nothing moves"), Bare.GetPose().Weight, 0.0f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaNextSwingTest, "RoadsOfJade.CombatArena.NextSwing", TestFlags)

bool FArenaNextSwingTest::RunTest(const FString& Parameters)
{
    const FBasicAttack& Attack = *GetBaseCombatRules().FindBasicAttack(TEXT("Hengdao"));
    FCharacterProfile Character = FCharacterProfile::Create(TEXT("China")).GetValue();
    TestTrue(TEXT("The weapon is equipped"), Character.TryEquipWeapon(Attack.Weapon));
    Character.Progress.Level = 12;
    TestTrue(TEXT("The abilities are learnt"), Character.TrySetChinaMasteries({ { Attack.Weapon, 1 } }, { { FName(TEXT("Fire")), 1 } }));
    FCombatEncounter Fight(GetBaseCombatRules());
    const int32 Player = Fight.AddPlayer(Character, FIntPoint::ZeroValue);
    FNonPlayerSetup Setup;
    Setup.PositionCm = FIntPoint(200, 0);
    Setup.MaxHealth = 100000;
    const int32 Target = Fight.AddNonPlayer(Setup);
    const auto Coming = [&Fight, Player](const int64 AtMs) { return GetComingBlow(Fight, Player, AtMs).Get({ -1.0f }); };
    TestFalse(TEXT("No attack, no swing"), GetComingBlow(Fight, Player, 0).IsSet());
    TestFalse(TEXT("An unknown player has none"), GetComingBlow(Fight, 999, 0).IsSet());
    Fight.SetAutoAttack(Player, true, 0);
    Fight.SelectTarget(Player, Target, 0);
    TestEqual(TEXT("The attack starts"), Fight.StartAttack(Player, 0), ECombatResult::Accepted);
    TestEqual(TEXT("One interval to the next"), Coming(0).Seconds, Attack.IntervalMs / 1000.0f, 0.001f);

    Fight.AdvanceTo(Attack.HitGapMs);
    const int32 Health = Fight.Find(Target)->Health;
    Fight.AdvanceTo(Attack.IntervalMs - 1);
    TestEqual(TEXT("Not yet"), Fight.Find(Target)->Health, Health);
    TestEqual(TEXT("Foreseen to the end"), Coming(Attack.IntervalMs - 1).Seconds, 0.001f, 0.0005f);
    Fight.AdvanceTo(Attack.IntervalMs);
    TestTrue(TEXT("The server hits when it was foreseen"), Fight.Find(Target)->Health < Health);

    Fight.SetHidden(Target, true, Attack.IntervalMs);
    TestFalse(TEXT("nor against a hidden target"), GetComingBlow(Fight, Player, Attack.IntervalMs).IsSet());
    Fight.SetHidden(Target, false, Attack.IntervalMs);
    TestTrue(TEXT("Seen again"), GetComingBlow(Fight, Player, Attack.IntervalMs).IsSet());
    Fight.MoveCombatant(Target, FIntPoint(Attack.RangeCm + 1, 0), Attack.IntervalMs);
    TestFalse(TEXT("Out of reach nothing is foreseen"), GetComingBlow(Fight, Player, Attack.IntervalMs).IsSet());
    Fight.MoveCombatant(Target, FIntPoint(200, 0), Attack.IntervalMs);

    // A cut during the shared cooldown of another waits and goes before the swing, at the same moment.
    const FName Cut(TEXT("HengdaoCut"));
    const FName Slash(TEXT("RisingSlash"));
    int64 Now = Attack.IntervalMs + 1;
    TestEqual(TEXT("A cut"), Fight.StartAbility(Player, Cut, Now), ECombatResult::Accepted);
    TestFalse(TEXT("The attack goes on"), Coming(Now).bAbility);
    const float ToSwing = Coming(Now).Seconds;
    Fight.StartAbility(Player, Cut, Now + 100);
    TestEqual(TEXT("The second waits"), Fight.Find(Player)->QueuedAbility, Cut);
    TestTrue(TEXT("It is foreseen instead of the swing"), Coming(Now).bAbility && Coming(Now).Seconds <= ToSwing);
    // The next one casts first: its blow is only foreseen from the start of the cast.
    Now = Fight.Find(Player)->GlobalReadyMs;
    Fight.AdvanceTo(Now);
    Fight.StartAbility(Player, Slash, Now + 100);
    TestEqual(TEXT("The slash waits"), Fight.Find(Player)->QueuedAbility, Slash);
    TestFalse(TEXT("No blow at the start of a cast"), GetComingBlow(Fight, Player, Now + 100).IsSet());
    Now = Fight.Find(Player)->GlobalReadyMs;
    Fight.AdvanceTo(Now);
    TestTrue(TEXT("The end of the cast is foreseen"), Fight.Find(Player)->bCasting && Coming(Now).bAbility);
    TestEqual(TEXT("half a second ahead"), Coming(Now).Seconds, 0.5f, 0.001f);
    const int32 Struck = Fight.Find(Target)->Health;
    Fight.AdvanceTo(Now + 500);
    TestTrue(TEXT("and hits then"), Fight.Find(Target)->Health < Struck);
    // A spell is no blow with the weapon.
    Now = FMath::Max(Now + 500, Fight.Find(Player)->GlobalReadyMs);
    TestEqual(TEXT("A spell"), Fight.StartAbility(Player, TEXT("FireBolt"), Now), ECombatResult::Accepted);
    TestTrue(TEXT("casts without a strike"), Fight.Find(Player)->bCasting && !GetComingBlow(Fight, Player, Now).IsSet());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaStanceTest, "RoadsOfJade.CombatArena.Stance", TestFlags)

bool FArenaStanceTest::RunTest(const FString& Parameters)
{
    // Who is in a fight.
    FCharacterProfile Character = FCharacterProfile::Create(TEXT("China")).GetValue();
    TestTrue(TEXT("The weapon is equipped"), Character.TryEquipWeapon(TEXT("Hengdao")));
    Character.Progress.Level = 12;
    TestTrue(TEXT("The spell is learnt"), Character.TrySetChinaMasteries({ { FName(TEXT("Hengdao")), 1 } }, { { FName(TEXT("Fire")), 1 } }));
    FCombatEncounter Fight(GetBaseCombatRules());
    const int32 Player = Fight.AddPlayer(Character, FIntPoint::ZeroValue);
    const int32 Quiet = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 200, 0 }, 100000 });
    const int32 Angry = Fight.AddNonPlayer({ ECombatantKind::Enemy, { 0, 200 }, 100000, 1, 250, 1000 });
    const auto IsFighting = [&Fight](const int32 Id, const int32 Other) { return GetStance(Fight, Id, Other) == EStance::Fight; };
    TestFalse(TEXT("Not beside an opponent who does nothing"), IsFighting(Player, Quiet));
    TestFalse(TEXT("Nobody fights somebody unknown"), IsFighting(Player, 999) || IsFighting(999, Quiet));
    Fight.SelectTarget(Player, Quiet, 0);
    TestEqual(TEXT("A spell opens the fight"), Fight.StartAbility(Player, TEXT("FireBolt"), 0), ECombatResult::Accepted);
    TestTrue(TEXT("The player casts at it"), Fight.Find(Player)->bCasting && IsFighting(Player, Quiet));
    Fight.CancelCast(Player, 0);
    TestFalse(TEXT("and no longer"), IsFighting(Player, Quiet));
    Fight.SetAutoAttack(Player, true, 0);
    Fight.StartAttack(Player, 0);
    TestTrue(TEXT("The player attacks"), IsFighting(Player, Quiet));
    TestFalse(TEXT("only this one"), IsFighting(Player, Angry));
    Fight.SelectTarget(Player, Angry, 1);
    Fight.StartAttack(Player, 1);
    // The swing at the other one has to pass first.
    constexpr int64 Struck = 1600;
    Fight.AdvanceTo(Struck);
    Fight.CancelCast(Player, Struck);
    TestTrue(TEXT("The opponent goes on after the player has stopped"), Fight.Find(Player)->AttackTargetId == 0 && IsFighting(Player, Angry));
    TestFalse(TEXT("the quiet one does not"), IsFighting(Player, Quiet));
    Fight.SetHidden(Angry, true, Struck);
    TestTrue(TEXT("Out of sight is a pause"), GetStance(Fight, Player, Angry) == EStance::Pause);
    Fight.SetHidden(Angry, false, Struck);
    TestTrue(TEXT("Seen again"), IsFighting(Player, Angry));
    UseBarContent(Fight, Player, SitAction, Struck);
    TestTrue(TEXT("Who sits puts the blade down, though the opponent goes on"), Fight.Find(Player)->bSeated && GetStance(Fight, Player, Angry) == EStance::AtEase);

    // How long the stance is held.
    FArenaStance Stance;
    const auto Go = [&Stance](const EStance Wanted, const float Seconds)
    {
        for (int32 Step = 0; Step < FMath::RoundToInt32(Seconds / Frame); ++Step)
        {
            Stance.Advance(Wanted, Frame);
        }
        return Stance.GetWeight();
    };
    TestEqual(TEXT("At ease"), Go(EStance::Pause, 1.0f), 0.0f);
    TestTrue(TEXT("It is taken without a jump"), Go(EStance::Fight, 0.1f) > 0.2f && Stance.GetWeight() < 0.5f);
    TestEqual(TEXT("and held"), Go(EStance::Fight, 1.0f), 1.0f);
    TestEqual(TEXT("through a pause"), Go(EStance::Pause, 2.9f), 1.0f);
    TestTrue(TEXT("Then the blade goes down, without a jump either"), Go(EStance::Pause, 0.25f) > 0.2f && Stance.GetWeight() < 0.8f);
    TestEqual(TEXT("all the way"), Go(EStance::Pause, 0.3f), 0.0f);
    Go(EStance::Fight, 1.0f);
    TestTrue(TEXT("Sitting down does not wait for the pause to end"), Go(EStance::AtEase, 0.15f) > 0.2f && Stance.GetWeight() < 0.8f);
    TestEqual(TEXT("the blade is down"), Go(EStance::AtEase, 0.2f), 0.0f);
    TestEqual(TEXT("and stays there"), Go(EStance::Pause, 0.5f), 0.0f);
    float Least = 1.0f;
    float Most = 0.0f;
    float LoopLeast = 2.0f;
    float LoopMost = 0.0f;
    for (int32 Step = 0; Step < 400; ++Step)
    {
        Go(EStance::Fight, Frame);
        Least = FMath::Min(Least, Stance.GetTime(0.0f));
        Most = FMath::Max(Most, Stance.GetTime(0.0f));
        LoopLeast = FMath::Min(LoopLeast, Stance.GetTime(2.0f));
        LoopMost = FMath::Max(LoopMost, Stance.GetTime(2.0f));
    }
    TestTrue(TEXT("A loop plays from its start to its end and no further"), LoopLeast >= 0.0f && LoopLeast < 0.05f && LoopMost > 1.95f && LoopMost < 2.0f);
    TestTrue(TEXT("Without a loop it sways a little, from the first moment of the strikes"), Least < 0.002f && Most > 0.07f && Most <= 0.0801f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaFlinchTest, "RoadsOfJade.CombatArena.Flinch", TestFlags)

bool FArenaFlinchTest::RunTest(const FString& Parameters)
{
    FArenaFlinch Flinch;
    TestTrue(TEXT("At rest"), FMath::IsNearlyZero(Flinch.GetBlow(), 0.001) && FMath::IsNearlyZero(Flinch.GetAfter(), 0.001));
    const auto Highest = [&Flinch](const bool bHeavy)
    {
        Flinch.Hit(bHeavy);
        double Most = 0.0;
        for (int32 Step = 0; Step < 200; ++Step)
        {
            Flinch.Advance(Frame);
            Most = FMath::Max(Most, Flinch.GetBlow());
        }
        return Most;
    };
    const double Light = Highest(false);
    TestTrue(TEXT("A light hit moves it a little"), Light > 0.2 && Light < 0.4);
    TestTrue(TEXT("A heavy one throws it back"), Highest(true) > 0.8);
    TestEqual(TEXT("After two seconds it stands again"), Flinch.GetBlow(), 0.0, 0.01);
    Flinch.Hit(true, 0.06);
    Flinch.Advance(0.05f);
    TestEqual(TEXT("It waits for the blade"), Flinch.GetBlow(), 0.0, 0.01);
    Flinch.Advance(0.02f);
    TestTrue(TEXT("and gives way when it lands"), Flinch.GetBlow() > 0.1);
    for (int32 Step = 0; Step < 200; ++Step)
    {
        Flinch.Advance(Frame);
    }

    // A body on one leg: the paw stays where it is while the body gives way.
    FReferenceSkeleton Skeleton;
    {
        FReferenceSkeletonModifier Bones(Skeleton, nullptr);
        const auto Add = [&Bones](const TCHAR* Name, const int32 Parent, const FVector Offset)
        {
            Bones.Add(FMeshBoneInfo(Name, Name, Parent), FTransform(Offset));
        };
        Add(TEXT("root"), INDEX_NONE, FVector::ZeroVector);
        Add(TEXT("pelvis"), 0, FVector(0.0, 0.0, 60.0));
        Add(TEXT("thigh_l"), 1, FVector(0.0, 10.0, 0.0));
        Add(TEXT("shin_l"), 2, FVector(10.0, 0.0, -28.0));
        Add(TEXT("foot_l"), 3, FVector(-10.0, 0.0, -28.0));
        Add(TEXT("toe_h_l"), 4, FVector(8.0, 0.0, -2.0));
        Add(TEXT("claw_l"), 5, FVector(4.0, 0.0, -1.0));
        Add(TEXT("horn"), 0, FVector(5.0, 0.0, 90.0));
    }
    const auto At = [&Skeleton](const TArray<FTransform>& Pose, const TCHAR* Name)
    {
        FTransform Place = FTransform::Identity;
        for (int32 Bone = Skeleton.FindBoneIndex(Name); Bone != INDEX_NONE; Bone = Skeleton.GetParentIndex(Bone))
        {
            Place = Place * Pose[Bone];
        }
        return Place.GetLocation();
    };
    const TArray<FTransform> Rest = GetFlinchPose(Skeleton, FTransform::Identity, 0.0, 0.0, 0.0);
    const TArray<FTransform> Hit = GetFlinchPose(Skeleton, FTransform::Identity, 0.0, 1.0, 0.0);
    TestTrue(TEXT("At rest as built"), At(Rest, TEXT("toe_h_l")).Equals(FVector(8.0, 10.0, 2.0), 0.01));
    TestTrue(TEXT("The body goes back and down"), At(Hit, TEXT("pelvis")).X < -5.0 && At(Hit, TEXT("pelvis")).Z < 55.0);
    TestTrue(TEXT("The paw stays"), At(Hit, TEXT("foot_l")).Equals(At(Rest, TEXT("foot_l")), 0.1) && At(Hit, TEXT("toe_h_l")).Equals(At(Rest, TEXT("toe_h_l")), 0.1));
    TestTrue(TEXT("and the claw with it"), At(Hit, TEXT("claw_l")).Equals(At(Rest, TEXT("claw_l")), 0.1));
    TestTrue(TEXT("The leg keeps its length"), FMath::IsNearlyEqual((At(Hit, TEXT("shin_l")) - At(Hit, TEXT("thigh_l"))).Size(), FVector(10.0, 0.0, 28.0).Size(), 0.1));
    TestTrue(TEXT("An unknown bone too"), At(Hit, TEXT("horn")).Equals(FVector(5.0, 0.0, 90.0), 0.01));
    // A mesh in metres that looks to +Y, as many exports do: placed, it goes back by the same way.
    const FTransform Placement(FRotator(0.0, -90.0, 0.0), FVector::ZeroVector, FVector(100.0));
    const auto Pushed = [&](const double Blow) { return Placement.TransformPosition(At(GetFlinchPose(Skeleton, Placement, 0.0, Blow, 0.0), TEXT("pelvis"))); };
    TestTrue(TEXT("Back as seen, however the mesh was built"), (Pushed(1.0) - Pushed(0.0)).Equals(At(Hit, TEXT("pelvis")) - At(Rest, TEXT("pelvis")), 0.1));
    return true;
}
}

#endif
