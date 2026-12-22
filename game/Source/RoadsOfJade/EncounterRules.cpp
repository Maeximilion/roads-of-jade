#include "EncounterRules.h"

namespace RoadsOfJade
{
const FEncounterTierRules& GetTierRules(const EEncounterTier Tier)
{
    constexpr int32 Minute = 60 * 1000;
    static const FEncounterTierRules Rules[] = {
        // Id, unlock level, health %, damage %, size %, experience %, respawn window
        { FName(TEXT("Normal")), 1, 100, 100, 100, 100, Minute, 2 * Minute },
        { FName(TEXT("Champion")), 10, 200, 100, 150, 200, 10 * Minute, 20 * Minute },
        { FName(TEXT("Giant")), 11, 2000, 150, 300, 1500, 45 * Minute, 90 * Minute },
        { FName(TEXT("Unique")), 1, 100, 100, 100, 100, 180 * Minute, 360 * Minute },
        { FName(TEXT("Party")), 10, 1000, 120, 100, 750, 15 * Minute, 30 * Minute },
        { FName(TEXT("PartyChampion")), 20, 2000, 120, 150, 1500, 30 * Minute, 60 * Minute },
        { FName(TEXT("PartyGiant")), 30, 20000, 120, 300, 11250, 120 * Minute, 240 * Minute },
    };
    return Rules[static_cast<uint8>(Tier)];
}

FSpawnRoll RollSpawnTier(const int32 Level, const bool bArmed, const FSpawnRates& Rates, FRandomStream& Random)
{
    const auto Unlocked = [Level](const EEncounterTier Tier) { return Level >= GetTierRules(Tier).UnlockLevel; };
    FSpawnRoll Roll;
    Roll.bPartyRolled = Random.RandRange(0, 999) < (bArmed ? Rates.PartyArmedPermille : Rates.PartyBasePermille);
    const int32 RankRoll = Random.RandRange(0, 999);
    EEncounterTier Plain = RankRoll < Rates.GiantPermille ? EEncounterTier::Giant
        : RankRoll < Rates.GiantPermille + Rates.ChampionPermille ? EEncounterTier::Champion
        : EEncounterTier::Normal;
    while (Plain != EEncounterTier::Normal && !Unlocked(Plain))
    {
        Plain = Plain == EEncounterTier::Giant ? EEncounterTier::Champion : EEncounterTier::Normal;
    }
    const EEncounterTier Party = Plain == EEncounterTier::Giant ? EEncounterTier::PartyGiant
        : Plain == EEncounterTier::Champion ? EEncounterTier::PartyChampion
        : EEncounterTier::Party;
    Roll.Tier = Roll.bPartyRolled && Unlocked(Party) ? Party : Plain;
    return Roll;
}

const FEnemyFamily* FEncounterContent::FindFamily(const FName Id) const
{
    return Families.FindByPredicate([Id](const FEnemyFamily& Family) { return Family.Id == Id; });
}

const FEncounterContent& GetChinaEncounterContent()
{
    static const FEncounterContent Content = []
    {
        FEncounterContent Result;
        // Id, health, damage, attack range, interval, move cm/s, leash, experience, attacks (id, strike ms, weight,
        // heavy, damage %, area, length, half width). Prototype values: a small animal strikes faster and weaker, so
        // damage per second stays comparable; one attack in four is heavy where the species has one.
        Result.Families = {
            { FName(TEXT("FieldRat")), 60, 6, 250, 1500, 400, 2500, 10,
                { { FName(TEXT("FieldRatBite")), 300 } } },
            { FName(TEXT("RoadBandit")), 70, 9, 250, 2000, 450, 3000, 12,
                { { FName(TEXT("RoadBanditSlash")), 500, 3 },
                    { FName(TEXT("RoadBanditCleave")), 1500, 1, true, 200, EAttackArea::AroundSelf, 300 } } },
            { FName(TEXT("Ershu")), 150, 10, 250, 2000, 500, 3000, 60,
                { { FName(TEXT("ErshuBite")), 500, 3 },
                    { FName(TEXT("ErshuGlideStrike")), 1500, 1, true, 200, EAttackArea::Lane, 600, 100 } } },
        };

        const auto Add = [&Result](const TCHAR* Profile, const TCHAR* Item, const int32 Permille, const int32 Quantity,
            const int32 MinLevel = 1, const int32 MaxLevel = 80, const TCHAR* Suffix = TEXT(""))
        {
            Result.Loot.Add({ FName(*FString::Printf(TEXT("%s.%s%s"), Profile, Item, Suffix)), FName(Profile),
                MinLevel, MaxLevel, FName(Item), Permille, Quantity });
        };
        // Coins scale with the level band of Huayin, Huazhou and Chang'an.
        const auto AddCoins = [&Add](const TCHAR* Profile, const int32 Coins)
        {
            Add(Profile, TEXT("Coin"), 1000, Coins, 1, 29, TEXT(".L1"));
            Add(Profile, TEXT("Coin"), 1000, Coins * 2, 30, 54, TEXT(".L30"));
            Add(Profile, TEXT("Coin"), 1000, Coins * 3, 55, 80, TEXT(".L55"));
        };
        AddCoins(TEXT("Normal"), 10);
        Add(TEXT("Normal"), TEXT("CommonMaterial"), 600, 1);
        Add(TEXT("Normal"), TEXT("CommonEquipment"), 20, 1);
        AddCoins(TEXT("Champion"), 30);
        Add(TEXT("Champion"), TEXT("CommonMaterial"), 1000, 1);
        Add(TEXT("Champion"), TEXT("UncommonItem"), 250, 1);
        AddCoins(TEXT("Giant"), 80);
        Add(TEXT("Giant"), TEXT("UncommonItem"), 1000, 1);
        Add(TEXT("Giant"), TEXT("RareItem"), 100, 1);
        Add(TEXT("Giant"), TEXT("LargeMaterial"), 1000, 1);
        AddCoins(TEXT("Party"), 40);
        Add(TEXT("Party"), TEXT("UncommonItem"), 300, 1);
        AddCoins(TEXT("PartyChampion"), 100);
        Add(TEXT("PartyChampion"), TEXT("UncommonItem"), 1000, 1);
        Add(TEXT("PartyChampion"), TEXT("RareItem"), 100, 1);
        AddCoins(TEXT("PartyGiant"), 200);
        Add(TEXT("PartyGiant"), TEXT("RareItem"), 500, 1);
        Add(TEXT("PartyGiant"), TEXT("RareMaterial"), 1000, 1);
        // The named Unique has its own rows; its chests and keepsake fragments' count belong to #54.
        Add(TEXT("Ershu"), TEXT("Coin"), 1000, 50);
        Add(TEXT("Ershu"), TEXT("CommonMaterial"), 1000, 1);
        Add(TEXT("Ershu"), TEXT("ErshuMeat"), 1000, 1);
        Add(TEXT("Ershu"), TEXT("ErshuKeepsakeFragment"), 1000, 1);
        Add(TEXT("Ershu"), TEXT("ErshuKeepsake"), 10, 1);
        return Result;
    }();
    return Content;
}
}
