#pragma once

#include "CoreMinimal.h"

class USceneComponent;

namespace RoadsOfJade
{
// The part of a blade that cuts, in the world.
struct FBladeLine
{
    FVector From = FVector::ZeroVector;
    FVector Tip = FVector::ZeroVector;
};

// Where a blow meets the body, for show only: the point of its surface nearest to the blade, or without a blade, for a
// spell or a bite, the side that faces the attacker at half height. Body is a mesh or carries some, of which
// the visible ones count; meshes whose points cannot be read, or that have only a few, count as their box. Unset without
// a mesh.
TOptional<FVector> FindHitPoint(const USceneComponent* Body, FVector Attacker, const TOptional<FBladeLine>& Blade);
}
