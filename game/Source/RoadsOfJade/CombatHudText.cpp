#include "CombatHudText.h"

#define LOCTEXT_NAMESPACE "RoadsOfJadeHud"

using namespace RoadsOfJade;

namespace
{
struct FContentText
{
    FName Id;
    FText Name;
    FText Short;
};

const FContentText* FindText(const FName Id)
{
    static const TArray<FContentText> Texts = {
        { TEXT("HengdaoCut"), LOCTEXT("HengdaoCut", "Hengdao cut"), LOCTEXT("HengdaoCutShort", "Cut") },
        { TEXT("RisingSlash"), LOCTEXT("RisingSlash", "Rising slash"), LOCTEXT("RisingSlashShort", "Rise") },
        { TEXT("HengdaoGuard"), LOCTEXT("HengdaoGuard", "Hengdao guard"), LOCTEXT("HengdaoGuardShort", "Guard") },
        { TEXT("BowShot"), LOCTEXT("BowShot", "Bow shot"), LOCTEXT("BowShotShort", "Shot") },
        { TEXT("PinningArrow"), LOCTEXT("PinningArrow", "Pinning arrow"), LOCTEXT("PinningArrowShort", "Pin") },
        { TEXT("SteadyAim"), LOCTEXT("SteadyAim", "Steady aim"), LOCTEXT("SteadyAimShort", "Aim") },
        { TEXT("FireBolt"), LOCTEXT("FireBolt", "Fire bolt"), LOCTEXT("FireBoltShort", "Fire") },
        { TEXT("FrostGuard"), LOCTEXT("FrostGuard", "Frost guard"), LOCTEXT("FrostGuardShort", "Frost") },
        { TEXT("Spark"), LOCTEXT("Spark", "Spark"), LOCTEXT("SparkShort", "Spark") },
        { TEXT("HealthPotion1"), LOCTEXT("HealthPotion1", "Health potion"), LOCTEXT("HealthPotion1Short", "Heal") },
        { TEXT("HealthGrain"), LOCTEXT("HealthGrain", "Health grain"), LOCTEXT("HealthGrainShort", "Grain") },
        { TEXT("VigorGrain"), LOCTEXT("VigorGrain", "Vigor grain"), LOCTEXT("VigorGrainShort", "Vigor") },
        { TEXT("RegenerationPotion"), LOCTEXT("RegenerationPotion", "Regeneration potion"), LOCTEXT("RegenerationPotionShort", "Regen") },
        { TEXT("Attack"), LOCTEXT("Attack", "Attack"), LOCTEXT("AttackShort", "Attack") },
        { TEXT("Sit"), LOCTEXT("Sit", "Sit down or stand up"), LOCTEXT("SitShort", "Sit") },
        { TEXT("ErshuGlideStrike"), LOCTEXT("ErshuGlideStrike", "Glide strike"), FText::GetEmpty() },
        { TEXT("RoadBanditCleave"), LOCTEXT("RoadBanditCleave", "Cleave"), FText::GetEmpty() },
        { TEXT("FieldRatLeap"), LOCTEXT("FieldRatLeap", "Leap"), FText::GetEmpty() },
        { TEXT("FieldRat"), LOCTEXT("FieldRat", "Field rat"), FText::GetEmpty() },
        { TEXT("RoadBandit"), LOCTEXT("RoadBandit", "Road bandit"), FText::GetEmpty() },
        { TEXT("Ershu"), LOCTEXT("Ershu", "Ershu"), FText::GetEmpty() },
    };
    return Texts.FindByPredicate([Id](const FContentText& Text) { return Text.Id == Id; });
}
}

namespace CombatHudText
{
FText NameOf(const FName Id)
{
    const FContentText* Text = FindText(Id);
    return Text ? Text->Name : LOCTEXT("UnknownContent", "Unknown");
}

FText ShortOf(const FName Id)
{
    const FContentText* Text = FindText(Id);
    return Text && !Text->Short.IsEmpty() ? Text->Short : LOCTEXT("UnknownShort", "?");
}

FText TierName(const EEncounterTier Tier)
{
    switch (Tier)
    {
    case EEncounterTier::Champion: return LOCTEXT("TierChampion", "Champion");
    case EEncounterTier::Giant: return LOCTEXT("TierGiant", "Giant");
    case EEncounterTier::Unique: return LOCTEXT("TierUnique", "Unique");
    case EEncounterTier::Party: return LOCTEXT("TierParty", "Party");
    case EEncounterTier::PartyChampion: return LOCTEXT("TierPartyChampion", "Party champion");
    case EEncounterTier::PartyGiant: return LOCTEXT("TierPartyGiant", "Party giant");
    default: return LOCTEXT("TierNormal", "Normal");
    }
}

int32 SecondsLeft(const int64 UntilMs, const int64 NowMs)
{
    return static_cast<int32>(FMath::DivideAndRoundUp<int64>(FMath::Max<int64>(0, UntilMs - NowMs), 1000));
}

FText EmptySlot()
{
    return LOCTEXT("EmptySlot", "This slot is empty");
}

FText Refusal(const ECombatResult Reason, const FName Content, const FCombatant* Player, const int64 NowMs)
{
    const FCombatRules& Rules = GetBaseCombatRules();
    switch (Reason)
    {
    case ECombatResult::TargetOutOfRange: return LOCTEXT("TooFar", "Too far away");
    case ECombatResult::NotEnoughFocus: return LOCTEXT("NoFocus", "Not enough focus");
    case ECombatResult::NoTarget: return LOCTEXT("NoTarget", "No target");
    case ECombatResult::TargetDefeated: return LOCTEXT("TargetDefeated", "The target is defeated");
    case ECombatResult::TargetHidden: return LOCTEXT("TargetHidden", "The target is out of sight");
    case ECombatResult::TargetGone: return LOCTEXT("TargetGone", "The target is gone");
    case ECombatResult::TargetNotHostile: return LOCTEXT("NotHostile", "Not a hostile target");
    case ECombatResult::Seated: return LOCTEXT("Seated", "Not while sitting");
    case ECombatResult::NoPotion: return LOCTEXT("NoPotion", "None left");
    case ECombatResult::HealthFull: return LOCTEXT("HealthFull", "Health is full");
    case ECombatResult::LevelTooLow: return LOCTEXT("LevelTooLow", "Your level is too low");
    case ECombatResult::AbilityNotEquipped: return LOCTEXT("NotEquipped", "Not with this weapon");
    case ECombatResult::CasterDefeated: return LOCTEXT("Defeated", "You are defeated");
    case ECombatResult::AlreadyCasting:
        return Player && Player->UnleashState == EUnleashState::Channel
            ? LOCTEXT("NoAbilityInChannel", "No abilities while the unleashing builds")
            : LOCTEXT("AlreadyCasting", "Already casting");
    case ECombatResult::AlreadyUnleashed:
        return Player && Player->UnleashState == EUnleashState::Channel
            ? LOCTEXT("UnleashBuilding", "The unleashing is building")
            : LOCTEXT("AlreadyUnleashed", "Already unleashed");
    case ECombatResult::NotEnoughOrbs:
        return FText::Format(LOCTEXT("OrbsMissing", "{0} more {0}|plural(one=orb,other=orbs) to unleash"),
            Rules.Unleash.MaxOrbs - (Player ? Player->Orbs : 0));
    case ECombatResult::AbilityCooldown:
        return FText::Format(LOCTEXT("CooldownLeft", "{0}: {1} s left"), NameOf(Content),
            Player ? SecondsLeft(Player->AbilityReadyMs.FindRef(Content), NowMs) : 0);
    case ECombatResult::PotionCooldown:
    {
        const FPotion* Potion = Rules.FindPotion(Content);
        return FText::Format(LOCTEXT("CooldownLeft", "{0}: {1} s left"), NameOf(Content),
            Player && Potion ? SecondsLeft(Player->PotionReadyMs[static_cast<uint8>(Potion->Kind)], NowMs) : 0);
    }
    default: return LOCTEXT("NotNow", "Not possible right now");
    }
}
}

#undef LOCTEXT_NAMESPACE
