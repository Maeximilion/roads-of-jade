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
}

const FCombatAbility* FCombatRules::FindAbility(const FName Id) const
{
    return Abilities.FindByPredicate([Id](const FCombatAbility& Ability) { return Ability.Id == Id; });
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
    Player.Health = Rules.PlayerMaxHealth;
    Player.Origin = Profile.GetOrigin();
    ApplyProfile(Player, Profile);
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
    Other.Health = FMath::Max(1, Setup.MaxHealth);
    if (Other.Kind == ECombatantKind::Enemy && Setup.AttackIntervalMs > 0 && Setup.AttackDamage > 0)
    {
        Other.AttackDamage = Setup.AttackDamage;
        Other.AttackRangeCm = Setup.AttackRangeCm;
        Other.AttackIntervalMs = Setup.AttackIntervalMs;
    }
    return Other.Id;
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
        else
        {
            ResolveEnemyAttack(*Next);
        }
    }

    NowMs = TargetMs;
    for (FCombatant& Combatant : Combatants)
    {
        if (Combatant.Kind == ECombatantKind::Player)
        {
            SyncFocus(Combatant, NowMs);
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
    ApplyDamage(Caster, *FindMutable(TargetId), Ability.Id, Damage);
}

void FCombatEncounter::ResolveEnemyAttack(FCombatant& Enemy)
{
    Enemy.NextAttackMs += Enemy.AttackIntervalMs;
    FCombatant* Target = FindMutable(Enemy.AggroId.GetValue());
    if (!Target || Target->bGone || Target->IsDefeated())
    {
        Enemy.AggroId.Reset();
        return;
    }
    if (Target->bHidden || !WithinRange(Enemy.PositionCm, Target->PositionCm, Enemy.AttackRangeCm))
    {
        return;
    }
    int32 Damage = ScaleDamage(Enemy.AttackDamage, Target->Armor.IncomingDamagePercent);
    if (const FCombatBuffEffect* Buff = FindActiveBuff(*Target))
    {
        Damage = ScaleDamage(Damage, Buff->IncomingDamagePercent);
    }
    ApplyDamage(Enemy, *Target, NAME_None, Damage);
}

void FCombatEncounter::ApplyDamage(FCombatant& Source, FCombatant& Target, const FName AbilityId, const int32 Amount)
{
    const int32 Dealt = FMath::Min(Amount, Target.Health);
    Target.Health -= Dealt;
    Events.Add({ NowMs, ECombatEventType::Hit, Source.Id, Target.Id, AbilityId, Dealt, ECombatResult::Accepted });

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
    }
}

void FCombatEncounter::Interrupt(FCombatant& Caster, const ECombatResult Reason)
{
    Caster.bCasting = false;
    Events.Add({ NowMs, ECombatEventType::CastInterrupted, Caster.Id, Caster.CastTargetId, Caster.CastAbility, 0, Reason });
}
}
