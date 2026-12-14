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

const FCombatAbility* FCombatRules::FindAbility(const FName Id) const
{
    return Abilities.FindByPredicate([Id](const FCombatAbility& Ability) { return Ability.Id == Id; });
}

int32 FCombatRules::GetPlayerMaxHealth(const int32 Level) const
{
    return static_cast<int32>(FMath::Clamp<int64>(
        PlayerMaxHealth + int64{FMath::Max(Level, 1) - 1} * PlayerHealthPerLevel, 1, MAX_int32));
}

const FCombatRules& GetBaseCombatRules()
{
    static const FName Bow(TEXT("Bow"));
    static const FName Hengdao(TEXT("Hengdao"));
    static const FCombatRules Rules{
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
    };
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
    Player.NextRegenMs = NowMs + Rules.HealthRegenIntervalMs;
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
    const auto Unlocked = [&Zone](const EEncounterTier Tier) { return Zone.Level >= GetTierRules(Tier).UnlockLevel; };
    TArray<int32> Ids;
    if (!Content.FindFamily(Zone.Family) || !Unlocked(Zone.Tier) || Zone.MaxActive < 1
        || Zone.MaxActive > TSet<FIntPoint>(Zone.Candidates).Num() || Zone.UpgradePermille < 0 || Zone.UpgradePermille > 1000
        || (Zone.UpgradePermille > 0 && !Unlocked(Zone.UpgradeTier)))
    {
        return Ids;
    }
    const int32 ZoneIndex = Zones.Add(Zone);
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
    const bool bUpgrade = Zone.UpgradePermille > 0 && Random.RandRange(0, 999) < Zone.UpgradePermille;
    Enemy.Tier = bUpgrade ? Zone.UpgradeTier : Zone.Tier;
    const FEncounterTierRules& Tier = GetTierRules(Enemy.Tier);
    Enemy.Level = Zone.Level;
    Enemy.MaxHealth = FMath::Max(1, ScalePercent(Family.Health, Tier.HealthPercent));
    Enemy.Health = Enemy.MaxHealth;
    Enemy.AttackDamage = ScaleDamage(Family.Damage, Tier.DamagePercent);
    Enemy.AttackRangeCm = Family.AttackRangeCm;
    Enemy.AttackIntervalMs = Family.AttackIntervalMs;
    Enemy.MoveCmPerSecond = Family.MoveCmPerSecond;
    Enemy.LeashRangeCm = Family.LeashRangeCm;
    Enemy.Experience = ScalePercent(Family.Experience, Tier.ExperiencePercent);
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
    if (Player.Kind != ECombatantKind::Player || Player.IsDefeated())
    {
        return;
    }
    if (Player.Health < Player.MaxHealth && AtMs >= Player.NextRegenMs)
    {
        const int64 Ticks = (AtMs - Player.NextRegenMs) / Rules.HealthRegenIntervalMs + 1;
        const int64 PerTick = FMath::Max(1, ScalePercent(Player.MaxHealth, Rules.HealthRegenPercent));
        Player.Health = static_cast<int32>(FMath::Min<int64>(Player.MaxHealth, Player.Health + Ticks * PerTick));
        Player.NextRegenMs += Ticks * Rules.HealthRegenIntervalMs;
    }
    if (Player.Health >= Player.MaxHealth)
    {
        // Ticks never pile up at full health.
        Player.NextRegenMs = AtMs + Rules.HealthRegenIntervalMs;
    }
}

void FCombatEncounter::AdvanceTo(int64 TargetMs)
{
    TargetMs = FMath::Max(TargetMs, NowMs);
    for (;;)
    {
        // Earliest due action; casts resolve before enemy swings at the same time, lower IDs first.
        FCombatant* Next = nullptr;
        int64 NextMs = TargetMs + 1;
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
            if (Combatant.AggroId.IsSet() && Combatant.NextAttackMs < NextMs)
            {
                Next = &Combatant;
                NextMs = Combatant.NextAttackMs;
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
        if (Next->bCasting && Next->CastEndsMs == NextMs)
        {
            Next->bCasting = false;
            ResolveCast(*Next, *Rules.FindAbility(Next->CastAbility), Next->CastTargetId);
        }
        else if (Next->AggroId.IsSet() && Next->NextAttackMs == NextMs)
        {
            ResolveEnemyAttack(*Next);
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
    if (Caster->IsDefeated())
    {
        return ECombatResult::CasterDefeated;
    }
    const FCombatAbility* Ability = Rules.FindAbility(AbilityId);
    if (!Ability)
    {
        return ECombatResult::UnknownAbility;
    }
    if (!CanUseAbility(*Caster, *Ability))
    {
        return ECombatResult::AbilityNotEquipped;
    }
    if (Caster->bCasting)
    {
        return ECombatResult::AlreadyCasting;
    }
    if (NowMs < Caster->GlobalReadyMs)
    {
        return ECombatResult::GlobalCooldown;
    }
    if (NowMs < Caster->AbilityReadyMs.FindRef(AbilityId))
    {
        return ECombatResult::AbilityCooldown;
    }
    if (Caster->Focus < Ability->FocusCost)
    {
        return ECombatResult::NotEnoughFocus;
    }
    // The selection at submission is locked for the whole cast.
    const int32 TargetId = Ability->IsSelfBuff() ? CasterId : Caster->TargetId.Get(0);
    if (!Ability->IsSelfBuff())
    {
        const ECombatResult TargetCheck = CheckTarget(*Caster, TargetId, Ability->RangeCm, true);
        if (TargetCheck != ECombatResult::Accepted)
        {
            return TargetCheck;
        }
    }

    Caster->GlobalReadyMs = NowMs + Rules.GlobalCooldownMs;
    if (Ability->CastMs == 0)
    {
        ResolveCast(*Caster, *Ability, TargetId);
    }
    else
    {
        Caster->bCasting = true;
        Caster->CastAbility = AbilityId;
        Caster->CastTargetId = TargetId;
        Caster->CastEndsMs = NowMs + Ability->CastMs;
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
    if (!Caster->bCasting)
    {
        return ECombatResult::NotCasting;
    }
    Interrupt(*Caster, ECombatResult::CastCancelled);
    return ECombatResult::Accepted;
}

bool FCombatEncounter::SetPotions(const int32 PlayerId, const int32 Count)
{
    FCombatant* Player = FindMutable(PlayerId);
    if (!Player || Player->Kind != ECombatantKind::Player || Count < 0)
    {
        return false;
    }
    Player->Potions = Count;
    return true;
}

void FCombatEncounter::SetEventActive(const FName Event, const bool bActive)
{
    if (bActive)
    {
        ActiveEvents.Add(Event);
    }
    else
    {
        ActiveEvents.Remove(Event);
    }
}

ECombatResult FCombatEncounter::UsePotion(const int32 PlayerId, const int64 AtMs)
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
    if (Player->Potions <= 0)
    {
        return ECombatResult::NoPotion;
    }
    if (NowMs < Player->PotionReadyMs)
    {
        return ECombatResult::PotionCooldown;
    }
    if (Player->Health >= Player->MaxHealth)
    {
        return ECombatResult::HealthFull;
    }
    const int32 Healed = FMath::Min(
        FMath::Max(1, ScalePercent(Player->MaxHealth, Rules.PotionHealPercent)), Player->MaxHealth - Player->Health);
    Player->Health += Healed;
    --Player->Potions;
    Player->PotionReadyMs = NowMs + Rules.PotionCooldownMs;
    SyncHealth(*Player, NowMs);
    Events.Add({ NowMs, ECombatEventType::Healed, PlayerId, PlayerId, FName(TEXT("HealthPotion")), Healed, ECombatResult::Accepted });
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
    if (Drop->OwnerId != PlayerId && NowMs < Drop->FreeMs)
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

int32 FCombatEncounter::GrantKillRewards(const int32 EnemyId, const int32 Life)
{
    FKillRecord* Kill = Kills.FindByPredicate(
        [EnemyId, Life](const FKillRecord& Entry) { return Entry.EnemyId == EnemyId && Entry.Life == Life; });
    if (!Kill || Kill->bRewardsDecided)
    {
        return 0;
    }
    Kill->bRewardsDecided = true;
    // The kill time decides event windows, so a late report cannot change the outcome.
    const int64 UtcMs = StartUtcMs + Kill->TimeMs;
    int32 Granted = 0;
    for (const int32 PlayerId : Kill->Eligible)
    {
        const FString Prefix = FString::Printf(TEXT("%d:%d:%d:"), EnemyId, Life, PlayerId);
        if (Kill->Experience > 0)
        {
            ExperienceGrants.Add({ Prefix + TEXT("Experience"), PlayerId, Kill->Experience });
            ++Granted;
        }
        for (const FLootRow& Row : Content.Loot)
        {
            if (Row.Profile != Kill->LootProfile || Kill->Level < Row.MinLevel || Kill->Level > Row.MaxLevel
                || (!Row.Event.IsNone() && !ActiveEvents.Contains(Row.Event))
                || (Row.EndUtcMs > 0 && (UtcMs < Row.StartUtcMs || UtcMs >= Row.EndUtcMs)))
            {
                continue;
            }
            const FString Key = Prefix + Row.Id.ToString();
            // Seeded by the grant key: a replayed decision rolls the same result.
            FRandomStream Roll(static_cast<int32>(HashCombine(GetTypeHash(Seed), GetTypeHash(Key))));
            if (Roll.RandRange(0, 999) < Row.ChancePermille)
            {
                Drops.Add({ Drops.Num() + 1, Key, PlayerId, Row.Item, Row.Quantity, Kill->PositionCm,
                    Kill->TimeMs + Rules.DropReleaseMs });
                ++Granted;
            }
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
    Combatant->bGone = true;
    Combatant->AggroId.Reset();
}

void FCombatEncounter::ResolveCast(FCombatant& Caster, const FCombatAbility& Ability, const int32 TargetId)
{
    const ECombatResult TargetCheck = Ability.IsSelfBuff()
        ? ECombatResult::Accepted
        : CheckTarget(Caster, TargetId, Ability.RangeCm, true);
    if (TargetCheck != ECombatResult::Accepted)
    {
        Events.Add({ NowMs, ECombatEventType::CastInterrupted, Caster.Id, TargetId, Ability.Id, 0, TargetCheck });
        return;
    }

    // Cost and cooldown apply only to a cast that resolves.
    SyncFocus(Caster, NowMs);
    Caster.Focus -= Ability.FocusCost;
    Caster.AbilityReadyMs.Add(Ability.Id, NowMs + Ability.CooldownMs);
    if (Ability.IsSelfBuff())
    {
        Caster.ActiveBuff = FActiveCombatBuff{ Ability.Id, NowMs + Ability.SelfBuff.DurationMs };
        Events.Add({ NowMs, ECombatEventType::BuffApplied, Caster.Id, Caster.Id, Ability.Id, 0, ECombatResult::Accepted });
        return;
    }

    int32 Damage = Ability.Damage;
    if (!Ability.Element.IsNone())
    {
        Damage = ScaleDamage(Damage, Caster.Armor.SpellDamagePercent);
    }
    else if (const FCombatBuffEffect* Buff = FindActiveBuff(Caster))
    {
        Damage = ScaleDamage(Damage, Buff->WeaponDamagePercent);
    }
    ApplyDamage(Caster, *FindMutable(TargetId), Ability.Id, Damage, Damage);
}

bool FCombatEncounter::CanChase(const FCombatant& Enemy, const FCombatant* Target) const
{
    return Target && !Target->bGone && !Target->IsDefeated()
        && (Enemy.LeashRangeCm <= 0 || WithinRange(Enemy.HomeCm, Target->PositionCm, Enemy.LeashRangeCm));
}

// shortcut: first-hit aggro with the strongest remaining damage dealer as fallback; real threat comes later.
FCombatant* FCombatEncounter::FindNextContributor(const FCombatant& Enemy)
{
    TMap<int32, int64> DamageBySource;
    for (const FContribution& Entry : Contributions)
    {
        if (Entry.EnemyId == Enemy.Id && Entry.Kind == EContributionKind::Damage)
        {
            DamageBySource.FindOrAdd(Entry.SourceId) += Entry.Actual;
        }
    }
    FCombatant* Best = nullptr;
    int64 BestDamage = 0;
    for (const TPair<int32, int64>& Entry : DamageBySource)
    {
        FCombatant* Candidate = FindMutable(Entry.Key);
        if (Entry.Value > 0 && CanChase(Enemy, Candidate) && !Candidate->bHidden
            && (!Best || Entry.Value > BestDamage || (Entry.Value == BestDamage && Candidate->Id < Best->Id)))
        {
            Best = Candidate;
            BestDamage = Entry.Value;
        }
    }
    return Best;
}

void FCombatEncounter::ResolveEnemyAttack(FCombatant& Enemy)
{
    Enemy.NextAttackMs += Enemy.AttackIntervalMs;
    FCombatant* Target = FindMutable(Enemy.AggroId.GetValue());
    if (!CanChase(Enemy, Target))
    {
        Target = FindNextContributor(Enemy);
        if (!Target)
        {
            ResetEnemy(Enemy);
            return;
        }
        Enemy.AggroId = Target->Id;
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
    int32 Damage = ScaleDamage(Enemy.AttackDamage, Target->Armor.IncomingDamagePercent);
    if (const FCombatBuffEffect* Buff = FindActiveBuff(*Target))
    {
        Damage = ScaleDamage(Damage, Buff->IncomingDamagePercent);
    }
    ApplyDamage(Enemy, *Target, NAME_None, Damage, Enemy.AttackDamage);
}

void FCombatEncounter::ApplyDamage(
    FCombatant& Source, FCombatant& Target, const FName AbilityId, const int32 Amount, const int32 Intended)
{
    SyncHealth(Target, NowMs);
    const int32 Dealt = FMath::Min(Amount, Target.Health);
    Target.Health -= Dealt;
    Events.Add({ NowMs, ECombatEventType::Hit, Source.Id, Target.Id, AbilityId, Dealt, ECombatResult::Accepted });
    if (Target.Kind == ECombatantKind::Player)
    {
        Target.NextRegenMs = NowMs + Rules.HealthRegenDelayMs;
    }
    if (Source.Kind == ECombatantKind::Player && Target.Kind == ECombatantKind::Enemy)
    {
        Contributions.Add({ Target.Id, Target.Life, Target.Phase, Source.Id, Target.Id, EContributionKind::Damage,
            Intended, Dealt });
    }
    else if (Source.Kind == ECombatantKind::Enemy && Target.Kind == ECombatantKind::Player)
    {
        Contributions.Add({ Source.Id, Source.Life, Source.Phase, Source.Id, Target.Id, EContributionKind::ThreatTaken,
            Intended, Dealt });
    }

    if (Target.AttackIntervalMs > 0 && !Target.AggroId.IsSet() && !Target.IsDefeated())
    {
        Target.AggroId = Source.Id;
        Target.NextAttackMs = NowMs + Target.AttackIntervalMs;
    }
    if (Target.IsDefeated())
    {
        Events.Add({ NowMs, ECombatEventType::Defeated, Source.Id, Target.Id, AbilityId, 0, ECombatResult::Accepted });
        Target.AggroId.Reset();
        Target.ActiveBuff.Reset();
        if (Target.bCasting)
        {
            Interrupt(Target, ECombatResult::CasterDefeated);
        }
        if (Target.Kind == ECombatantKind::Enemy)
        {
            RecordKill(Target);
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
    Events.Add({ NowMs, ECombatEventType::CastInterrupted, Caster.Id, Caster.CastTargetId, Caster.CastAbility, 0, Reason });
}
}
