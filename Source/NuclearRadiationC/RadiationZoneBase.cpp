#include "RadiationZoneBase.h"

#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "RadiationSimulationSubsystem.h"
#include "UObject/ConstructorHelpers.h"

ARadiationZoneBase::ARadiationZoneBase()
{
	PrimaryActorTick.bCanEverTick = true;
	Tags.Add(FName("Selectable"));

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
	VisualMesh->SetupAttachment(Root);
	VisualMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	VisualMesh->SetCollisionObjectType(ECC_WorldDynamic);
	VisualMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	VisualMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	VisualMesh->SetCastShadow(true);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		VisualMesh->SetStaticMesh(CubeMesh.Object);
	}
}

void ARadiationZoneBase::BeginPlay()
{
	Super::BeginPlay();
	BaseShapeExtent = ShapeExtent;
	BaseMeshScale = VisualMesh ? VisualMesh->GetRelativeScale3D() : FVector::OneVector;
	BaseShapeExtent.X = FMath::Max(BaseShapeExtent.X, KINDA_SMALL_NUMBER);
	BaseShapeExtent.Y = FMath::Max(BaseShapeExtent.Y, KINDA_SMALL_NUMBER);
	BaseShapeExtent.Z = FMath::Max(BaseShapeExtent.Z, KINDA_SMALL_NUMBER);
	ScaleMultiplier = FVector::OneVector;
	RegisterWithCore();
}

void ARadiationZoneBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnregisterFromCore();
	Super::EndPlay(EndPlayReason);
}

void ARadiationZoneBase::RegisterWithCore()
{
	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return;
	}
	if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
	{
		Sim->RegisterZone(TScriptInterface<IRadiationZoneInterface>(this));
	}
}

void ARadiationZoneBase::UnregisterFromCore()
{
	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return;
	}
	if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
	{
		Sim->UnregisterZone(TScriptInterface<IRadiationZoneInterface>(this));
	}
}

void ARadiationZoneBase::GetZoneShapes(TArray<FRadiationShape>& OutShapes) const
{
	const FTransform ActorT = GetActorTransform();

	FRadiationShape Primary;
	Primary.Type = ShapeType;
	Primary.WorldTransform = ActorT;
	Primary.Extent = ShapeExtent;
	if (!ShapeOffset.IsNearlyZero())
	{
		Primary.WorldTransform.SetLocation(ActorT.GetLocation() + GetActorRotation().RotateVector(ShapeOffset));
	}
	OutShapes.Add(Primary);

	for (const FRadiationShapeElement& Elem : ExtraShapes)
	{
		FRadiationShape S;
		S.Type = Elem.Type;
		S.Extent = Elem.Extent;
		S.WorldTransform = Elem.RelativeTransform * ActorT;
		OutShapes.Add(S);
	}
}

FVector ARadiationZoneBase::GetZoneCenter() const
{
	return GetActorLocation() + GetActorRotation().RotateVector(ShapeOffset);
}

void ARadiationZoneBase::SetZoneExtent(FVector NewExtent)
{
	ShapeExtent = NewExtent;
	if (VisualMesh && VisualMesh->GetStaticMesh())
	{
		FVector Base = VisualMesh->GetStaticMesh()->GetBounds().BoxExtent.GetAbs();
		Base.X = FMath::Max(Base.X, 1.0f);
		Base.Y = FMath::Max(Base.Y, 1.0f);
		Base.Z = FMath::Max(Base.Z, 1.0f);
		VisualMesh->SetRelativeScale3D(NewExtent / Base);
	}
}

void ARadiationZoneBase::SetZoneScaleMultiplier(FVector Multiplier)
{
	ScaleMultiplier = Multiplier;
	ShapeExtent = BaseShapeExtent * Multiplier;
	if (VisualMesh)
	{
		VisualMesh->SetRelativeScale3D(BaseMeshScale * Multiplier);
	}
}

void ARadiationZoneBase::AttachVisualMeshTo(USceneComponent* Parent, FName SocketName)
{
	if (VisualMesh && Parent)
	{
		VisualMesh->AttachToComponent(Parent, FAttachmentTransformRules::KeepWorldTransform, SocketName);
	}
}

USceneComponent* ARadiationZoneBase::FindComponentByName(FName Name) const
{
	TArray<USceneComponent*> Comps;
	GetComponents<USceneComponent>(Comps);
	for (USceneComponent* C : Comps)
	{
		if (C && C->GetFName() == Name)
		{
			return C;
		}
	}
	return nullptr;
}
