#include "ArenaPortrait.h"

#include "Animation/AnimSingleNodeInstance.h"
#include "ArenaStandIns.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UnleashSkin.h"
#if WITH_EDITOR
#include "ShaderCompiler.h"
#endif

namespace
{
constexpr int32 PictureSize = 1024;
// Far from everything the arena shows; its lights reach only a few metres.
const FVector Studio(0.0, 0.0, 100000.0);
// Textures stream in and materials compile after a figure changes clothes, so the picture is taken again until they are
// there, and then never until the next change.
constexpr float TakeAt[] = { 0.1f, 1.0f, 4.0f };
const FName Head(TEXT("head"));
constexpr float Fov = 20.0f;
// Almost from the front, close to the face (owner, 2026-12-23).
constexpr double SideDegrees = 6.0;
// The jade of the unleashing.
const FLinearColor AuraColor(0.12f, 0.9f, 0.55f);

TArray<const UMeshComponent*> PartsOf(const USkeletalMeshComponent& Figure)
{
    TArray<const UMeshComponent*> Found;
    TArray<USceneComponent*> Children;
    Figure.GetChildrenComponents(true, Children);
    for (const USceneComponent* Child : Children)
    {
        const UMeshComponent* Part = Cast<UMeshComponent>(Child);
        if (Part && Part->GetVisibleFlag() && !Part->bHiddenInGame && !Part->ComponentHasTag(RoadsOfJade::UnleashLightTag))
        {
            Found.Add(Part);
        }
    }
    return Found;
}

const UObject* MeshOf(const UMeshComponent& Part)
{
    if (const USkeletalMeshComponent* Skeletal = Cast<USkeletalMeshComponent>(&Part))
    {
        return Skeletal->GetSkeletalMeshAsset();
    }
    const UStaticMeshComponent* Static = Cast<UStaticMeshComponent>(&Part);
    return Static ? Static->GetStaticMesh() : nullptr;
}

void CopyMaterials(const UMeshComponent& From, UMeshComponent& To)
{
    for (int32 Index = 0; Index < From.GetNumMaterials(); ++Index)
    {
        To.SetMaterial(Index, From.GetMaterial(Index));
    }
}

void OnlyInPictures(UPrimitiveComponent& Component)
{
    Component.SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Component.SetVisibleInSceneCaptureOnly(true);
}
}

AArenaPortrait::AArenaPortrait()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    RootComponent->SetWorldLocation(Studio);
    Body = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Body"));
    Body->SetupAttachment(RootComponent);
    Body->bForceMipStreaming = true;
    Body->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    Backdrop = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Backdrop"));
    Backdrop->SetupAttachment(RootComponent);
    Backdrop->SetCastShadow(false);
    Key = CreateDefaultSubobject<UPointLightComponent>(TEXT("Key"));
    Key->SetupAttachment(RootComponent);
    Key->SetIntensityUnits(ELightUnits::Candelas);
    Key->SetIntensity(14.0f);
    Key->SetAttenuationRadius(500.0f);
    Key->SetSourceRadius(30.0f);
    for (const TCHAR* Name : { TEXT("AuraLeft"), TEXT("AuraRight"), TEXT("AuraWall") })
    {
        UPointLightComponent* Light = CreateDefaultSubobject<UPointLightComponent>(Name);
        Light->SetupAttachment(RootComponent);
        Light->SetIntensityUnits(ELightUnits::Candelas);
        // Those at the shoulders do not reach the wall.
        Light->SetAttenuationRadius(80.0f);
        Light->SetLightColor(AuraColor);
        Light->SetVisibility(false);
        Aura.Add(Light);
    }
    Camera = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("Camera"));
    Camera->SetupAttachment(RootComponent);
    Camera->bCaptureEveryFrame = false;
    Camera->bCaptureOnMovement = false;
    Camera->FOVAngle = Fov;
    Camera->CaptureSource = SCS_FinalColorLDR;
    Camera->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
    // One single picture has no earlier ones to smooth its edges with; it is drawn large and shown small instead.
    Camera->ShowFlags.SetTemporalAA(false);
    Camera->ShowFlags.SetMotionBlur(false);
    Camera->ShowFlags.SetLumenGlobalIllumination(false);
    Camera->ShowFlags.SetLumenReflections(false);
    FPostProcessSettings& Look = Camera->PostProcessSettings;
    Look.bOverride_AutoExposureMethod = true;
    Look.AutoExposureMethod = AEM_Manual;
    Look.bOverride_AutoExposureApplyPhysicalCameraExposure = true;
    Look.AutoExposureApplyPhysicalCameraExposure = false;
    Look.bOverride_AutoExposureBias = true;
    Look.AutoExposureBias = 0.0f;
    OnlyInPictures(*Body);
    OnlyInPictures(*Backdrop);
}

void AArenaPortrait::Follow(const USkeletalMeshComponent& Figure, const AActor* FigureOutfit)
{
    TArray<TWeakObjectPtr<const UObject>> Now;
    const auto Note = [&Now](const UMeshComponent& Part)
    {
        Now.Add(MeshOf(Part));
        for (int32 Index = 0; Index < Part.GetNumMaterials(); ++Index)
        {
            Now.Add(Part.GetMaterial(Index));
        }
    };
    // Two outfits can share their meshes and still show or hide the figure differently.
    Now.Add(FigureOutfit ? FigureOutfit->GetClass() : nullptr);
    Note(Figure);
    for (const UMeshComponent* Part : PartsOf(Figure))
    {
        Note(*Part);
    }
    if (Now != Worn)
    {
        Worn = MoveTemp(Now);
        Dress(Figure, FigureOutfit);
    }
}

void AArenaPortrait::Dress(const USkeletalMeshComponent& Figure, const AActor* FigureOutfit)
{
    for (UMeshComponent* Part : Parts)
    {
        Part->DestroyComponent();
    }
    Parts.Reset();
    if (Outfit)
    {
        Outfit->Destroy();
        Outfit = nullptr;
    }
    // The last outfit may have hidden the double.
    Body->SetVisibility(true);
    Taken = 0;
    Retakes = 0;
    Seconds = 0.0f;
    SetActorTickEnabled(false);
    Body->SetSkeletalMesh(Figure.GetSkeletalMeshAsset());
    if (!Figure.GetSkeletalMeshAsset())
    {
        bHasPicture = false;
        return;
    }
    Body->SetRelativeTransform(Figure.GetRelativeTransform());
    CopyMaterials(Figure, *Body);
    // At rest, whatever the figure does at this moment.
    if (UAnimSingleNodeInstance* Moves = Cast<UAnimSingleNodeInstance>(Figure.GetAnimInstance()))
    {
        Body->PlayAnimation(Moves->GetCurrentAsset(), true);
    }
    Outfit = FigureOutfit ? RoadsOfJade::PutOn(FigureOutfit->GetClass(), *Body) : nullptr;
    if (Outfit)
    {
        Outfit->ForEachComponent<UPrimitiveComponent>(false, [](UPrimitiveComponent* Piece)
        {
            Piece->bForceMipStreaming = true;
            OnlyInPictures(*Piece);
        });
    }
    for (const UMeshComponent* Part : PartsOf(Figure))
    {
        if (FigureOutfit && Part->GetOwner() == FigureOutfit)
        {
            continue;
        }
        UMeshComponent* Copy = NewObject<UMeshComponent>(this, Part->GetClass());
        if (USkeletalMeshComponent* Skeletal = Cast<USkeletalMeshComponent>(Copy))
        {
            Skeletal->SetSkeletalMesh(CastChecked<USkeletalMeshComponent>(Part)->GetSkeletalMeshAsset());
            Skeletal->SetLeaderPoseComponent(Body);
        }
        else if (UStaticMeshComponent* Static = Cast<UStaticMeshComponent>(Copy))
        {
            Static->SetStaticMesh(CastChecked<UStaticMeshComponent>(Part)->GetStaticMesh());
        }
        CopyMaterials(*Part, *Copy);
        Copy->bForceMipStreaming = true;
        OnlyInPictures(*Copy);
        // A feather on a hat hangs where the hat hangs.
        const USceneComponent* Hook = Part;
        while (Hook->GetAttachParent() != &Figure)
        {
            Hook = Hook->GetAttachParent();
        }
        const FName Socket = Hook->GetAttachSocketName();
        Copy->SetupAttachment(Body, Socket);
        Copy->SetRelativeTransform(Part->GetComponentTransform().GetRelativeTransform(Figure.GetSocketTransform(Socket)));
        Copy->RegisterComponent();
        Parts.Add(Copy);
    }
    Retakes = UE_ARRAY_COUNT(TakeAt);
    Body->SetComponentTickEnabled(true);
    SetActorTickEnabled(true);
}

void AArenaPortrait::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Seconds += DeltaSeconds;
#if WITH_EDITOR
    // The last picture stays, so it waits for materials that still compile.
    const bool bUnfinished = Retakes == 1 && GShaderCompilingManager && GShaderCompilingManager->IsCompiling();
#else
    constexpr bool bUnfinished = false;
#endif
    if (Retakes > 0 && !bUnfinished && Seconds >= TakeAt[UE_ARRAY_COUNT(TakeAt) - Retakes])
    {
        --Retakes;
        Take();
    }
    if (Retakes == 0)
    {
        SetActorTickEnabled(false);
        // The double stands still until the figure changes again.
        Body->SetComponentTickEnabled(false);
        for (UMeshComponent* Part : Parts)
        {
            Part->SetComponentTickEnabled(false);
        }
        if (Outfit)
        {
            Outfit->SetActorTickEnabled(false);
            Outfit->ForEachComponent<UActorComponent>(false, [](UActorComponent* Piece) { Piece->SetComponentTickEnabled(false); });
        }
    }
}

void AArenaPortrait::Take()
{
    if (!Pictures[0])
    {
        for (TObjectPtr<UTextureRenderTarget2D>& Picture : Pictures)
        {
            Picture = NewObject<UTextureRenderTarget2D>(this);
            Picture->RenderTargetFormat = RTF_RGBA8_SRGB;
            Picture->ClearColor = FLinearColor::Black;
            // The ring in the HUD is smaller than the picture; without its smaller copies the face would flicker.
            Picture->bAutoGenerateMips = true;
            Picture->Filter = TF_Trilinear;
            Picture->InitAutoFormat(PictureSize, PictureSize);
        }
        Backdrop->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane")));
        UMaterialInstanceDynamic* Dark = UMaterialInstanceDynamic::Create(LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")), this);
        Dark->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.02f, 0.045f, 0.035f));
        Backdrop->SetMaterial(0, Dark);
    }
    Body->RefreshBoneTransforms();
    // From the joint of the head to the top of the figure, hair and hat included.
    const FVector Joint = Body->DoesSocketExist(Head) ? Body->GetSocketLocation(Head) : Body->Bounds.Origin + FVector(0.0, 0.0, Body->Bounds.BoxExtent.Z * 0.75);
    double Top = Body->Bounds.GetBox().Max.Z;
    for (const UMeshComponent* Part : Parts)
    {
        Top = Part->GetAttachSocketName() == Head ? FMath::Max(Top, Part->Bounds.GetBox().Max.Z) : Top;
    }
    if (Outfit)
    {
        Outfit->ForEachComponent<UMeshComponent>(false, [&Top](const UMeshComponent* Piece)
        {
            Top = Piece->IsVisible() ? FMath::Max(Top, Piece->Bounds.GetBox().Max.Z) : Top;
        });
    }
    const double Tall = FMath::Clamp(Top - Joint.Z, 5.0, 60.0);
    const FVector Middle = Joint + FVector(0.0, 0.0, 0.26 * Tall);
    const FVector Ahead = FRotator(0.0, SideDegrees, 0.0).Vector();
    // The picture is a little higher than the head: the face, the hair and the edge of the collar.
    const double Far = 0.68 * Tall / FMath::Tan(FMath::DegreesToRadians(0.5 * Fov));
    Camera->SetWorldLocationAndRotation(Middle + Ahead * Far, (-Ahead).Rotation());
    Key->SetWorldLocation(Middle + Ahead * 120.0 + FVector(0.0, 90.0, 70.0));
    Backdrop->SetWorldLocationAndRotation(Middle - Ahead * 120.0, FRotationMatrix::MakeFromZ(Ahead).Rotator());
    Backdrop->SetWorldScale3D(FVector(6.0));
    Camera->ClearShowOnlyComponents();
    Camera->ShowOnlyComponent(Body);
    for (UMeshComponent* Part : Parts)
    {
        Camera->ShowOnlyComponent(Part);
    }
    if (Outfit)
    {
        Camera->ShowOnlyActorComponents(Outfit);
    }
    const FVector Aside = FVector::CrossProduct(FVector::UpVector, Ahead);
    Aura[0]->SetWorldLocation(Middle - Ahead * 32.0 - Aside * 34.0 + FVector(0.0, 0.0, 12.0));
    Aura[1]->SetWorldLocation(Middle - Ahead * 32.0 + Aside * 34.0 + FVector(0.0, 0.0, 12.0));
    Aura[2]->SetWorldLocation(Middle - Ahead * 96.0 + FVector(0.0, 0.0, 4.0));
    Aura[0]->SetIntensity(3.0f);
    Aura[1]->SetIntensity(3.0f);
    Aura[2]->SetIntensity(1.1f);
    // At rest on black, unleashed before a wall that catches the light of the aura.
    for (const bool bUnleashed : { false, true })
    {
        for (UPointLightComponent* Light : Aura)
        {
            Light->SetVisibility(bUnleashed);
        }
        if (bUnleashed)
        {
            Camera->ShowOnlyComponent(Backdrop);
        }
        Camera->TextureTarget = Pictures[bUnleashed];
        Camera->CaptureScene();
    }
    for (UPointLightComponent* Light : Aura)
    {
        Light->SetVisibility(false);
    }
    bHasPicture = true;
    ++Taken;
}
