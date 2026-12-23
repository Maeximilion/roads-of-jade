#include "ArenaStrike.h"

#if WITH_DEV_AUTOMATION_TESTS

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

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaStrikeTimeTest, "RoadsOfJade.CombatArena.StrikeMeetsHit", TestFlags)

bool FArenaStrikeTimeTest::RunTest(const FString& Parameters)
{
    const TArray<FArenaStrike> Strikes = ThreeStrikes();
    FArenaStrikes Player;
    const FArenaStrikePose& Pose = Player.GetPose();
    const auto Wait = [&](const float From, const float To)
    {
        for (float Left = From; Left > To; Left -= Frame)
        {
            Player.Advance(Strikes, Left, Frame);
        }
    };

    // The first blow of an attack comes without a warning.
    TestFalse(TEXT("The first strike is a small one"), Player.Land(Strikes, false));
    TestTrue(TEXT("It starts just before the hit"), Pose.Time > 0.4f && Pose.Time < 0.5f);
    for (int32 Step = 0; Step < 7; ++Step)
    {
        Player.Advance(Strikes, 1.5f, Frame);
    }
    TestEqual(TEXT("The movement almost stands still at the hit"), Pose.Time, 0.5f, 0.005f);
    TestEqual(TEXT("and covers the run"), Pose.Weight, 1.0f);
    for (int32 Step = 0; Step < 60; ++Step)
    {
        Player.Advance(Strikes, 1.0f, Frame);
    }
    TestEqual(TEXT("Then the strike fades out"), Pose.Weight, 0.0f);

    // Every further one is known in advance and winds up.
    Wait(0.6f, 0.21f);
    TestEqual(TEXT("Nothing before the wind-up is due"), Pose.Weight, 0.0f);
    Wait(0.2f, 0.005f);
    TestEqual(TEXT("The second strike arrives with the hit"), Pose.Time, 0.9f, 0.011f);
    TestFalse(TEXT("The second is small too"), Player.Land(Strikes, false));
    TestEqual(TEXT("The hit changes nothing about its place"), Pose.Time, 0.9f, 0.011f);
    Wait(1.5f, 0.005f);
    TestTrue(TEXT("The third is the big one"), Player.Land(Strikes, false));
    for (int32 Step = 0; Step < 10; ++Step)
    {
        Player.Advance(Strikes, 1.5f, Frame);
    }
    TestTrue(TEXT("The big one stands longer"), Pose.Time >= 1.7f && Pose.Time < 1.72f);

    // The target leaves during the wind-up of the first strike, which comes next.
    Wait(1.4f, 0.3f);
    TestTrue(TEXT("Winds up"), Pose.Time > 0.1f && Pose.Time < 0.5f);
    const float Stopped = Pose.Time;
    for (int32 Step = 0; Step < 30; ++Step)
    {
        Player.Advance(Strikes, {}, Frame);
    }
    TestTrue(TEXT("No blow without a target"), Pose.Weight == 0.0f && Pose.Time == Stopped);

    // An ability strikes at once and leaves the order of the attack alone.
    Wait(0.45f, 0.3f);
    TestTrue(TEXT("An ability is the big strike"), Player.Land(Strikes, true));
    TestTrue(TEXT("also during a wind-up"), Pose.Time > 1.6f);
    TestTrue(TEXT("It takes over from the wind-up"), Pose.OldWeight > 0.0f && Pose.OldTime < 0.5f);
    Wait(1.5f, 0.005f);
    TestEqual(TEXT("The attack goes on with the first"), Pose.Time, 0.5f, 0.011f);

    FArenaStrikes Bare;
    TestTrue(TEXT("Without a clip an ability still throws the opponent back"), Bare.Land({}, true));
    TestFalse(TEXT("and the attack does not"), Bare.Land({}, false));
    Bare.Advance({}, 0.1f, Frame);
    TestEqual(TEXT("and nothing moves"), Bare.GetPose().Weight, 0.0f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArenaNextSwingTest, "RoadsOfJade.CombatArena.NextSwing", TestFlags)

bool FArenaNextSwingTest::RunTest(const FString& Parameters)
{
    const FBasicAttack& Attack = *GetBaseCombatRules().FindBasicAttack(TEXT("Hengdao"));
    FCharacterProfile Character = FCharacterProfile::Create(TEXT("China")).GetValue();
    TestTrue(TEXT("The weapon is equipped"), Character.TryEquipWeapon(Attack.Weapon));
    FCombatEncounter Fight(GetBaseCombatRules());
    const int32 Player = Fight.AddPlayer(Character, FIntPoint::ZeroValue);
    FNonPlayerSetup Setup;
    Setup.PositionCm = FIntPoint(200, 0);
    Setup.MaxHealth = 100000;
    const int32 Target = Fight.AddNonPlayer(Setup);
    TestFalse(TEXT("No attack, no swing"), GetSecondsToSwing(Fight, Player, 0).IsSet());
    TestFalse(TEXT("An unknown player has none"), GetSecondsToSwing(Fight, 999, 0).IsSet());
    Fight.SetAutoAttack(Player, true, 0);
    Fight.SelectTarget(Player, Target, 0);
    TestEqual(TEXT("The attack starts"), Fight.StartAttack(Player, 0), ECombatResult::Accepted);
    TestEqual(TEXT("One interval to the next"), GetSecondsToSwing(Fight, Player, 0).Get(-1.0f), Attack.IntervalMs / 1000.0f, 0.001f);

    const int32 Health = Fight.Find(Target)->Health;
    Fight.AdvanceTo(Attack.IntervalMs - 1);
    TestTrue(TEXT("Not yet"), Fight.Find(Target)->Health == Health && GetSecondsToSwing(Fight, Player, Attack.IntervalMs - 1).Get(-1.0f) < 0.002f);
    Fight.AdvanceTo(Attack.IntervalMs);
    TestTrue(TEXT("The server hits when it was foreseen"), Fight.Find(Target)->Health < Health);

    Fight.SetHidden(Target, true, Attack.IntervalMs);
    TestFalse(TEXT("nor against a hidden target"), GetSecondsToSwing(Fight, Player, Attack.IntervalMs).IsSet());
    Fight.SetHidden(Target, false, Attack.IntervalMs);
    TestTrue(TEXT("Seen again"), GetSecondsToSwing(Fight, Player, Attack.IntervalMs).IsSet());
    Fight.MoveCombatant(Target, FIntPoint(Attack.RangeCm + 1, 0), Attack.IntervalMs);
    TestFalse(TEXT("Out of reach nothing is foreseen"), GetSecondsToSwing(Fight, Player, Attack.IntervalMs).IsSet());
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
    const TArray<FTransform> Rest = GetFlinchPose(Skeleton, 0.0, 0.0, 0.0);
    const TArray<FTransform> Hit = GetFlinchPose(Skeleton, 0.0, 1.0, 0.0);
    TestTrue(TEXT("At rest as built"), At(Rest, TEXT("toe_h_l")).Equals(FVector(8.0, 10.0, 2.0), 0.01));
    TestTrue(TEXT("The body goes back and down"), At(Hit, TEXT("pelvis")).X < -5.0 && At(Hit, TEXT("pelvis")).Z < 55.0);
    TestTrue(TEXT("The paw stays"), At(Hit, TEXT("foot_l")).Equals(At(Rest, TEXT("foot_l")), 0.1) && At(Hit, TEXT("toe_h_l")).Equals(At(Rest, TEXT("toe_h_l")), 0.1));
    TestTrue(TEXT("The leg keeps its length"), FMath::IsNearlyEqual((At(Hit, TEXT("shin_l")) - At(Hit, TEXT("thigh_l"))).Size(), FVector(10.0, 0.0, 28.0).Size(), 0.1));
    TestTrue(TEXT("An unknown bone too"), At(Hit, TEXT("horn")).Equals(FVector(5.0, 0.0, 90.0), 0.01));
    return true;
}
}

#endif
