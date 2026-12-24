#include "CombatRules.h"

#include "Math/UnrealMathUtility.h"

namespace RoadsOfJade
{
namespace
{
bool WithinRange(const FIntPoint A, const FIntPoint B, const int32 RangeCm)
{
    const int64 Dx = int64{A.X} - B.X;
    const int64 Dy = int64{A.Y} - B.Y;
    return Dx * Dx + Dy * Dy <= int64{RangeCm} * RangeCm;
}

int64 DistanceSquared(const FIntPoint A, const FIntPoint B)
{
    const int64 Dx = int64{A.X} - B.X;
    const int64 Dy = int64{A.Y} - B.Y;
    return Dx * Dx + Dy * Dy;
}

int32 ScaleDamage(const int32 Damage, const int32 Percent)
{
    return Damage > 0
        ? static_cast<int32>(FMath::Clamp<int64>(int64{Damage} * Percent / 100, 1, MAX_int32))
        : 0;
}

int32 ScalePercent(const int32 Value, const int32 Percent)
{
    return static_cast<int32>(FMath::Clamp<int64>(int64{Value} * Percent / 100, 0, MAX_int32));
}

// Steps towards a target and stops at StopCm from it.
FIntPoint MoveToward(const FIntPoint From, const FIntPoint To, const int64 StepCm, const int32 StopCm)
{
    const double Distance = FMath::Sqrt(static_cast<double>(DistanceSquared(From, To)));
    const double Travel = FMath::Min(static_cast<double>(StepCm), Distance - StopCm);
    if (Travel <= 0.0)
    {
        return From;
    }
    const double Ratio = Travel / Distance;
    return {
        From.X + static_cast<int32>(FMath::RoundToDouble((static_cast<double>(To.X) - From.X) * Ratio)),
        From.Y + static_cast<int32>(FMath::RoundToDouble((static_cast<double>(To.Y) - From.Y) * Ratio)),
    };
}
}

bool IsInArea(const FCombatant& Enemy, const FIntPoint PointCm)
{
    if (!Enemy.Attack || !Enemy.Attack->bHeavy)
    {
        return false;
    }
    if (Enemy.Attack->Area == EAttackArea::AroundSelf)
    {
        return WithinRange(Enemy.AreaFromCm, PointCm, Enemy.Attack->LengthCm);
    }
    const FVector2D Way = FVector2D(Enemy.AreaToCm - Enemy.AreaFromCm).GetSafeNormal();
    const FVector2D Offset(PointCm - Enemy.AreaFromCm);
    const double Along = Offset | Way;
    return Along >= 0.0 && Along <= Enemy.Attack->LengthCm && FMath::Abs(Offset ^ Way) <= Enemy.Attack->HalfWidthCm;
}

const FCombatAbility* FCombatRules::FindAbility(const FName Id) const
{
    return Abilities.FindByPredicate([Id](const FCombatAbility& Ability) { return Ability.Id == Id; });
}

int32 FCombatRules::GetPlayerMaxHealth(const int32 Level) const
{
    return static_cast<int32>(FMath::Clamp<int64>(
        PlayerMaxHealth + int64{FMath::Max(Level, 1) - 1} * PlayerHealthPerLevel, 1, MAX_int32));
}

const FBasicAttack* FCombatRules::FindBasicAttack(const FName Weapon) const
{
    return BasicAttacks.FindByPredicate([Weapon](const FBasicAttack& Attack) { return Attack.Weapon == Weapon; });
}

const FPotion* FCombatRules::FindPotion(const FName Id) const
{
    return Potions.FindByPredicate([Id](const FPotion& Potion) { return Potion.Id == Id; });
}

namespace
{
FCombatRules WithBaseAttacks(FCombatRules Rules)
{
    // Id, weapon, range cm, interval ms, damage of a hit, hits, ms between them
    Rules.BasicAttacks = {
        { FName(TEXT("BowBasic")), FName(TEXT("Bow")), 3000, 2000, 9 },
        { FName(TEXT("HengdaoBasic")), FName(TEXT("Hengdao")), 300, 1200, 4, 2, 350 },
    };
    // As in Silkroad Online the melee weapon skills hand over to the basic attack; arrows, bolts and buffs do not.
    for (FCombatAbility& Ability : Rules.Abilities)
    {
        Ability.bHandsOver = Ability.Weapon == FName(TEXT("Hengdao")) && !Ability.IsSelfBuff();
    }
    return Rules;
}

FCombatRules WithBasePotions(FCombatRules Rules)
{
    constexpr int32 Minute = 60 * 1000;
    // Id, kind, minimum level, amount, lock, duration. Grade amounts follow Silkroad Online's ladder at half
    // its size for today's health (#50 brings the attributes); every amount is a balance proposal.
    Rules.Potions = {
        { FName(TEXT("HealthPotion1")), EPotionKind::Health, 1, 60, 1100 },
        { FName(TEXT("HealthPotion2")), EPotionKind::Health, 15, 110, 1100 },
        { FName(TEXT("HealthPotion3")), EPotionKind::Health, 30, 185, 1100 },
        { FName(TEXT("HealthPotion4")), EPotionKind::Health, 45, 285, 1100 },
        { FName(TEXT("HealthPotion5")), EPotionKind::Health, 60, 410, 1100 },
        { FName(TEXT("HealthGrain")), EPotionKind::HealthPercent, 1, 25, 25000 },
        { FName(TEXT("VigorGrain")), EPotionKind::Vigor, 1, 25, 60000 },
        { FName(TEXT("RegenerationPotion")), EPotionKind::Regeneration, 1, 100, 10 * Minute, 10 * Minute },
    };
    return Rules;
}
}

const FCombatRules& GetBaseCombatRules()
{
    static const FName Bow(TEXT("Bow"));
    static const FName Hengdao(TEXT("Hengdao"));
    static const FCombatRules Rules = WithBaseAttacks(WithBasePotions({
        {
            // Id, weapon, range cm, cast ms, cooldown ms, focus cost, damage
            { FName(TEXT("BowShot")), Bow, 3000, 1500, 0, 10, 14 },
            { FName(TEXT("PinningArrow")), Bow, 3000, 0, 8000, 25, 10 },
            { FName(TEXT("HengdaoCut")), Hengdao, 300, 0, 0, 8, 12 },
            { FName(TEXT("RisingSlash")), Hengdao, 300, 500, 6000, 20, 22 },
            { FName(TEXT("SteadyAim")), Bow, 0, 0, 12000, 12, 0, NAME_None, true, { 6000, 125, 100 } },
            { FName(TEXT("HengdaoGuard")), Hengdao, 0, 0, 12000, 12, 0, NAME_None, true, { 6000, 100, 70 } },
            { FName(TEXT("FireBolt")), NAME_None, 2000, 1000, 0, 10, 24, FName(TEXT("Fire")) },
            { FName(TEXT("FrostGuard")), NAME_None, 0, 0, 12000, 15, 0, FName(TEXT("Ice")), false, { 6000, 100, 50 } },
            { FName(TEXT("Spark")), NAME_None, 1200, 0, 5000, 16, 16, FName(TEXT("Lightning")) },
        },
        1000,
        100,
        100,
        100,
        4000,
        {
            { EArmorProtection::Light, { 100, 100 } },
            { EArmorProtection::Medium, { 85, 90 } },
            { EArmorProtection::Heavy, { 65, 75 } },
        },
    }));
    return Rules;
}

int32 FCombatEncounter::AddPlayer(const FCharacterProfile& Profile, const FIntPoint PositionCm)
{
    FCombatant& Player = Combatants.AddDefaulted_GetRef();
    Player.Id = Combatants.Num();
    Player.Kind = ECombatantKind::Player;
    Player.PositionCm = PositionCm;
    Player.Origin = Profile.GetOrigin();
    ApplyProfile(Player, Profile);
    Player.Health = Player.MaxHealth;
    Player.NextRegenMs = NowMs + Rules.RegenIntervalMs;
    Player.Focus = Rules.MaxFocus;
    Player.FocusUpdatedMs = NowMs;
    return Player.Id;
}

int32 FCombatEncounter::AddNonPlayer(const FNonPlayerSetup& Setup)
{
    FCombatant& Other = Combatants.AddDefaulted_GetRef();
    Other.Id = Combatants.Num();
    // A client must never be able to add a player through this path.
    Other.Kind = Setup.Kind == ECombatantKind::Player ? ECombatantKind::Object : Setup.Kind;
    Other.PositionCm = Setup.PositionCm;
    Other.HomeCm = Setup.PositionCm;
    Other.MaxHealth = FMath::Max(1, Setup.MaxHealth);
    Other.Health = Other.MaxHealth;
    if (Other.Kind == ECombatantKind::Enemy && Setup.AttackIntervalMs > 0 && Setup.AttackDamage > 0)
    {
        Other.AttackDamage = Setup.AttackDamage;
        Other.AttackRangeCm = Setup.AttackRangeCm;
        Other.AttackIntervalMs = Setup.AttackIntervalMs;
    }
    return Other.Id;
}

TArray<int32> FCombatEncounter::AddSpawnZone(const FSpawnZone& Zone)
{
    TArray<int32> Ids;
    if (!Content.FindFamily(Zone.Family) || Zone.Level < 1 || Zone.MaxActive < 1
        || Zone.MaxActive > TSet<FIntPoint>(Zone.Candidates).Num())
    {
        return Ids;
    }
    const int32 ZoneIndex = Zones.Add(Zone);
    ZoneArmed.Add(false);
    for (int32 Index = 0; Index < Zone.MaxActive; ++Index)
    {
        FCombatant& Enemy = Combatants.AddDefaulted_GetRef();
        Enemy.Id = Combatants.Num();
        Enemy.Kind = ECombatantKind::Enemy;
        Enemy.ZoneIndex = ZoneIndex;
        SpawnEnemy(Enemy);
        Ids.Add(Enemy.Id);
    }
    return Ids;
}

void FCombatEncounter::SpawnEnemy(FCombatant& Enemy)
{
    const FSpawnZone& Zone = Zones[Enemy.ZoneIndex];
    const FEnemyFamily& Family = *Content.FindFamily(Zone.Family);
    if (Zone.bUnique)
    {
        Enemy.Tier = EEncounterTier::Unique;
    }
    else
    {
        Enemy.Tier = RollSpawnTier(Zone.Level, ZoneArmed[Enemy.ZoneIndex], Content.Rates, Random).Tier;
        // The arming holds until a party enemy appears (owner decision 18).
        ZoneArmed[Enemy.ZoneIndex] &= Enemy.Tier != EEncounterTier::Party && Enemy.Tier != EEncounterTier::PartyChampion
            && Enemy.Tier != EEncounterTier::PartyGiant;
    }
    const FEncounterTierRules& Tier = GetTierRules(Enemy.Tier);
    Enemy.Level = Zone.Level;
    Enemy.MaxHealth = FMath::Max(1, ScalePercent(Family.Health, Tier.HealthPercent));
    Enemy.Health = Enemy.MaxHealth;
    Enemy.AttackDamage = ScaleDamage(Family.Damage, Tier.DamagePercent);
    Enemy.AttackRangeCm = Family.AttackRangeCm;
    Enemy.AttackIntervalMs = Family.AttackIntervalMs;
    Enemy.WindUpMs = Family.Attacks.IsEmpty() ? 0 : FMath::Min(Family.Attacks[0].StrikeMs, Family.AttackIntervalMs);
    Enemy.MoveCmPerSecond = Family.MoveCmPerSecond;
    Enemy.LeashRangeCm = Family.LeashRangeCm;
    Enemy.Experience = ScalePercent(Family.Experience, Tier.ExperiencePercent);
    Enemy.Family = Family.Id;
    Enemy.LootProfile = Enemy.Tier == EEncounterTier::Unique ? Family.Id : Tier.Id;
    Enemy.AggroId.Reset();
    Enemy.RespawnAtMs = 0;

    // Every other live enemy of the zone keeps its candidate place.
    TArray<FIntPoint> Free = Zone.Candidates.FilterByPredicate([this, &Enemy](const FIntPoint Candidate)
    {
        return !Combatants.ContainsByPredicate([&Enemy, Candidate](const FCombatant& Other)
            { return Other.Id != Enemy.Id && Other.ZoneIndex == Enemy.ZoneIndex && !Other.IsDefeated() && Other.HomeCm == Candidate; });
    });
    Enemy.HomeCm = Free[Random.RandRange(0, Free.Num() - 1)];
    Enemy.PositionCm = Enemy.HomeCm;
    Events.Add({ NowMs, ECombatEventType::Spawned, Enemy.Id, Enemy.Id, Tier.Id, Enemy.Level, ECombatResult::Accepted });
}

void FCombatEncounter::StartNewLife(FCombatant& Enemy)
{
    ++Enemy.Life;
    Enemy.Phase = 0;
    Enemy.AttackCount = 0;
    Enemy.Hate.Reset();
    Enemy.ChallengerId = 0;
    Enemy.ClaimId = 0;
    Enemy.ClaimAwaySinceMs = -1;
    Enemy.bClaimLapsed = false;
    const int32 EnemyId = Enemy.Id;
    Contributions.RemoveAll([EnemyId](const FContribution& Entry) { return Entry.EnemyId == EnemyId; });
}

void FCombatEncounter::ResetEnemy(FCombatant& Enemy)
{
    Enemy.AggroId.Reset();
    Enemy.Health = Enemy.MaxHealth;
    Enemy.PositionCm = Enemy.HomeCm;
    StartNewLife(Enemy);
    Events.Add({ NowMs, ECombatEventType::Reset, Enemy.Id, Enemy.Id, NAME_None, 0, ECombatResult::Accepted });
}

const FCombatant* FCombatEncounter::Find(const int32 Id) const
{
    return Id > 0 && Combatants.IsValidIndex(Id - 1) ? &Combatants[Id - 1] : nullptr;
}

FCombatant* FCombatEncounter::FindMutable(const int32 Id)
{
    return Id > 0 && Combatants.IsValidIndex(Id - 1) ? &Combatants[Id - 1] : nullptr;
}

FCombatant* FCombatEncounter::FindCommandablePlayer(const int32 Id)
{
    FCombatant* Caster = FindMutable(Id);
    return Caster && Caster->Kind == ECombatantKind::Player && !Caster->bGone ? Caster : nullptr;
}

bool FCombatEncounter::CanUseAbility(const FCombatant& Player, const FCombatAbility& Ability)
{
    if (!Ability.Element.IsNone())
    {
        return Player.TrainedElements.Contains(Ability.Element);
    }
    return !Ability.Weapon.IsNone() && Ability.Weapon == Player.Weapon
        && (!Ability.bRequiresWeaponMastery || Ability.Weapon == Player.TrainedWeapon);
}

void FCombatEncounter::ApplyProfile(FCombatant& Player, const FCharacterProfile& Profile)
{
    static const FName China(TEXT("China"));
    Player.Weapon = Profile.GetWeapon();
    Player.Level = Profile.Progress.Level;
    Player.MaxHealth = Rules.GetPlayerMaxHealth(Profile.Progress.Level);
    Player.Health = FMath::Min(Player.Health, Player.MaxHealth);
    Player.Armor = Profile.GetOrigin() == China && Profile.GetArmor().IsSet()
        ? Rules.ChinaArmor.FindRef(Profile.GetArmor().GetValue())
        : FCombatArmorModifiers{};
    Player.TrainedWeapon = NAME_None;
    Player.TrainedElements.Reset();
    // Validate stored data as well as respecs. An invalid allocation grants no mastery actions.
    if (Profile.HasValidChinaMasteries())
    {
        for (const auto& Entry : Profile.Progress.WeaponMastery)
        {
            Player.TrainedWeapon = Entry.Key;
        }
        Profile.Progress.Elements.GenerateKeyArray(Player.TrainedElements);
    }

    if (Player.bCasting && !CanUseAbility(Player, *Rules.FindAbility(Player.CastAbility)))
    {
        Interrupt(Player, ECombatResult::LoadoutChanged);
    }
    if (Player.ActiveBuff.IsSet() && !CanUseAbility(Player, *Rules.FindAbility(Player.ActiveBuff->AbilityId)))
    {
        Player.ActiveBuff.Reset();
    }
}

bool FCombatEncounter::UpdatePlayerProfile(const int32 Id, const FCharacterProfile& Profile, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Player = FindCommandablePlayer(Id);
    if (!Player || Player->Origin != Profile.GetOrigin())
    {
        return false;
    }
    ApplyProfile(*Player, Profile);
    return true;
}

bool FCombatEncounter::ReconnectPlayer(const int32 Id, const FCharacterProfile& Profile, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Player = FindMutable(Id);
    if (!Player || Player->Kind != ECombatantKind::Player || !Player->bGone || Player->Origin != Profile.GetOrigin())
    {
        return false;
    }
    ApplyProfile(*Player, Profile);
    Player->bGone = false;
    RefreshClaims(*Player);
    return true;
}

const FCombatBuffEffect* FCombatEncounter::FindActiveBuff(const FCombatant& Player) const
{
    return Player.ActiveBuff.IsSet() && NowMs < Player.ActiveBuff->EndsMs
        ? &Rules.FindAbility(Player.ActiveBuff->AbilityId)->SelfBuff
        : nullptr;
}

void FCombatEncounter::SyncFocus(FCombatant& Player, const int64 AtMs) const
{
    if (Player.Focus >= Rules.MaxFocus)
    {
        Player.FocusUpdatedMs = AtMs;
        return;
    }
    const int64 Gained = (AtMs - Player.FocusUpdatedMs) / Rules.FocusRegenIntervalMs;
    Player.Focus = static_cast<int32>(FMath::Min<int64>(Rules.MaxFocus, Player.Focus + Gained));
    Player.FocusUpdatedMs = Player.Focus >= Rules.MaxFocus
        ? AtMs
        : Player.FocusUpdatedMs + Gained * Rules.FocusRegenIntervalMs;
}

void FCombatEncounter::SyncHealth(FCombatant& Player, const int64 AtMs) const
{
    if (Player.Kind != ECombatantKind::Player)
    {
        return;
    }
    const int64 Interval = Rules.RegenIntervalMs;
    for (; Player.NextRegenMs <= AtMs; Player.NextRegenMs += Interval)
    {
        const int64 TickMs = Player.NextRegenMs;
        if (Player.IsDefeated() || Player.bGone || Player.Health >= Player.MaxHealth)
        {
            // Nothing can change until the next event, which syncs first: keep the phase, skip the ticks.
            Player.NextRegenMs += (AtMs - TickMs) / Interval * Interval;
            continue;
        }
        if (TickMs < Player.PostureReadyMs || TickMs - Player.LastActiveMs < Interval)
        {
            continue;
        }
        int64 Permille = Player.bSeated ? Rules.SittingRegenPermille : Rules.StandingRegenPermille;
        if (TickMs < Player.RegenBonusEndsMs)
        {
            Permille = Permille * (100 + Player.RegenBonusPercent) / 100;
        }
        const int64 Amount = FMath::Max<int64>(1, int64{Player.MaxHealth} * Permille / 1000);
        Player.Health = static_cast<int32>(FMath::Min<int64>(Player.MaxHealth, Player.Health + Amount));
    }
}

void FCombatEncounter::Heal(FCombatant& Player, const FName PotionId, const int32 Amount)
{
    const int32 Healed = FMath::Min(Amount, Player.MaxHealth - Player.Health);
    Player.Health += Healed;
    Events.Add({ NowMs, ECombatEventType::Healed, Player.Id, Player.Id, PotionId, Healed, ECombatResult::Accepted });
}

void FCombatEncounter::AdvanceTo(int64 TargetMs)
{
    TargetMs = FMath::Max(TargetMs, NowMs);
    for (;;)
    {
        // Earliest due action; at the same time the unleashing changes first, then casts resolve, queued abilities
        // start and swings land before enemy strikes and strikes before new attacks, lower IDs first.
        FCombatant* Next = nullptr;
        int64 NextMs = TargetMs + 1;
        for (FCombatant& Combatant : Combatants)
        {
            if (Combatant.UnleashState != EUnleashState::None && Combatant.UnleashEndsMs < NextMs)
            {
                Next = &Combatant;
                NextMs = Combatant.UnleashEndsMs;
            }
        }
        for (FCombatant& Combatant : Combatants)
        {
            if (Combatant.bCasting && Combatant.CastEndsMs < NextMs)
            {
                Next = &Combatant;
                NextMs = Combatant.CastEndsMs;
            }
        }
        for (FCombatant& Combatant : Combatants)
        {
            if (!Combatant.QueuedAbility.IsNone() && GetQueueDueMs(Combatant) < NextMs)
            {
                Next = &Combatant;
                NextMs = GetQueueDueMs(Combatant);
            }
        }
        for (FCombatant& Combatant : Combatants)
        {
            if (Combatant.Blow && Combatant.NextHitMs < NextMs)
            {
                Next = &Combatant;
                NextMs = Combatant.NextHitMs;
            }
        }
        for (FCombatant& Combatant : Combatants)
        {
            if (Combatant.AttackTargetId != 0 && Combatant.NextSwingMs < NextMs)
            {
                Next = &Combatant;
                NextMs = Combatant.NextSwingMs;
            }
        }
        for (FCombatant& Combatant : Combatants)
        {
            if (Combatant.bWindingUp && Combatant.WindUpEndsMs < NextMs)
            {
                Next = &Combatant;
                NextMs = Combatant.WindUpEndsMs;
            }
        }
        for (FCombatant& Combatant : Combatants)
        {
            if (Combatant.AggroId.IsSet() && Combatant.NextAttackMs < NextMs)
            {
                Next = &Combatant;
                NextMs = Combatant.NextAttackMs;
            }
        }
        for (FCombatant& Combatant : Combatants)
        {
            if (!Combatant.HealQueue.IsEmpty() && Combatant.NextHealStepMs < NextMs)
            {
                Next = &Combatant;
                NextMs = Combatant.NextHealStepMs;
            }
        }
        for (FCombatant& Combatant : Combatants)
        {
            if (Combatant.RespawnAtMs > 0 && Combatant.RespawnAtMs < NextMs)
            {
                Next = &Combatant;
                NextMs = Combatant.RespawnAtMs;
            }
        }
        if (!Next)
        {
            break;
        }

        NowMs = NextMs;
        if (Next->UnleashState != EUnleashState::None && Next->UnleashEndsMs == NextMs)
        {
            AdvanceUnleash(*Next);
        }
        else if (Next->bCasting && Next->CastEndsMs == NextMs)
        {
            Next->bCasting = false;
            ResolveCast(*Next, *Rules.FindAbility(Next->CastAbility), Next->CastTargetId);
        }
        else if (!Next->QueuedAbility.IsNone() && GetQueueDueMs(*Next) == NextMs)
        {
            StartQueued(*Next);
        }
        else if (Next->Blow && Next->NextHitMs == NextMs)
        {
            LandHit(*Next);
        }
        else if (Next->AttackTargetId != 0 && Next->NextSwingMs == NextMs)
        {
            Swing(*Next);
        }
        else if (Next->bWindingUp && Next->WindUpEndsMs == NextMs)
        {
            ResolveEnemyStrike(*Next);
        }
        else if (Next->AggroId.IsSet() && Next->NextAttackMs == NextMs)
        {
            StartEnemyAttack(*Next);
        }
        else if (!Next->HealQueue.IsEmpty() && Next->NextHealStepMs == NextMs)
        {
            // One potion step per second, oldest first.
            SyncHealth(*Next, NowMs);
            const FHealStep Step = Next->HealQueue[0];
            Next->HealQueue.RemoveAt(0);
            Heal(*Next, Step.PotionId, Step.Amount);
            Next->NextHealStepMs += 1000;
        }
        else
        {
            StartNewLife(*Next);
            SpawnEnemy(*Next);
        }
    }

    NowMs = TargetMs;
    for (FCombatant& Combatant : Combatants)
    {
        if (Combatant.Kind == ECombatantKind::Player)
        {
            SyncFocus(Combatant, NowMs);
            SyncHealth(Combatant, NowMs);
            if (Combatant.ActiveBuff.IsSet() && NowMs >= Combatant.ActiveBuff->EndsMs)
            {
                Combatant.ActiveBuff.Reset();
            }
        }
    }
}

ECombatResult FCombatEncounter::CheckTarget(
    const FCombatant& Caster, const int32 TargetId, const int32 RangeCm, const bool bRequireHostile) const
{
    const FCombatant* Target = Find(TargetId);
    if (!Target)
    {
        return ECombatResult::NoTarget;
    }
    if (Target->bGone)
    {
        return ECombatResult::TargetGone;
    }
    if (bRequireHostile && Target->Kind != ECombatantKind::Enemy)
    {
        return ECombatResult::TargetNotHostile;
    }
    if (Target->IsDefeated())
    {
        return ECombatResult::TargetDefeated;
    }
    if (Target->bHidden)
    {
        return ECombatResult::TargetHidden;
    }
    if (!WithinRange(Caster.PositionCm, Target->PositionCm, RangeCm))
    {
        return ECombatResult::TargetOutOfRange;
    }
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::GetTargetStatus(const int32 CasterId, const FName AbilityId) const
{
    const FCombatant* Caster = Find(CasterId);
    const FCombatAbility* Ability = Rules.FindAbility(AbilityId);
    if (!Caster || Caster->Kind != ECombatantKind::Player)
    {
        return ECombatResult::UnknownCaster;
    }
    if (!Ability)
    {
        return ECombatResult::UnknownAbility;
    }
    if (Ability->IsSelfBuff())
    {
        if (Caster->bGone || Caster->IsDefeated())
        {
            return Caster->bGone ? ECombatResult::UnknownCaster : ECombatResult::CasterDefeated;
        }
        return CanUseAbility(*Caster, *Ability) ? ECombatResult::Accepted : ECombatResult::AbilityNotEquipped;
    }
    return Caster->TargetId.IsSet()
        ? CheckTarget(*Caster, Caster->TargetId.GetValue(), Ability->RangeCm, true)
        : ECombatResult::NoTarget;
}

TArray<FName> FCombatEncounter::GetAvailableAbilities(const int32 PlayerId) const
{
    TArray<FName> Result;
    const FCombatant* Player = Find(PlayerId);
    if (Player && Player->Kind == ECombatantKind::Player)
    {
        for (const FCombatAbility& Ability : Rules.Abilities)
        {
            if (CanUseAbility(*Player, Ability))
            {
                Result.Add(Ability.Id);
            }
        }
    }
    return Result;
}

ECombatResult FCombatEncounter::SelectTarget(const int32 CasterId, const int32 TargetId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Caster = FindCommandablePlayer(CasterId);
    if (!Caster)
    {
        return ECombatResult::UnknownCaster;
    }
    const FCombatant* Target = Find(TargetId);
    if (!Target)
    {
        return ECombatResult::UnknownTarget;
    }
    if (Target->bGone)
    {
        return ECombatResult::TargetGone;
    }
    // Any present participant can be selected, including the caster and defeated ones;
    // the target ring shows why an ability would be refused.
    Caster->TargetId = TargetId;
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::SelectNextEnemy(const int32 CasterId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Caster = FindCommandablePlayer(CasterId);
    if (!Caster)
    {
        return ECombatResult::UnknownCaster;
    }

    TArray<const FCombatant*> Candidates;
    for (const FCombatant& Other : Combatants)
    {
        if (CheckTarget(*Caster, Other.Id, Rules.TargetCycleRangeCm, true) == ECombatResult::Accepted)
        {
            Candidates.Add(&Other);
        }
    }
    if (Candidates.IsEmpty())
    {
        return ECombatResult::NoTarget;
    }

    const FIntPoint From = Caster->PositionCm;
    Candidates.Sort([From](const FCombatant& A, const FCombatant& B)
    {
        const int64 DistanceA = DistanceSquared(From, A.PositionCm);
        const int64 DistanceB = DistanceSquared(From, B.PositionCm);
        return DistanceA != DistanceB ? DistanceA < DistanceB : A.Id < B.Id;
    });
    const int32 Current = Candidates.IndexOfByPredicate(
        [Caster](const FCombatant* Candidate)
        { return Caster->TargetId.IsSet() && Caster->TargetId.GetValue() == Candidate->Id; });
    Caster->TargetId = Candidates[(Current + 1) % Candidates.Num()]->Id;
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::ClearTarget(const int32 CasterId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Caster = FindCommandablePlayer(CasterId);
    if (!Caster)
    {
        return ECombatResult::UnknownCaster;
    }
    Caster->TargetId.Reset();
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::StartAbility(const int32 CasterId, const FName AbilityId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Caster = FindCommandablePlayer(CasterId);
    if (!Caster)
    {
        return ECombatResult::UnknownCaster;
    }
    const FCombatAbility* Ability = Rules.FindAbility(AbilityId);
    if (const ECombatResult User = CheckAbilityUser(*Caster, Ability); User != ECombatResult::Accepted)
    {
        return User;
    }
    const int64 FreeMs = GetFreeMs(*Caster);
    if (NowMs >= FreeMs)
    {
        return UseAbility(*Caster, *Ability, Caster->TargetId.Get(0));
    }
    // Focus, target and range can still change; they are checked at the start.
    if (FreeMs < Caster->AbilityReadyMs.FindRef(AbilityId))
    {
        return ECombatResult::AbilityCooldown;
    }
    Caster->QueuedAbility = AbilityId;
    Caster->QueueTargetId = 0;
    Caster->QueueRetryMs = 0;
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::CheckAbilityUser(const FCombatant& Caster, const FCombatAbility* Ability) const
{
    if (Caster.IsDefeated())
    {
        return ECombatResult::CasterDefeated;
    }
    if (Caster.bSeated || NowMs < Caster.PostureReadyMs)
    {
        return ECombatResult::Seated;
    }
    if (!Ability)
    {
        return ECombatResult::UnknownAbility;
    }
    return CanUseAbility(Caster, *Ability) ? ECombatResult::Accepted : ECombatResult::AbilityNotEquipped;
}

int64 FCombatEncounter::GetFreeMs(const FCombatant& Player)
{
    const int64 ActionEndsMs = Player.bCasting ? Player.CastEndsMs
        : Player.UnleashState == EUnleashState::Channel ? Player.UnleashEndsMs : 0;
    return FMath::Max(Player.GlobalReadyMs, ActionEndsMs);
}

int64 FCombatEncounter::GetQueueDueMs(const FCombatant& Player) const
{
    return FMath::Max3(NowMs, GetFreeMs(Player), Player.QueueRetryMs);
}

void FCombatEncounter::StartQueued(FCombatant& Player)
{
    const FCombatAbility* Ability = Rules.FindAbility(Player.QueuedAbility);
    Player.QueuedAbility = NAME_None;
    const int32 TargetId = Player.QueueTargetId != 0 ? Player.QueueTargetId : Player.TargetId.Get(0);
    ECombatResult Result = CheckAbilityUser(Player, Ability);
    if (Result == ECombatResult::Accepted)
    {
        Result = UseAbility(Player, *Ability, TargetId);
    }
    if (Result != ECombatResult::Accepted)
    {
        Events.Add({ NowMs, ECombatEventType::QueueRefused, Player.Id, TargetId, Ability->Id, 0, Result });
    }
}

ECombatResult FCombatEncounter::UseAbility(FCombatant& Caster, const FCombatAbility& Ability, const int32 TargetId)
{
    const ECombatResult Result = BeginAbility(Caster, Ability, TargetId);
    // Owner decision 114: as in Silkroad Online the character walks up and then acts, also with auto attack off.
    if (Result != ECombatResult::TargetOutOfRange)
    {
        return Result;
    }
    EndAttack(Caster, ECombatResult::Replaced);
    StepIntoReach(Caster, TargetId, Ability.RangeCm);
    Caster.QueuedAbility = Ability.Id;
    Caster.QueueTargetId = TargetId;
    Caster.QueueRetryMs = Caster.StepReadyMs;
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::BeginAbility(FCombatant& Caster, const FCombatAbility& Ability, int32 TargetId)
{
    if (NowMs < Caster.AbilityReadyMs.FindRef(Ability.Id))
    {
        return ECombatResult::AbilityCooldown;
    }
    SyncFocus(Caster, NowMs);
    if (Caster.Focus < Ability.FocusCost)
    {
        return ECombatResult::NotEnoughFocus;
    }
    // The target is locked for the whole cast.
    TargetId = Ability.IsSelfBuff() ? Caster.Id : TargetId;
    if (!Ability.IsSelfBuff())
    {
        const ECombatResult TargetCheck = CheckTarget(Caster, TargetId, Ability.RangeCm, true);
        if (TargetCheck != ECombatResult::Accepted)
        {
            return TargetCheck;
        }
    }

    EndAttack(Caster, ECombatResult::Replaced);
    // An ability still walking up to its target gives way to this one.
    Caster.QueuedAbility = NAME_None;
    Caster.GlobalReadyMs = NowMs + Rules.GlobalCooldownMs;
    Caster.LastActiveMs = NowMs;
    if (Ability.CastMs == 0)
    {
        ResolveCast(Caster, Ability, TargetId);
    }
    else
    {
        Caster.bCasting = true;
        Caster.CastAbility = Ability.Id;
        Caster.CastTargetId = TargetId;
        Caster.CastEndsMs = NowMs + Ability.CastMs;
    }
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::CancelCast(const int32 CasterId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Caster = FindCommandablePlayer(CasterId);
    if (!Caster)
    {
        return ECombatResult::UnknownCaster;
    }
    const bool bQueued = !Caster->QueuedAbility.IsNone();
    Caster->QueuedAbility = NAME_None;
    if (Caster->AttackTargetId != 0)
    {
        EndAttack(*Caster, ECombatResult::CastCancelled);
        return ECombatResult::Accepted;
    }
    if (!Caster->bCasting)
    {
        return bQueued ? ECombatResult::Accepted : ECombatResult::NotCasting;
    }
    Interrupt(*Caster, ECombatResult::CastCancelled);
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::StartAttack(const int32 PlayerId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Player = FindCommandablePlayer(PlayerId);
    if (!Player)
    {
        return ECombatResult::UnknownCaster;
    }
    if (Player->IsDefeated())
    {
        return ECombatResult::CasterDefeated;
    }
    if (Player->bSeated || NowMs < Player->PostureReadyMs)
    {
        return ECombatResult::Seated;
    }
    if (Player->bCasting || Player->UnleashState == EUnleashState::Channel)
    {
        return ECombatResult::AlreadyCasting;
    }
    // Also on the way to a target out of reach.
    const int32 TargetId = Player->TargetId.Get(0);
    if (TargetId != 0 && Player->AttackTargetId == TargetId)
    {
        return ECombatResult::AlreadyAttacking;
    }
    // With auto attack a target out of reach is fine: the first swing walks there (owner decision 64).
    const ECombatResult Status = GetAttackStatus(PlayerId);
    if (Status != ECombatResult::Accepted && !(Status == ECombatResult::TargetOutOfRange && Player->bAutoAttack))
    {
        return Status;
    }
    EndAttack(*Player, ECombatResult::Replaced);
    // The last command counts: an ability still walking up gives way. One that only waits goes first, as before.
    if (Player->QueueTargetId != 0)
    {
        Player->QueuedAbility = NAME_None;
    }
    BeginAttack(*Player, TargetId);
    Swing(*Player);
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::SetAutoAttack(const int32 PlayerId, const bool bEnabled, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Player = FindCommandablePlayer(PlayerId);
    if (!Player)
    {
        return ECombatResult::UnknownCaster;
    }
    Player->bAutoAttack = bEnabled;
    if (!bEnabled)
    {
        EndAttack(*Player, ECombatResult::CastCancelled);
    }
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::GetAttackStatus(const int32 PlayerId) const
{
    const FCombatant* Player = Find(PlayerId);
    if (!Player || Player->Kind != ECombatantKind::Player)
    {
        return ECombatResult::UnknownCaster;
    }
    const FBasicAttack* Attack = Rules.FindBasicAttack(Player->Weapon);
    if (!Attack)
    {
        return ECombatResult::AbilityNotEquipped;
    }
    // Enemies only; attacks on players wait for an owner decision.
    return Player->TargetId.IsSet() ? CheckTarget(*Player, Player->TargetId.GetValue(), Attack->RangeCm, true) : ECombatResult::NoTarget;
}

void FCombatEncounter::BeginAttack(FCombatant& Player, const int32 TargetId)
{
    const FBasicAttack* Attack = Rules.FindBasicAttack(Player.Weapon);
    if (!Attack)
    {
        return;
    }
    Player.AttackTargetId = TargetId;
    Player.NextSwingMs = NowMs;
    Events.Add({ NowMs, ECombatEventType::AttackStarted, Player.Id, TargetId, Attack->Id, Attack->IntervalMs, ECombatResult::Accepted });
}

void FCombatEncounter::EndAttack(FCombatant& Player, const ECombatResult Reason)
{
    if (Player.AttackTargetId != 0)
    {
        Events.Add({ NowMs, ECombatEventType::AttackEnded, Player.Id, Player.AttackTargetId, NAME_None, 0, Reason });
        Player.AttackTargetId = 0;
    }
}

void FCombatEncounter::Swing(FCombatant& Player)
{
    // Read again for every swing: another weapon takes effect with the next one.
    const FBasicAttack* Attack = Rules.FindBasicAttack(Player.Weapon);
    if (!Attack)
    {
        EndAttack(Player, ECombatResult::LoadoutChanged);
        return;
    }
    // A swing waits for the shared cooldown of the last ability and for the channel, but starts no cooldown for abilities.
    int64 ReadyMs = FMath::Max(Player.SwingReadyMs, Player.GlobalReadyMs);
    if (Player.UnleashState == EUnleashState::Channel)
    {
        ReadyMs = FMath::Max(ReadyMs, Player.UnleashEndsMs);
    }
    if (NowMs < ReadyMs)
    {
        Player.NextSwingMs = ReadyMs;
        return;
    }
    const ECombatResult Status = CheckTarget(Player, Player.AttackTargetId, Attack->RangeCm, true);
    if (Status == ECombatResult::TargetOutOfRange || Status == ECombatResult::TargetHidden)
    {
        Player.NextSwingMs = NowMs + Rules.AttackRetryMs;
        if (Status == ECombatResult::TargetOutOfRange && Player.bAutoAttack)
        {
            StepIntoReach(Player, Player.AttackTargetId, Attack->RangeCm);
            Player.NextSwingMs = Player.StepReadyMs;
        }
        return;
    }
    if (Status != ECombatResult::Accepted)
    {
        EndAttack(Player, Status);
        return;
    }
    Player.LastActiveMs = NowMs;
    Player.SwingReadyMs = Player.NextSwingMs = NowMs + Attack->IntervalMs;
    Player.Blow = Attack;
    Player.BlowTargetId = Player.AttackTargetId;
    Player.BlowHits = 0;
    LandHit(Player);
    if (!Player.bAutoAttack)
    {
        EndAttack(Player, ECombatResult::Accepted);
    }
}

void FCombatEncounter::LandHit(FCombatant& Player)
{
    const FBasicAttack& Attack = *Player.Blow;
    const int32 HitIndex = Player.BlowHits++;
    Player.NextHitMs = NowMs + Attack.HitGapMs;
    if (Player.BlowHits >= Attack.Hits)
    {
        Player.Blow = nullptr;
    }
    // Reach was checked when the blow began. Who fell or disappeared since then is struck no more.
    const ECombatResult Status = CheckTarget(Player, Player.BlowTargetId, Attack.RangeCm, true);
    if (Status == ECombatResult::Accepted || Status == ECombatResult::TargetOutOfRange)
    {
        // Each hit counts for itself, with the buffs of its own moment.
        const int32 Damage = ScaleWeaponDamage(Player, Attack.Damage);
        Player.LastActiveMs = NowMs;
        ApplyDamage(Player, *FindMutable(Player.BlowTargetId), Attack.Id, Damage, Damage, HitIndex);
    }
}

// Owner decision 64: the server walks the character into reach. A hidden target gives no direction away.
void FCombatEncounter::StepIntoReach(FCombatant& Player, const int32 TargetId, const int32 RangeCm)
{
    if (NowMs < Player.StepReadyMs)
    {
        return;
    }
    Player.StepReadyMs = NowMs + Rules.AttackRetryMs;
    // shortcut: a straight line like the enemies' chase; navigation comes with the region map.
    const int64 StepCm = int64{Rules.WalkCmPerSecond} * GetMoveSpeedPercent(Player.Id) / 100 * Rules.AttackRetryMs / 1000;
    Player.PositionCm = MoveToward(Player.PositionCm, Find(TargetId)->PositionCm, StepCm, FMath::Max(0, RangeCm - 2));
    Player.LastActiveMs = NowMs;
    RefreshClaims(Player);
}

bool FCombatEncounter::SetPotions(const int32 PlayerId, const FName PotionId, const int32 Count)
{
    FCombatant* Player = FindMutable(PlayerId);
    if (!Player || Player->Kind != ECombatantKind::Player || Count < 0 || !Rules.FindPotion(PotionId))
    {
        return false;
    }
    Player->Potions.Add(PotionId, Count);
    return true;
}

void FCombatEncounter::SetEventActive(const FName Event, const bool bActive, const int64 AtMs)
{
    // Kills already due happen under the old state.
    AdvanceTo(AtMs);
    if (bActive)
    {
        ActiveEvents.Add(Event);
    }
    else
    {
        ActiveEvents.Remove(Event);
    }
}

ECombatResult FCombatEncounter::UsePotion(const int32 PlayerId, const FName PotionId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Player = FindCommandablePlayer(PlayerId);
    if (!Player)
    {
        return ECombatResult::UnknownCaster;
    }
    if (Player->IsDefeated())
    {
        return ECombatResult::CasterDefeated;
    }
    const FPotion* Potion = Rules.FindPotion(PotionId);
    if (!Potion)
    {
        return ECombatResult::UnknownItem;
    }
    if (Player->Potions.FindRef(PotionId) <= 0)
    {
        return ECombatResult::NoPotion;
    }
    if (Player->Level < Potion->MinLevel)
    {
        return ECombatResult::LevelTooLow;
    }
    int64& ReadyMs = Player->PotionReadyMs[static_cast<uint8>(Potion->Kind)];
    if (NowMs < ReadyMs)
    {
        return ECombatResult::PotionCooldown;
    }
    int64 Queued = 0;
    for (const FHealStep& Step : Player->HealQueue)
    {
        Queued += Step.Amount;
    }
    SyncFocus(*Player, NowMs);
    // Queued grade steps count only against another grade potion.
    const bool bHealthFull = Player->Health >= Player->MaxHealth;
    if ((Potion->Kind == EPotionKind::Health && Player->Health + Queued >= Player->MaxHealth)
        || (Potion->Kind == EPotionKind::HealthPercent && bHealthFull)
        || (Potion->Kind == EPotionKind::Vigor && bHealthFull && Player->Focus >= Rules.MaxFocus))
    {
        return ECombatResult::HealthFull;
    }

    Player->Potions.Add(PotionId, Player->Potions.FindRef(PotionId) - 1);
    ReadyMs = NowMs + Potion->LockMs;
    const int32 Percent = FMath::Max(1, ScalePercent(Player->MaxHealth, Potion->Amount));
    switch (Potion->Kind)
    {
    case EPotionKind::Health:
    {
        // Five equal steps over 4 s, the first at once; a second potion's steps wait behind the first's.
        const double Total = Potion->Amount * FMath::Pow(1.02, static_cast<double>(FMath::Max(Player->Level, 1) - 1));
        const int32 Step = FMath::Max(1, static_cast<int32>(Total) / 5);
        const bool bIdle = Player->HealQueue.IsEmpty();
        for (int32 Index = 0; Index < 5; ++Index)
        {
            Player->HealQueue.Add({ PotionId, Step });
        }
        if (bIdle)
        {
            Player->HealQueue.RemoveAt(0);
            Heal(*Player, PotionId, Step);
            Player->NextHealStepMs = NowMs + 1000;
        }
        break;
    }
    case EPotionKind::HealthPercent:
        Heal(*Player, PotionId, Percent);
        break;
    case EPotionKind::Vigor:
        Heal(*Player, PotionId, Percent);
        Player->Focus = FMath::Min(Rules.MaxFocus, Player->Focus + FMath::Max(1, Rules.MaxFocus * Potion->Amount / 100));
        break;
    default:
        Player->RegenBonusPercent = Potion->Amount;
        Player->RegenBonusEndsMs = NowMs + Potion->DurationMs;
        Events.Add({ NowMs, ECombatEventType::BuffApplied, PlayerId, PlayerId, PotionId, 0, ECombatResult::Accepted });
        break;
    }
    return ECombatResult::Accepted;
}

bool FCombatEncounter::SetOrbs(const int32 PlayerId, const int32 Count)
{
    FCombatant* Player = FindMutable(PlayerId);
    if (!Player || Player->Kind != ECombatantKind::Player || Count < 0 || Count > Rules.Unleash.MaxOrbs)
    {
        return false;
    }
    Player->Orbs = Count;
    return true;
}

int32 FCombatEncounter::GetMoveSpeedPercent(const int32 PlayerId) const
{
    const FCombatant* Player = Find(PlayerId);
    return Player && Player->UnleashState == EUnleashState::Active ? Rules.Unleash.MoveSpeedPercent : 100;
}

ECombatResult FCombatEncounter::Unleash(const int32 PlayerId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Player = FindCommandablePlayer(PlayerId);
    if (!Player)
    {
        return ECombatResult::UnknownCaster;
    }
    if (Player->IsDefeated())
    {
        return ECombatResult::CasterDefeated;
    }
    if (Player->bSeated || NowMs < Player->PostureReadyMs)
    {
        return ECombatResult::Seated;
    }
    if (Player->UnleashState != EUnleashState::None)
    {
        return ECombatResult::AlreadyUnleashed;
    }
    if (Player->bCasting)
    {
        return ECombatResult::AlreadyCasting;
    }
    if (Player->Orbs < Rules.Unleash.MaxOrbs)
    {
        return ECombatResult::NotEnoughOrbs;
    }
    // Hits and movement do not stop the channel; only its end spends the orbs.
    Player->UnleashState = EUnleashState::Channel;
    Player->UnleashEndsMs = NowMs + Rules.Unleash.ChannelMs;
    Events.Add({ NowMs, ECombatEventType::UnleashChannel, PlayerId, PlayerId, NAME_None, Rules.Unleash.ChannelMs,
        ECombatResult::Accepted });
    return ECombatResult::Accepted;
}

void FCombatEncounter::AdvanceUnleash(FCombatant& Player)
{
    if (Player.UnleashState == EUnleashState::Active)
    {
        EndUnleash(Player, ECombatResult::Accepted);
        return;
    }
    Player.UnleashState = EUnleashState::Active;
    Player.UnleashEndsMs = NowMs + Rules.Unleash.DurationMs;
    Player.Orbs = 0;
    Events.Add({ NowMs, ECombatEventType::Unleashed, Player.Id, Player.Id, NAME_None, Rules.Unleash.DurationMs,
        ECombatResult::Accepted });
}

void FCombatEncounter::EndUnleash(FCombatant& Player, const ECombatResult Reason)
{
    Player.UnleashState = EUnleashState::None;
    Events.Add({ NowMs, ECombatEventType::UnleashEnded, Player.Id, Player.Id, NAME_None, 0, Reason });
}

ECombatResult FCombatEncounter::Sit(const int32 PlayerId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Player = FindCommandablePlayer(PlayerId);
    if (!Player)
    {
        return ECombatResult::UnknownCaster;
    }
    if (Player->IsDefeated())
    {
        return ECombatResult::CasterDefeated;
    }
    if (Player->bSeated)
    {
        return ECombatResult::AlreadySeated;
    }
    if (Player->bCasting || Player->UnleashState == EUnleashState::Channel)
    {
        return ECombatResult::AlreadyCasting;
    }
    if (NowMs < Player->PostureReadyMs)
    {
        return ECombatResult::Seated;
    }
    EndAttack(*Player, ECombatResult::Seated);
    Player->QueuedAbility = NAME_None;
    Player->bSeated = true;
    Player->PostureReadyMs = NowMs + Rules.PostureChangeMs;
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::Stand(const int32 PlayerId, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Player = FindCommandablePlayer(PlayerId);
    if (!Player)
    {
        return ECombatResult::UnknownCaster;
    }
    if (!Player->bSeated)
    {
        return ECombatResult::NotSeated;
    }
    Player->bSeated = false;
    Player->PostureReadyMs = NowMs + Rules.PostureChangeMs;
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::PickUpDrop(const int32 PlayerId, const int32 DropId, const int64 AtMs, const bool bInventoryFull)
{
    AdvanceTo(AtMs);
    const FCombatant* Player = FindCommandablePlayer(PlayerId);
    if (!Player)
    {
        return ECombatResult::UnknownCaster;
    }
    if (Player->IsDefeated())
    {
        return ECombatResult::CasterDefeated;
    }
    FLootDrop* Drop = Drops.FindByPredicate([DropId](const FLootDrop& Entry) { return Entry.Id == DropId; });
    if (!Drop)
    {
        return ECombatResult::UnknownDrop;
    }
    if (Drop->TakenBy != 0)
    {
        return ECombatResult::DropTaken;
    }
    const bool bAllowed = NowMs >= Drop->FreeMs
        || (NowMs < Drop->OwnerUntilMs ? Drop->OwnerId == PlayerId : Drop->SecondOwnerId == PlayerId);
    if (!bAllowed)
    {
        return ECombatResult::DropNotFree;
    }
    if (!WithinRange(Player->PositionCm, Drop->PositionCm, Rules.PickupRangeCm))
    {
        return ECombatResult::TargetOutOfRange;
    }
    if (bInventoryFull)
    {
        return ECombatResult::InventoryFull;
    }
    Drop->TakenBy = PlayerId;
    Events.Add({ NowMs, ECombatEventType::PickedUp, PlayerId, DropId, Drop->Item, Drop->Quantity, ECombatResult::Accepted });
    return ECombatResult::Accepted;
}

ECombatResult FCombatEncounter::RecordSupport(const FSupportReport& Report, const int64 AtMs)
{
    AdvanceTo(AtMs);
    const bool bBeneficiaryKind = Report.Kind != EContributionKind::Interrupt && Report.Kind != EContributionKind::Intercept;
    if (Report.Key.IsEmpty() || Report.Kind == EContributionKind::Damage || Report.Kind == EContributionKind::ThreatTaken
        || Report.Amount <= 0 || (bBeneficiaryKind && Report.BeneficiaryId == Report.SourceId))
    {
        return ECombatResult::InvalidReport;
    }
    if (SupportKeys.Contains(Report.Key))
    {
        return ECombatResult::DuplicateReport;
    }
    const FCombatant* Source = FindCommandablePlayer(Report.SourceId);
    if (!Source)
    {
        return ECombatResult::UnknownCaster;
    }
    if (Source->IsDefeated())
    {
        return ECombatResult::CasterDefeated;
    }
    const FCombatant* Enemy = Find(Report.EnemyId);
    if (!Enemy || Enemy->Kind != ECombatantKind::Enemy)
    {
        return ECombatResult::UnknownTarget;
    }
    if (Enemy->bGone)
    {
        return ECombatResult::TargetGone;
    }
    if (Enemy->IsDefeated())
    {
        return ECombatResult::TargetDefeated;
    }
    const bool bEngaged = bBeneficiaryKind
        ? Contributions.ContainsByPredicate([&Report](const FContribution& Entry)
            {
                return Entry.EnemyId == Report.EnemyId && Entry.Kind == EContributionKind::ThreatTaken
                    && Entry.TargetId == Report.BeneficiaryId && Entry.Actual > 0;
            })
        : Enemy->AggroId.IsSet();
    if (!bEngaged)
    {
        return ECombatResult::NotEngaged;
    }
    SupportKeys.Add(Report.Key);
    Contributions.Add({ Enemy->Id, Enemy->Life, Enemy->Phase, Report.SourceId, Report.BeneficiaryId, Report.Kind,
        Report.Amount, Report.Amount });
    return ECombatResult::Accepted;
}

int32 FCombatEncounter::Roll(const FString& Key, const int32 OutOf) const
{
    FRandomStream Stream(static_cast<int32>(HashCombine(GetTypeHash(Seed), GetTypeHash(Key))));
    return Stream.RandRange(0, OutOf - 1);
}

void FCombatEncounter::GrantOrbs(const FKillRecord& Kill)
{
    const FUnleashRules& Unleash = Rules.Unleash;
    const bool bUnique = Kill.Tier == EEncounterTier::Unique;
    // Everyone who took part rolls for themselves, so nobody has to race for the last hit.
    TMap<int32, int64> Shares;
    int64 Total = 0;
    if (bUnique)
    {
        for (const FContribution& Entry : Contributions)
        {
            if (Entry.EnemyId == Kill.EnemyId && Entry.Life == Kill.Life && Entry.Kind != EContributionKind::ThreatTaken)
            {
                Shares.FindOrAdd(Entry.SourceId) += Entry.Actual;
            }
        }
        Total = Find(Kill.EnemyId)->MaxHealth;
    }
    else
    {
        Shares = Kill.Hate;
        for (const TPair<int32, int64>& Entry : Shares)
        {
            Total += Entry.Value;
        }
    }
    Shares.KeySort(TLess<int32>());
    for (const TPair<int32, int64>& Entry : Shares)
    {
        FCombatant* Player = FindMutable(Entry.Key);
        if (Entry.Value <= 0 || Entry.Value * 100 < Total * (bUnique ? Unleash.MinUniquePercent : Unleash.MinHatePercent)
            || !Player || Player->bGone || Player->IsDefeated() || Player->UnleashState == EUnleashState::Active
            || Player->Orbs >= Unleash.MaxOrbs)
        {
            continue;
        }
        const int32 LevelsOver = FMath::Max(0, Player->Level - Kill.Level - Unleash.GraceLevels);
        int32 Chance = FMath::Max(Unleash.MinOrbChance, Unleash.OrbChance - LevelsOver * Unleash.ChancePerLevel);
        if (Kill.Tier == EEncounterTier::Giant || Kill.Tier == EEncounterTier::PartyGiant)
        {
            Chance *= Unleash.GiantOrbFactor;
        }
        // A Unique fills the whole bar.
        if (bUnique || RollChance(FString::Printf(TEXT("%d:%d:%d:Orb"), Kill.EnemyId, Kill.Life, Player->Id), Chance, 10000))
        {
            Player->Orbs = bUnique ? Unleash.MaxOrbs : Player->Orbs + 1;
            Events.Add({ NowMs, ECombatEventType::OrbGained, Kill.EnemyId, Player->Id, NAME_None, Player->Orbs,
                ECombatResult::Accepted });
        }
    }
}

int32 FCombatEncounter::GrantKillRewards(const int32 EnemyId, const int32 Life)
{
    FKillRecord* Kill = Kills.FindByPredicate(
        [EnemyId, Life](const FKillRecord& Entry) { return Entry.EnemyId == EnemyId && Entry.Life == Life; });
    if (!Kill || Kill->bRewardsDecided)
    {
        return 0;
    }
    Kill->bRewardsDecided = true;
    GrantOrbs(*Kill);
    // The kill time decides event windows, so a late report cannot change the outcome.
    const int64 UtcMs = StartUtcMs + Kill->TimeMs;
    const auto Applies = [this, Kill, UtcMs](const FLootRow& Row)
    {
        return Row.Profile == Kill->LootProfile && Kill->Level >= Row.MinLevel && Kill->Level <= Row.MaxLevel
            && (Row.Event.IsNone() || ActiveEvents.Contains(Row.Event))
            && (Row.EndUtcMs <= 0 || (UtcMs >= Row.StartUtcMs && UtcMs < Row.EndUtcMs));
    };
    const FString KillKey = FString::Printf(TEXT("%d:%d:"), EnemyId, Life);
    int32 Granted = 0;

    if (Kill->Tier == EEncounterTier::Unique)
    {
        // A named Unique keeps personal loot and experience for every eligible participant (#54).
        for (const int32 PlayerId : Kill->Eligible)
        {
            const FString Prefix = KillKey + FString::Printf(TEXT("%d:"), PlayerId);
            if (Kill->Experience > 0)
            {
                ExperienceGrants.Add({ Prefix + TEXT("Experience"), PlayerId, Kill->Experience });
                ++Granted;
            }
            for (const FLootRow& Row : Content.Loot)
            {
                const FString Key = Prefix + Row.Id.ToString();
                if (Applies(Row) && RollChance(Key, Row.ChancePermille, 1000))
                {
                    const int64 FreeMs = Kill->TimeMs + Rules.DropStageMs;
                    Drops.Add({ Drops.Num() + 1, Key, PlayerId, Row.Item, Row.Quantity, Kill->PositionCm, FreeMs, 0, FreeMs });
                    ++Granted;
                }
            }
        }
        return Granted;
    }

    // Experience by hate share (owner decision 25), in player order.
    TArray<int32> Players;
    Kill->Hate.GenerateKeyArray(Players);
    Players.Sort();
    int64 TotalHate = 0;
    for (const int32 PlayerId : Players)
    {
        TotalHate += Kill->Hate[PlayerId];
    }
    for (const int32 PlayerId : Players)
    {
        const int64 Amount = TotalHate > 0 ? int64{Kill->Experience} * Kill->Hate[PlayerId] / TotalHate : 0;
        if (Amount > 0)
        {
            ExperienceGrants.Add({ KillKey + FString::Printf(TEXT("%d:Experience"), PlayerId), PlayerId,
                static_cast<int32>(Amount) });
            ++Granted;
        }
    }
    // One roll per kill for the claim holder (owner decisions 17 and 23).
    if (Kill->ClaimId == 0)
    {
        return Granted;
    }
    const int32 Second = Kill->AggroHolderId != Kill->ClaimId ? Kill->AggroHolderId : 0;
    const int64 OwnerUntilMs = Kill->TimeMs + Rules.DropStageMs;
    const int64 FreeMs = Second != 0 ? OwnerUntilMs + Rules.DropStageMs : OwnerUntilMs;
    for (const FLootRow& Row : Content.Loot)
    {
        const FString Key = KillKey + Row.Id.ToString();
        if (Applies(Row) && RollChance(Key, Row.ChancePermille, 1000))
        {
            Drops.Add({ Drops.Num() + 1, Key, Kill->ClaimId, Row.Item, Row.Quantity, Kill->PositionCm, OwnerUntilMs,
                Second, FreeMs });
            ++Granted;
        }
    }
    return Granted;
}

void FCombatEncounter::MoveCombatant(const int32 Id, const FIntPoint PositionCm, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Combatant = FindMutable(Id);
    if (!Combatant || Combatant->PositionCm == PositionCm)
    {
        return;
    }
    if (Combatant->bCasting)
    {
        Interrupt(*Combatant, ECombatResult::CasterMoved);
    }
    Combatant->PositionCm = PositionCm;
    if (Combatant->Kind == ECombatantKind::Player)
    {
        EndAttack(*Combatant, ECombatResult::CasterMoved);
        Combatant->QueuedAbility = NAME_None;
        Combatant->LastActiveMs = NowMs;
        if (Combatant->bSeated)
        {
            Combatant->bSeated = false;
            Combatant->PostureReadyMs = NowMs + Rules.PostureChangeMs;
        }
        RefreshClaims(*Combatant);
    }
}

void FCombatEncounter::SetBystander(const int32 Id)
{
    if (FCombatant* Combatant = FindMutable(Id))
    {
        Combatant->bBystander = true;
    }
}

TArray<FMapSign> FCombatEncounter::GetMapSigns(const int32 ViewerId) const
{
    TArray<FMapSign> Signs;
    const FCombatant* Viewer = Find(ViewerId);
    if (!Viewer || Viewer->bGone)
    {
        return Signs;
    }
    for (const FCombatant& Other : Combatants)
    {
        if (Other.Id == ViewerId || Other.Kind == ECombatantKind::Object || Other.bHidden || Other.bGone || Other.IsDefeated()
            || FVector2D::Distance(FVector2D(Other.PositionCm), FVector2D(Viewer->PositionCm)) > MapReachCm)
        {
            continue;
        }
        Signs.Add({ Other.Kind == ECombatantKind::Player ? EMapSign::Player : Other.Kind == ECombatantKind::Trader ? EMapSign::Npc
            : Other.Tier == EEncounterTier::Unique ? EMapSign::Unique : EMapSign::Enemy, Other.PositionCm });
    }
    return Signs;
}

void FCombatEncounter::SetHidden(const int32 Id, const bool bHidden, const int64 AtMs)
{
    AdvanceTo(AtMs);
    if (FCombatant* Combatant = FindMutable(Id))
    {
        Combatant->bHidden = bHidden;
    }
}

void FCombatEncounter::RemoveFromZone(const int32 Id, const int64 AtMs)
{
    AdvanceTo(AtMs);
    FCombatant* Combatant = FindMutable(Id);
    if (!Combatant || Combatant->bGone)
    {
        return;
    }
    if (Combatant->bCasting)
    {
        Interrupt(*Combatant, ECombatResult::CastCancelled);
    }
    if (Combatant->bWindingUp)
    {
        CancelWindUp(*Combatant, ECombatResult::CastCancelled);
    }
    EndAttack(*Combatant, ECombatResult::CastCancelled);
    Combatant->Blow = nullptr;
    Combatant->QueuedAbility = NAME_None;
    // Leaving breaks the channel and keeps the orbs; a running unleashing runs out on the server clock.
    if (Combatant->UnleashState == EUnleashState::Channel)
    {
        EndUnleash(*Combatant, ECombatResult::CastCancelled);
    }
    Combatant->bGone = true;
    Combatant->AggroId.Reset();
    if (Combatant->Kind == ECombatantKind::Player)
    {
        RefreshClaims(*Combatant);
    }
}

void FCombatEncounter::ResolveCast(FCombatant& Caster, const FCombatAbility& Ability, const int32 TargetId)
{
    const ECombatResult TargetCheck = Ability.IsSelfBuff()
        ? ECombatResult::Accepted
        : CheckTarget(Caster, TargetId, Ability.RangeCm, true);
    if (TargetCheck != ECombatResult::Accepted)
    {
        Caster.QueuedAbility = NAME_None;
        Events.Add({ NowMs, ECombatEventType::CastInterrupted, Caster.Id, TargetId, Ability.Id, 0, TargetCheck });
        return;
    }

    // Cost and cooldown apply only to a cast that resolves.
    SyncFocus(Caster, NowMs);
    Caster.LastActiveMs = NowMs;
    Caster.Focus -= Ability.FocusCost;
    Caster.AbilityReadyMs.Add(Ability.Id, NowMs + Ability.CooldownMs);
    if (Ability.IsSelfBuff())
    {
        Caster.ActiveBuff = FActiveCombatBuff{ Ability.Id, NowMs + Ability.SelfBuff.DurationMs };
        Events.Add({ NowMs, ECombatEventType::BuffApplied, Caster.Id, Caster.Id, Ability.Id, 0, ECombatResult::Accepted });
        return;
    }

    int32 Damage = Ability.Damage;
    if (Ability.Element.IsNone())
    {
        Damage = ScaleWeaponDamage(Caster, Damage);
    }
    else
    {
        Damage = ScaleDamage(Damage, Caster.Armor.SpellDamagePercent);
        Damage = Caster.UnleashState == EUnleashState::Active ? ScaleDamage(Damage, Rules.Unleash.DamagePercent) : Damage;
    }
    FCombatant& Target = *FindMutable(TargetId);
    ApplyDamage(Caster, Target, Ability.Id, Damage, Damage);
    if (Ability.bHandsOver && Caster.bAutoAttack && !Target.IsDefeated())
    {
        BeginAttack(Caster, TargetId);
    }
}

int32 FCombatEncounter::ScaleWeaponDamage(const FCombatant& Player, int32 Damage) const
{
    if (const FCombatBuffEffect* Buff = FindActiveBuff(Player))
    {
        Damage = ScaleDamage(Damage, Buff->WeaponDamagePercent);
    }
    return Player.UnleashState == EUnleashState::Active ? ScaleDamage(Damage, Rules.Unleash.DamagePercent) : Damage;
}

bool FCombatEncounter::CanChase(const FCombatant& Enemy, const FCombatant* Target) const
{
    return Target && !Target->bGone && !Target->IsDefeated()
        && (Enemy.LeashRangeCm <= 0 || WithinRange(Enemy.HomeCm, Target->PositionCm, Enemy.LeashRangeCm));
}

FCombatant* FCombatEncounter::FindNextTarget(const FCombatant& Enemy)
{
    FCombatant* Best = nullptr;
    int64 BestHate = 0;
    for (const TPair<int32, int64>& Entry : Enemy.Hate)
    {
        FCombatant* Candidate = FindMutable(Entry.Key);
        if (CanChase(Enemy, Candidate) && !Candidate->bHidden
            && (!Best || Entry.Value > BestHate || (Entry.Value == BestHate && Candidate->Id < Best->Id)))
        {
            Best = Candidate;
            BestHate = Entry.Value;
        }
    }
    return Best;
}

// Hate as in Silkroad Online (owner decision 24): a target seat and one challenger seat.
void FCombatEncounter::AddHate(FCombatant& Enemy, const FCombatant& Player, const int32 Damage)
{
    if (Damage <= 0)
    {
        return;
    }
    Enemy.Hate.FindOrAdd(Player.Id) += FMath::Max<int64>(1, int64{Damage} * Rules.HatePercent / 100);
    if (Enemy.ClaimId == 0)
    {
        Enemy.ClaimId = Player.Id;
        RefreshClaims(Player);
    }
    // The killing blow still moves the seats, so the kill records the right aggro holder.
    if (Enemy.AttackIntervalMs <= 0)
    {
        return;
    }
    const auto TakeTargetSeat = [this, &Enemy, &Player]()
    {
        if (Enemy.AggroId.IsSet())
        {
            Enemy.ChallengerId = Enemy.AggroId.GetValue();
            Enemy.ChallengerLastHitMs = Enemy.TargetLastHitMs;
        }
        Enemy.AggroId = Player.Id;
        Enemy.TargetLastHitMs = NowMs;
    };
    if (!Enemy.AggroId.IsSet())
    {
        TakeTargetSeat();
        // The first strike lands one interval after the pull.
        Enemy.NextAttackMs = NowMs + Enemy.AttackIntervalMs - Enemy.WindUpMs;
        return;
    }
    const int32 TargetId = Enemy.AggroId.GetValue();
    if (Player.Id == TargetId)
    {
        Enemy.TargetLastHitMs = NowMs;
        return;
    }
    // A challenger who left, died or ran beyond the leash no longer holds the seat.
    if (Enemy.ChallengerId == Player.Id || !CanChase(Enemy, Find(Enemy.ChallengerId)))
    {
        Enemy.ChallengerId = Player.Id;
        Enemy.ChallengerLastHitMs = NowMs;
        if (Enemy.Hate.FindRef(TargetId) < Enemy.Hate.FindRef(Player.Id)
            || NowMs - Enemy.TargetLastHitMs >= 2 * int64{Enemy.AttackIntervalMs})
        {
            Enemy.ChallengerId = 0;
            TakeTargetSeat();
        }
        return;
    }
    // A third attacker takes the target seat only from farther away than the target.
    const FCombatant* Target = Find(TargetId);
    if (!Target || DistanceSquared(Enemy.PositionCm, Player.PositionCm) > DistanceSquared(Enemy.PositionCm, Target->PositionCm))
    {
        TakeTargetSeat();
    }
}

void FCombatEncounter::RefreshClaims(const FCombatant& Player)
{
    for (FCombatant& Enemy : Combatants)
    {
        if (Enemy.Kind != ECombatantKind::Enemy || Enemy.ClaimId != Player.Id || Enemy.IsDefeated())
        {
            continue;
        }
        const bool bAway = Player.bGone || Player.IsDefeated()
            || (Enemy.LeashRangeCm > 0 && !WithinRange(Enemy.HomeCm, Player.PositionCm, Enemy.LeashRangeCm));
        if (!bAway)
        {
            Enemy.bClaimLapsed |= Enemy.ClaimAwaySinceMs >= 0 && NowMs - Enemy.ClaimAwaySinceMs > Rules.ClaimLapseMs;
            Enemy.ClaimAwaySinceMs = -1;
        }
        else if (Enemy.ClaimAwaySinceMs < 0)
        {
            Enemy.ClaimAwaySinceMs = NowMs;
        }
    }
}

void FCombatEncounter::StartEnemyAttack(FCombatant& Enemy)
{
    Enemy.NextAttackMs += Enemy.AttackIntervalMs;
    FCombatant* Target = FindMutable(Enemy.AggroId.GetValue());
    if (!CanChase(Enemy, Target))
    {
        Target = FindNextTarget(Enemy);
        if (!Target)
        {
            ResetEnemy(Enemy);
            return;
        }
        Enemy.AggroId = Target->Id;
        Enemy.TargetLastHitMs = NowMs;
        Enemy.ChallengerId = Enemy.ChallengerId == Target->Id ? 0 : Enemy.ChallengerId;
    }
    if (Target->bHidden)
    {
        return;
    }
    // shortcut: the enemy moves on its attack cadence in a straight line; navigation comes with the region map.
    if (Enemy.MoveCmPerSecond > 0 && !WithinRange(Enemy.PositionCm, Target->PositionCm, Enemy.AttackRangeCm))
    {
        Enemy.PositionCm = MoveToward(Enemy.PositionCm, Target->PositionCm,
            int64{Enemy.MoveCmPerSecond} * Enemy.AttackIntervalMs / 1000, FMath::Max(0, Enemy.AttackRangeCm - 2));
    }
    if (!WithinRange(Enemy.PositionCm, Target->PositionCm, Enemy.AttackRangeCm))
    {
        return;
    }
    ++Enemy.AttackCount;
    const FEnemyAttack* Attack = ChooseAttack(Enemy);
    const int32 WindUpMs = Attack ? Attack->StrikeMs : 0;
    Enemy.Attack = Attack;
    Enemy.WindUpSkill = Attack ? Attack->Id : NAME_None;
    Enemy.WindUpDamage = Attack ? ScaleDamage(Enemy.AttackDamage, Attack->DamagePercent) : Enemy.AttackDamage;
    Enemy.WindUpTargetId = Target->Id;
    // A light strike that follows lands one interval after this impact.
    Enemy.NextAttackMs = NowMs + WindUpMs + Enemy.AttackIntervalMs - Enemy.WindUpMs;
    Enemy.AreaFromCm = Enemy.AreaToCm = Enemy.PositionCm;
    if (Attack && Attack->Area == EAttackArea::Lane)
    {
        // A target on the very same spot gives no direction; then the lane points along X.
        const FVector2D ToTarget(Target->PositionCm - Enemy.PositionCm);
        const FVector2D Way = (ToTarget.IsZero() ? FVector2D(1.0, 0.0) : ToTarget.GetSafeNormal()) * Attack->LengthCm;
        Enemy.AreaToCm += FIntPoint(FMath::RoundToInt32(Way.X), FMath::RoundToInt32(Way.Y));
    }
    if (WindUpMs <= 0)
    {
        ResolveEnemyStrike(Enemy);
        return;
    }
    Enemy.bWindingUp = true;
    Enemy.WindUpEndsMs = NowMs + WindUpMs;
    Events.Add({ NowMs, ECombatEventType::AttackWindUp, Enemy.Id, Target->Id, Enemy.WindUpSkill, WindUpMs,
        ECombatResult::Accepted });
}

const FEnemyAttack* FCombatEncounter::ChooseAttack(const FCombatant& Enemy) const
{
    const FEnemyFamily* Family = Content.FindFamily(Enemy.Family);
    if (!Family)
    {
        return nullptr;
    }
    int32 Total = 0;
    for (const FEnemyAttack& Attack : Family->Attacks)
    {
        Total += Attack.Weight;
    }
    if (Total <= 0)
    {
        return nullptr;
    }
    // Keyed by the attack's number in this life, so no client command can shift the draw.
    int32 Draw = Roll(FString::Printf(TEXT("%d:%d:%d:Attack"), Enemy.Id, Enemy.Life, Enemy.AttackCount), Total);
    return Family->Attacks.FindByPredicate([&Draw](const FEnemyAttack& Attack) { return (Draw -= Attack.Weight) < 0; });
}

static ECombatResult FindAbsence(const FCombatant& Target)
{
    return Target.bGone ? ECombatResult::TargetGone : Target.IsDefeated() ? ECombatResult::TargetDefeated
        : Target.bHidden ? ECombatResult::TargetHidden : ECombatResult::Accepted;
}

// Owner decision 87: a light strike never misses, whoever was in reach when the wind-up started is hit, also after
// walking away. A heavy one hits whoever stands in its area at the impact.
void FCombatEncounter::ResolveEnemyStrike(FCombatant& Enemy)
{
    if (Enemy.Attack && Enemy.Attack->bHeavy)
    {
        StrikeArea(Enemy);
        return;
    }
    FCombatant& Target = *FindMutable(Enemy.WindUpTargetId);
    if (const ECombatResult Absence = FindAbsence(Target); Absence != ECombatResult::Accepted)
    {
        CancelWindUp(Enemy, Absence);
        return;
    }
    Enemy.bWindingUp = false;
    HitPlayer(Enemy, Target);
}

void FCombatEncounter::StrikeArea(FCombatant& Enemy)
{
    Enemy.bWindingUp = false;
    // Also players the attack was not meant for, and also when its target is gone.
    TArray<FCombatant*> Hit;
    for (FCombatant& Player : Combatants)
    {
        if (Player.Kind == ECombatantKind::Player && !Player.bGone && !Player.IsDefeated() && !Player.bHidden && !Player.bBystander && IsInArea(Enemy, Player.PositionCm))
        {
            Hit.Add(&Player);
        }
    }
    Events.Add({ NowMs, ECombatEventType::AreaStruck, Enemy.Id, Enemy.WindUpTargetId, Enemy.WindUpSkill, Hit.Num(),
        FindAbsence(*FindMutable(Enemy.WindUpTargetId)) });
    for (FCombatant* Player : Hit)
    {
        HitPlayer(Enemy, *Player);
    }
}

void FCombatEncounter::HitPlayer(FCombatant& Enemy, FCombatant& Target)
{
    int32 Damage = ScaleDamage(Enemy.WindUpDamage, Target.Armor.IncomingDamagePercent);
    if (const FCombatBuffEffect* Buff = FindActiveBuff(Target))
    {
        Damage = ScaleDamage(Damage, Buff->IncomingDamagePercent);
    }
    ApplyDamage(Enemy, Target, Enemy.WindUpSkill, Damage, Enemy.WindUpDamage);
}

void FCombatEncounter::CancelWindUp(FCombatant& Enemy, const ECombatResult Reason)
{
    Enemy.bWindingUp = false;
    Events.Add({ NowMs, ECombatEventType::CastInterrupted, Enemy.Id, Enemy.WindUpTargetId, Enemy.WindUpSkill, 0, Reason });
}

void FCombatEncounter::ApplyDamage(
    FCombatant& Source, FCombatant& Target, const FName AbilityId, const int32 Amount, const int32 Intended, const int32 HitIndex)
{
    SyncHealth(Target, NowMs);
    const int32 Dealt = FMath::Min(Amount, Target.Health);
    Target.Health -= Dealt;
    Events.Add({ NowMs, ECombatEventType::Hit, Source.Id, Target.Id, AbilityId, Dealt, ECombatResult::Accepted, HitIndex });
    if (Target.Kind == ECombatantKind::Player && Target.bSeated)
    {
        // A hit stands a sitting player up.
        Target.bSeated = false;
        Target.PostureReadyMs = NowMs + Rules.PostureChangeMs;
    }
    if (Source.Kind == ECombatantKind::Player && Target.Kind == ECombatantKind::Enemy)
    {
        Contributions.Add({ Target.Id, Target.Life, Target.Phase, Source.Id, Target.Id, EContributionKind::Damage,
            Intended, Dealt });
        AddHate(Target, Source, Dealt);
    }
    else if (Source.Kind == ECombatantKind::Enemy && Target.Kind == ECombatantKind::Player)
    {
        Contributions.Add({ Source.Id, Source.Life, Source.Phase, Source.Id, Target.Id, EContributionKind::ThreatTaken,
            Intended, Dealt });
    }

    if (Target.IsDefeated())
    {
        Events.Add({ NowMs, ECombatEventType::Defeated, Source.Id, Target.Id, AbilityId, 0, ECombatResult::Accepted });
        if (Target.Kind == ECombatantKind::Enemy)
        {
            RecordKill(Target);
            for (FCombatant& Attacker : Combatants)
            {
                if (Attacker.AttackTargetId == Target.Id)
                {
                    EndAttack(Attacker, ECombatResult::TargetDefeated);
                }
            }
        }
        EndAttack(Target, ECombatResult::CasterDefeated);
        Target.Blow = nullptr;
        Target.QueuedAbility = NAME_None;
        Target.AggroId.Reset();
        Target.ActiveBuff.Reset();
        Target.HealQueue.Reset();
        if (Target.bCasting)
        {
            Interrupt(Target, ECombatResult::CasterDefeated);
        }
        if (Target.bWindingUp)
        {
            CancelWindUp(Target, ECombatResult::CasterDefeated);
        }
        if (Target.UnleashState != EUnleashState::None)
        {
            EndUnleash(Target, ECombatResult::CasterDefeated);
        }
        if (Target.Kind == ECombatantKind::Player)
        {
            RefreshClaims(Target);
        }
    }
}

void FCombatEncounter::RecordKill(FCombatant& Enemy)
{
    FKillRecord& Kill = Kills.Add_GetRef({ Enemy.Id, Enemy.Life, Enemy.Tier, Enemy.Level, Enemy.LootProfile,
        Enemy.Experience, Enemy.PositionCm, NowMs });
    // Own effective damage or accepted support counts; group membership and the last hit add nothing.
    for (const FContribution& Entry : Contributions)
    {
        if (Entry.EnemyId == Enemy.Id && Entry.Kind != EContributionKind::ThreatTaken && Entry.Actual > 0)
        {
            Kill.Eligible.AddUnique(Entry.SourceId);
        }
    }
    Kill.Eligible.Sort();
    Kill.Hate = Enemy.Hate;
    if (Enemy.Tier != EEncounterTier::Unique)
    {
        // The first attacker keeps the claim unless away too long or holding too little of the hate.
        int64 TotalHate = 0;
        for (const TPair<int32, int64>& Entry : Enemy.Hate)
        {
            TotalHate += Entry.Value;
        }
        // The enemy turns from an absent target only on its next swing; the kill already looks past it.
        const FCombatant* Holder = Enemy.AggroId.IsSet() ? Find(Enemy.AggroId.GetValue()) : nullptr;
        if (!CanChase(Enemy, Holder))
        {
            Holder = FindNextTarget(Enemy);
        }
        const int32 AggroHolder = Holder ? Holder->Id : 0;
        const bool bLapsed = Enemy.bClaimLapsed
            || (Enemy.ClaimAwaySinceMs >= 0 && NowMs - Enemy.ClaimAwaySinceMs > Rules.ClaimLapseMs);
        const bool bLowHate = Enemy.Hate.FindRef(Enemy.ClaimId) * 100 < TotalHate * Rules.ClaimMinHatePercent;
        Kill.ClaimId = (bLapsed || bLowHate) && AggroHolder != 0 ? AggroHolder : Enemy.ClaimId;
        Kill.AggroHolderId = AggroHolder;
        // shortcut: two or more players with hate stand in for a group until groups exist (#142).
        if (Enemy.ZoneIndex != INDEX_NONE && Enemy.Hate.Num() >= 2)
        {
            ZoneArmed[Enemy.ZoneIndex] = true;
        }
    }
    GrantKillRewards(Enemy.Id, Enemy.Life);
    if (Enemy.ZoneIndex != INDEX_NONE)
    {
        const FEncounterTierRules& Tier = GetTierRules(Enemy.Tier);
        Enemy.RespawnAtMs = NowMs + Random.RandRange(Tier.RespawnMinMs, Tier.RespawnMaxMs);
    }
}

void FCombatEncounter::Interrupt(FCombatant& Caster, const ECombatResult Reason)
{
    Caster.bCasting = false;
    Caster.QueuedAbility = NAME_None;
    Events.Add({ NowMs, ECombatEventType::CastInterrupted, Caster.Id, Caster.CastTargetId, Caster.CastAbility, 0, Reason });
}
}
