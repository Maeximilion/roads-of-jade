#include "HitPoint.h"

#include "Components/SkinnedMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkinnedAsset.h"
#include "Engine/StaticMesh.h"
#include "Rendering/SkeletalMeshRenderData.h"
#include "StaticMeshResources.h"

namespace
{
// Below that the points are only the corners of a primitive.
constexpr uint32 FewestPoints = 500;
// Always on the surface, a few centimetres farther from the blade than the nearest point, and cheap enough for a crowd.
constexpr uint32 MostPoints = 1200;

// The meshes of what stands there. The root of an actor stands for the whole of it, and so does a body that is no mesh; a
// mesh inside an actor is the body alone, because a player's model carries the weapon. What is hidden counts only when
// nothing is seen, as for an opponent that has just fallen.
TArray<const UMeshComponent*> FindMeshes(const USceneComponent& Body)
{
    TArray<USceneComponent*> Parts;
    Body.GetChildrenComponents(true, Parts);
    TArray<const UMeshComponent*> Meshes;
    const auto Take = [&](const USceneComponent* Part)
    {
        const UStaticMeshComponent* Still = Cast<UStaticMeshComponent>(Part);
        const USkinnedMeshComponent* Boned = Cast<USkinnedMeshComponent>(Part);
        if (Part->GetOwner() == Body.GetOwner() && ((Still && Still->GetStaticMesh()) || (Boned && Boned->GetSkinnedAsset())))
        {
            Meshes.Add(CastChecked<UMeshComponent>(Part));
        }
    };
    Take(&Body);
    if (Meshes.IsEmpty() || Body.GetOwner()->GetRootComponent() == &Body)
    {
        for (const USceneComponent* Part : Parts)
        {
            Take(Part);
        }
    }
    const TArray<const UMeshComponent*> Seen = Meshes.FilterByPredicate([](const UMeshComponent* Mesh) { return Mesh->IsVisible(); });
    return Seen.IsEmpty() ? Meshes : Seen;
}

// A packaged game frees points once the graphics card has them, unless the mesh is set to keep them. The pointer to them
// stays as it was, so only this tells whether they may be read.
bool AreKept(const bool bCpuAccess)
{
    return bCpuAccess || !FPlatformProperties::RequiresCookedData();
}

// Calls Visit with about that many points of the surface in the world, as posed now; false when it has too few to read.
bool VisitSurface(const UMeshComponent& Mesh, const uint32 Most, const TFunctionRef<void(const FVector&)> Visit)
{
    const FTransform& Place = Mesh.GetComponentTransform();
    if (const UStaticMeshComponent* Still = Cast<UStaticMeshComponent>(&Mesh))
    {
        const FStaticMeshRenderData* Data = Still->GetStaticMesh()->GetRenderData();
        if (!Data || Data->LODResources.IsEmpty())
        {
            return false;
        }
        int32 Lod = Data->LODResources.Num() - 1;
        while (Lod > 0 && Data->LODResources[Lod].GetNumVertices() < static_cast<int32>(FewestPoints))
        {
            --Lod;
        }
        const FPositionVertexBuffer& Points = Data->LODResources[Lod].VertexBuffers.PositionVertexBuffer;
        const uint32 Count = Points.GetVertexData() && AreKept(Points.GetAllowCPUAccess()) ? Points.GetNumVertices() : 0;
        for (uint32 Index = 0; Count >= FewestPoints && Index < Count; Index += 1 + Count / Most)
        {
            Visit(Place.TransformPosition(FVector(Points.VertexPosition(Index))));
        }
        return Count >= FewestPoints;
    }
    // The engine reads the pose through a component it could change, but does not.
    USkinnedMeshComponent* Boned = const_cast<USkinnedMeshComponent*>(CastChecked<USkinnedMeshComponent>(&Mesh));
    const FSkeletalMeshRenderData* Data = Boned->GetSkeletalMeshRenderData();
    if (!Data || Data->LODRenderData.IsEmpty())
    {
        return false;
    }
    int32 Lod = Data->LODRenderData.Num() - 1;
    while (Lod > 0 && Data->LODRenderData[Lod].GetNumVertices() < FewestPoints)
    {
        --Lod;
    }
    const FSkeletalMeshLODRenderData& Shape = Data->LODRenderData[Lod];
    FSkinWeightVertexBuffer* Weights = Boned->GetSkinWeightBuffer(Lod);
    const FPositionVertexBuffer& Points = Shape.StaticVertexBuffers.PositionVertexBuffer;
    const bool bReadable = Points.GetVertexData() && Weights && AreKept(Points.GetAllowCPUAccess() && Weights->GetNeedsCPUAccess());
    const uint32 Count = bReadable ? Shape.GetNumVertices() : 0;
    if (Count < FewestPoints)
    {
        return false;
    }
    TArray<FMatrix44f> Pose;
    Boned->GetCurrentRefToLocalMatrices(Pose, Lod);
    for (uint32 Index = 0; Index < Count; Index += 1 + Count / Most)
    {
        Visit(Place.TransformPosition(FVector(USkinnedMeshComponent::GetSkinnedVertexPosition(Boned, Index, Shape, *Weights, Pose))));
    }
    return true;
}
}

TOptional<FVector> RoadsOfJade::FindHitPoint(const USceneComponent* Body, const FVector Attacker, const TOptional<FBladeLine>& Blade)
{
    const TArray<const UMeshComponent*> Meshes = Body ? FindMeshes(*Body) : TArray<const UMeshComponent*>();
    if (Meshes.IsEmpty())
    {
        return {};
    }
    FBox Box(ForceInit);
    for (const UMeshComponent* Mesh : Meshes)
    {
        Box += Mesh->Bounds.GetBox();
    }
    const FVector Middle = Box.GetCenter();
    const FVector Front = (Attacker - Middle).GetSafeNormal2D(UE_SMALL_NUMBER, FVector::ForwardVector);
    const double Height = Blade ? FMath::Clamp(0.5 * (Blade->From.Z + Blade->Tip.Z), Box.Min.Z, Box.Max.Z) : Middle.Z;
    // In front of the body, so that the nearest point is one the attacker sees.
    const FVector Before = FVector(Middle.X, Middle.Y, Height) + Front * 2.0 * Box.GetExtent().Size2D();
    const FBladeLine Line = Blade.Get({ Before, Before });
    FVector Nearest = Middle;
    double Least = TNumericLimits<double>::Max();
    const auto Take = [&](const FVector& Point)
    {
        if (const double Distance = FMath::PointDistToSegmentSquared(Point, Line.From, Line.Tip); Distance < Least)
        {
            Least = Distance;
            Nearest = Point;
        }
    };
    for (const UMeshComponent* Mesh : Meshes)
    {
        if (!VisitSurface(*Mesh, FMath::Max<uint32>(MostPoints / Meshes.Num(), 1), Take))
        {
            // Its box instead, on the attacker's side where the blade is inside.
            const FBox Part = Mesh->Bounds.GetBox();
            FVector At = FMath::ClosestPointOnSegment(Part.GetCenter(), Line.From, Line.Tip);
            At.Z = Height;
            Take(Part.GetClosestPointTo(Part.IsInsideXY(At) ? At + Front * Part.GetSize().Size() : At));
        }
    }
    return Nearest;
}
