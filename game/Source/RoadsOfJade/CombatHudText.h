#pragma once

#include "CombatRules.h"
#include "Internationalization/Text.h"

// Words of the combat HUD for the server's IDs and results, through Unreal localization.
namespace CombatHudText
{
FText NameOf(FName Id);
// The word a slot shows until there are icons.
FText ShortOf(FName Id);
FText TierName(RoadsOfJade::EEncounterTier Tier);
FText EmptySlot();
// The reason of a refused command, with the seconds left where a lock blocks it.
FText Refusal(RoadsOfJade::ECombatResult Reason, FName Content, const RoadsOfJade::FCombatant* Player, int64 NowMs);
int32 SecondsLeft(int64 UntilMs, int64 NowMs);
}
