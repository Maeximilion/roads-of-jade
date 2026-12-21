#include "WalkProbe.h"
#include "CombatRules.h"
#include "Components/CapsuleComponent.h"
#include "Components/DynamicMeshComponent.h"
#include "Dom/JsonObject.h"
#include "DynamicMesh/DynamicMesh3.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HAL/FileManager.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

namespace RoadsOfJade
{
namespace
{
// A route point counts as reached within this distance; one step at walking speed and 60 Hz is about 8 cm.
constexpr double ArriveCm = 20.0;
// The figure steps down without ever being in the air this long; longer is a fall or a slide.
constexpr float AirSeconds = 0.1f;
// The ground is looked for 10 km above and below.
constexpr double TraceCm = 1000000.0;

bool ReadPoint(const TSharedPtr<FJsonValue>& Value, const int32 MinNumbers, FVector& Point)
{
    const TArray<TSharedPtr<FJsonValue>>* Numbers = nullptr;
    if (!Value.IsValid() || !Value->TryGetArray(Numbers) || Numbers->Num() < MinNumbers || Numbers->Num() > 3)
    {
        return false;
    }
    double Parts[3] = { 0.0, 0.0, 0.0 };
    for (int32 Index = 0; Index < Numbers->Num(); ++Index)
    {
        if (!(*Numbers)[Index]->TryGetNumber(Parts[Index]) || !FMath::IsFinite(Parts[Index]))
        {
            return false;
        }
    }
    Point = FVector(Parts[0], Parts[1], Parts[2]);
    return true;
}

double RouteLength(const TArray<FVector>& Points)
{
    double Length = 0.0;
    for (int32 Index = 1; Index < Points.Num(); ++Index)
    {
        Length += FVector::Dist2D(Points[Index - 1], Points[Index]);
    }
    return Length;
}
}

const TCHAR* ToString(const EWalkEnd End)
{
    switch (End)
    {
    case EWalkEnd::Arrived:
        return TEXT("Arrived");
    case EWalkEnd::LeftGround:
        return TEXT("LeftGround");
    default:
        return TEXT("TimedOut");
    }
}

bool ParseWalkPlan(const FString& Json, FWalkPlan& Plan, FString& Error)
{
    Plan = FWalkPlan();
    TSharedPtr<FJsonObject> Root;
    const TArray<TSharedPtr<FJsonValue>>* Vertices = nullptr;
    const TArray<TSharedPtr<FJsonValue>>* Triangles = nullptr;
    const TArray<TSharedPtr<FJsonValue>>* Routes = nullptr;
    if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json), Root) || !Root.IsValid()
        || !Root->TryGetArrayField(TEXT("vertices"), Vertices) || !Root->TryGetArrayField(TEXT("triangles"), Triangles)
        || !Root->TryGetArrayField(TEXT("routes"), Routes))
    {
        Error = TEXT("The plan needs the lists vertices, triangles and routes");
        return false;
    }
    for (const TSharedPtr<FJsonValue>& Value : *Vertices)
    {
        if (!ReadPoint(Value, 3, Plan.Vertices.AddDefaulted_GetRef()))
        {
            Error = FString::Printf(TEXT("Vertex %d is not [x, y, z]"), Plan.Vertices.Num() - 1);
            return false;
        }
    }
    for (const TSharedPtr<FJsonValue>& Value : *Triangles)
    {
        FVector Corners;
        const int32 Index = Plan.Triangles.Num();
        if (!ReadPoint(Value, 3, Corners))
        {
            Error = FString::Printf(TEXT("Triangle %d is not [a, b, c]"), Index);
            return false;
        }
        const auto Known = [&Plan](const double Corner) { return Corner >= 0.0 && Corner < Plan.Vertices.Num() && Corner == FMath::FloorToDouble(Corner); };
        if (!Known(Corners.X) || !Known(Corners.Y) || !Known(Corners.Z) || Corners.X == Corners.Y || Corners.Y == Corners.Z || Corners.X == Corners.Z)
        {
            Error = FString::Printf(TEXT("Triangle %d does not name three different vertices"), Index);
            return false;
        }
        Plan.Triangles.Emplace(static_cast<int32>(Corners.X), static_cast<int32>(Corners.Y), static_cast<int32>(Corners.Z));
    }
    if (Plan.Triangles.IsEmpty())
    {
        Error = TEXT("The plan has no ground");
        return false;
    }
    for (const TSharedPtr<FJsonValue>& Value : *Routes)
    {
        const TSharedPtr<FJsonObject>* Object = nullptr;
        const TArray<TSharedPtr<FJsonValue>>* Points = nullptr;
        FWalkRoute& Route = Plan.Routes.AddDefaulted_GetRef();
        if (!Value.IsValid() || !Value->TryGetObject(Object) || !(*Object)->TryGetStringField(TEXT("id"), Route.Id) || Route.Id.IsEmpty()
            || !(*Object)->TryGetArrayField(TEXT("points"), Points) || Points->Num() < 2)
        {
            Error = FString::Printf(TEXT("Route %d needs an id and at least two points"), Plan.Routes.Num() - 1);
            return false;
        }
        for (const TSharedPtr<FJsonValue>& Point : *Points)
        {
            if (!ReadPoint(Point, 2, Route.Points.AddDefaulted_GetRef()))
            {
                Error = FString::Printf(TEXT("Route %s has a point that is not [x, y]"), *Route.Id);
                return false;
            }
        }
    }
    return true;
}

AActor* SpawnWalkGround(UWorld& World, const FWalkPlan& Plan)
{
    UE::Geometry::FDynamicMesh3 Mesh;
    for (const FIntVector& Triangle : Plan.Triangles)
    {
        // Own corners for every triangle: neighbours meet at a seam as the plan's parts do, and a plan may list
        // its triangles in either winding. The face that counts is the one seen from above.
        const FVector& A = Plan.Vertices[Triangle.X];
        const FVector& B = Plan.Vertices[Triangle.Y];
        const FVector& C = Plan.Vertices[Triangle.Z];
        const bool bSwap = FVector::CrossProduct(B - A, C - A).Z > 0.0;
        const int32 First = Mesh.AppendVertex(A);
        const int32 Second = Mesh.AppendVertex(bSwap ? C : B);
        const int32 Third = Mesh.AppendVertex(bSwap ? B : C);
        Mesh.AppendTriangle(First, Second, Third);
    }
    AActor* Ground = World.SpawnActor<AActor>();
    UDynamicMeshComponent* Surface = NewObject<UDynamicMeshComponent>(Ground, TEXT("Surface"));
    Ground->SetRootComponent(Surface);
    Surface->SetMobility(EComponentMobility::Static);
    Surface->SetCollisionProfileName(TEXT("BlockAll"));
    Surface->SetMesh(MoveTemp(Mesh));
    Surface->RegisterComponent();
    Surface->EnableComplexAsSimpleCollision();
    return Ground;
}
}

using namespace RoadsOfJade;

AWalkProbeWalker::AWalkProbeWalker()
{
    PrimaryActorTick.bCanEverTick = true;
    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->MaxWalkSpeed = GetBaseCombatRules().WalkCmPerSecond;
    // The walk has no controller.
    Movement->bRunPhysicsWithNoController = true;
}

FVector AWalkProbeWalker::GetFeet() const
{
    return GetActorLocation() - FVector(0.0, 0.0, GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
}

bool AWalkProbeWalker::FindGround(const FVector& From, FVector& Ground) const
{
    FHitResult Hit;
    FCollisionQueryParams Query;
    Query.AddIgnoredActor(this);
    if (!GetWorld()->LineTraceSingleByChannel(Hit, From, From - FVector(0.0, 0.0, 2.0 * TraceCm), ECC_WorldStatic, Query))
    {
        return false;
    }
    Ground = Hit.ImpactPoint;
    return true;
}

bool AWalkProbeWalker::PlaceAt(const FVector& PointCm)
{
    if (!FindGround(FVector(PointCm.X, PointCm.Y, TraceCm), Grounded))
    {
        return false;
    }
    GetCharacterMovement()->StopMovementImmediately();
    SetActorLocation(Grounded + FVector(0.0, 0.0, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 2.0));
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    return true;
}

void AWalkProbeWalker::StartRoute(const TArray<FVector>& Points)
{
    Route = Points;
    Result = FWalkResult();
    Result.RouteCm = RouteLength(Route);
    Next = 1;
    InAir = 0.0f;
    if (Route.Num() < 2 || !PlaceAt(Route[0]))
    {
        Result.End = EWalkEnd::LeftGround;
        Result.StoppedCm = Route.IsEmpty() ? FVector::ZeroVector : Route[0];
        return;
    }
    Last = GetFeet();
    SetActorRotation((Route[1] - Route[0]).GetSafeNormal2D().Rotation());
    bWalking = true;
}

void AWalkProbeWalker::Finish(const EWalkEnd End, const FVector& Where)
{
    Result.End = End;
    Result.StoppedCm = Where;
    bWalking = false;
    GetCharacterMovement()->StopMovementImmediately();
}

void AWalkProbeWalker::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bWalking)
    {
        return;
    }
    const FVector Here = GetFeet();
    Result.Seconds += DeltaSeconds;
    Result.WalkedCm += FVector::Dist2D(Here, Last);
    Last = Here;
    // The engine's character hangs over an edge and slides down drops it could never climb while it still counts
    // as walking, so its own state is not enough: the ground straight below it must exist and may not lie more than
    // a step below the last ground it walked on. On a slope too steep to walk that ground falls away slowly under
    // a figure in the air, so being in the air ends the walk as well.
    FVector Below;
    InAir = GetCharacterMovement()->IsMovingOnGround() ? 0.0f : InAir + DeltaSeconds;
    if (!FindGround(GetActorLocation(), Below) || Grounded.Z - Below.Z > GetCharacterMovement()->MaxStepHeight || InAir > AirSeconds)
    {
        Finish(EWalkEnd::LeftGround, Grounded);
        return;
    }
    if (InAir == 0.0f)
    {
        Grounded = Below;
    }
    // A point counts only for a figure that stands on the ground there.
    if (InAir == 0.0f && FVector::Dist2D(Here, Route[Next]) < ArriveCm && ++Next == Route.Num())
    {
        Finish(EWalkEnd::Arrived, Here);
        return;
    }
    if (Result.Seconds > 2.0 * Result.RouteCm / GetCharacterMovement()->MaxWalkSpeed + 5.0)
    {
        Finish(EWalkEnd::TimedOut, Here);
        return;
    }
    AddMovementInput((Route[Next] - Here).GetSafeNormal2D());
}

AWalkProbeMode::AWalkProbeMode()
{
    PrimaryActorTick.bCanEverTick = true;
    // Nobody plays here; a pawn at the origin would only fall.
    DefaultPawnClass = nullptr;
    bStartPlayersAsSpectators = true;
}

void AWalkProbeMode::Quit(const FString& Reason)
{
    if (!Reason.IsEmpty())
    {
        // A run without a valid report ends with exit code 1, so a caller need not trust a file that lies there.
        // Only a forced exit carries a code on Windows; it flushes the log first, and nothing else is unsaved here.
        UE_LOG(LogTemp, Error, TEXT("Walk probe: %s"), *Reason);
        FPlatformMisc::RequestExitWithStatus(true, 1);
        return;
    }
    UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}

void AWalkProbeMode::StartPlay()
{
    Super::StartPlay();
    FString PlanFile;
    FString Json;
    FString Error;
    // Two different files: the report of an earlier run is removed below, and that must never be the plan.
    if (!FParse::Value(FCommandLine::Get(), TEXT("RojWalkReport="), ReportFile) || !FParse::Value(FCommandLine::Get(), TEXT("RojWalkPlan="), PlanFile)
        || FPaths::IsSamePath(PlanFile, ReportFile))
    {
        Quit(TEXT("-RojWalkPlan=<file> must name the plan and -RojWalkReport=<file> another file for the report"));
        return;
    }
    // A report of an earlier run must not pass for this one.
    IFileManager::Get().Delete(*ReportFile);
    if (IFileManager::Get().FileExists(*ReportFile))
    {
        Quit(TEXT("The report of an earlier run could not be removed"));
        return;
    }
    if (!FFileHelper::LoadFileToString(Json, *PlanFile))
    {
        Quit(TEXT("The plan cannot be read"));
        return;
    }
    if (!ParseWalkPlan(Json, Plan, Error) || Plan.Routes.IsEmpty())
    {
        Quit(Error.IsEmpty() ? TEXT("The plan has no route") : Error);
        return;
    }
    SpawnWalkGround(*GetWorld(), Plan);
    Walker = GetWorld()->SpawnActor<AWalkProbeWalker>();
    Walker->StartRoute(Plan.Routes[0].Points);
}

void AWalkProbeMode::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!Walker || Walker->IsWalking())
    {
        return;
    }
    Results.Add(Walker->GetResult());
    if (Results.Num() < Plan.Routes.Num())
    {
        Walker->StartRoute(Plan.Routes[Results.Num()].Points);
        return;
    }
    TArray<TSharedPtr<FJsonValue>> Rows;
    for (int32 Index = 0; Index < Results.Num(); ++Index)
    {
        const FWalkResult& Result = Results[Index];
        const TSharedRef<FJsonObject> Row = MakeShared<FJsonObject>();
        Row->SetStringField(TEXT("id"), Plan.Routes[Index].Id);
        Row->SetStringField(TEXT("end"), ToString(Result.End));
        Row->SetArrayField(TEXT("stoppedCm"), { MakeShared<FJsonValueNumber>(Result.StoppedCm.X),
            MakeShared<FJsonValueNumber>(Result.StoppedCm.Y), MakeShared<FJsonValueNumber>(Result.StoppedCm.Z) });
        Row->SetNumberField(TEXT("seconds"), Result.Seconds);
        Row->SetNumberField(TEXT("walkedCm"), Result.WalkedCm);
        Row->SetNumberField(TEXT("routeCm"), Result.RouteCm);
        Rows.Add(MakeShared<FJsonValueObject>(Row));
    }
    const TSharedRef<FJsonObject> Report = MakeShared<FJsonObject>();
    Report->SetNumberField(TEXT("walkCmPerSecond"), Walker->GetCharacterMovement()->MaxWalkSpeed);
    Report->SetNumberField(TEXT("capsuleRadiusCm"), Walker->GetCapsuleComponent()->GetScaledCapsuleRadius());
    Report->SetNumberField(TEXT("triangles"), Plan.Triangles.Num());
    Report->SetArrayField(TEXT("routes"), Rows);
    FString Text;
    FJsonSerializer::Serialize(Report, TJsonWriterFactory<>::Create(&Text));
    Walker = nullptr;
    Quit(FFileHelper::SaveStringToFile(Text, *ReportFile) ? FString() : TEXT("The report could not be written"));
}
