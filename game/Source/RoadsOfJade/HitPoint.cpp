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
// Always on the surface, a few centimetres beside the nearest point at most, and cheap enough for the blows of a crowd.
constexpr uint32 MostPoints = 600;

const UMeshComponent* FindMesh(const USceneComponent& Body)
{
    const auto HasMesh = [](const USceneComponent* Part) -> const UMeshComponent*
    {
        const UStaticMeshComponent* Still = Cast<UStaticMeshComponent>(Part);
        const USkinnedMeshComponent* Boned = Cast<USkinnedMeshComponent>(Part);
        return Still && Still->GetStaticMesh() ? static_cast<const UMeshComponent*>(Still) : Boned && Boned->GetSkinnedAsset() ? Boned : nullptr;
    };
    const UMeshComponent* Mesh = HasMesh(&Body);
    for (int32 Index = 0; !Mesh && Index < Body.GetNumChildrenComponents(); ++Index)
    {
        Mesh = HasMesh(Body.GetChildComponent(Index));
    }
    return Mesh;
}

// Calls Visit with points of the surface in the world, as posed now.
void VisitSurface(const UMeshComponent& Mesh, const TFunctionRef<void(const FVector&)> Visit)
{
    const FTransform& Place = Mesh.GetComponentTransform();
    if (const UStaticMeshComponent* Still = Cast<UStaticMeshComponent>(&Mesh))
    {
        const FStaticMeshRenderData* Data = Still->GetStaticMesh()->GetRenderData();
        if (!Data || Data->LODResources.IsEmpty())
        {
            return;
        }
        const FPositionVertexBuffer& Points = Data->LODResources.Last().VertexBuffers.PositionVertexBuffer;
        const uint32 Count = Points.GetVertexData() ? Points.GetNumVertices() : 0;
        for (uint32 Index = 0; Count >= FewestPoints && Index < Count; Index += 1 + Count / MostPoints)
        {
            Visit(Place.TransformPosition(FVector(Points.VertexPosition(Index))));
        }
        return;
    }
    // The engine reads the pose through a component it could change, but does not.
    USkinnedMeshComponent* Boned = const_cast<USkinnedMeshComponent*>(CastChecked<USkinnedMeshComponent>(&Mesh));
    const FSkeletalMeshRenderData* Data = Boned->GetSkeletalMeshRenderData();
    if (!Data || Data->LODRenderData.IsEmpty())
    {
        return;
    }
    const int32 Lod = Data->LODRenderData.Num() - 1;
    const FSkeletalMeshLODRenderData& Shape = Data->LODRenderData[Lod];
    FSkinWeightVertexBuffer* Weights = Boned->GetSkinWeightBuffer(Lod);
    const uint32 Count = Weights && Shape.StaticVertexBuffers.PositionVertexBuffer.GetVertexData() ? Shape.GetNumVertices() : 0;
    if (Count < FewestPoints)
    {
        return;
    }
    TArray<FMatrix44f> Pose;
    Boned->GetCurrentRefToLocalMatrices(Pose, Lod);
    for (uint32 Index = 0; Index < Count; Index += 1 + Count / MostPoints)
    {
        Visit(Place.TransformPosition(FVector(USkinnedMeshComponent::GetSkinnedVertexPosition(Boned, Index, Shape, *Weights, Pose))));
    }
}
}

TOptional<FVector> RoadsOfJade::FindHitPoint(const USceneComponent* Body, const FVector Attacker, const TOptional<FBladeLine>& Blade)
{
    const UMeshComponent* Mesh = Body ? FindMesh(*Body) : nullptr;
    if (!Mesh)
    {
        return {};
    }
    const FBox Box = Mesh->Bounds.GetBox();
    const FVector Middle = Box.GetCenter();
    const FVector Front = (Attacker - Middle).GetSafeNormal2D(UE_SMALL_NUMBER, FVector::ForwardVector);
    const double Height = Blade ? FMath::Clamp(0.5 * (Blade->From.Z + Blade->Tip.Z), Box.Min.Z, Box.Max.Z) : Middle.Z;
    // In front of the body, so that the nearest point is one the attacker sees.
    const FVector Before = FVector(Middle.X, Middle.Y, Height) + Front * 2.0 * Box.GetExtent().Size2D();
    const FBladeLine Line = Blade.Get({ Before, Before });
    TOptional<FVector> Nearest;
    double Least = TNumericLimits<double>::Max();
    VisitSurface(*Mesh, [&](const FVector& Point)
    {
        if (const double Distance = FMath::PointDistToSegmentSquared(Point, Line.From, Line.Tip); Distance < Least)
        {
            Least = Distance;
            Nearest = Point;
        }
    });
    return Nearest ? Nearest : Box.GetClosestPointTo(Before);
}
