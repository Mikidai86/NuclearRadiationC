#include "RadiationCriticalObject.h"

#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "RadiationEmitterComponent.h"
#include "RadiationSimulationSubsystem.h"
#include "UObject/ConstructorHelpers.h"

ARadiationCriticalObject::ARadiationCriticalObject()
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

	Emitter = CreateDefaultSubobject<URadiationEmitterComponent>(TEXT("Emitter"));
	Emitter->bAutoStartEmitting = false;
	Emitter->bActive = false;
	Emitter->Mode = ERadiationFlowMode::Omni;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		VisualMesh->SetStaticMesh(CylinderMesh.Object);
	}
}

void ARadiationCriticalObject::BeginPlay()
{
	Super::BeginPlay();
	BaseShapeExtent = ShapeExtent;
	BaseMeshScale = VisualMesh ? VisualMesh->GetRelativeScale3D() : FVector::OneVector;
	BaseShapeExtent.X = FMath::Max(BaseShapeExtent.X, KINDA_SMALL_NUMBER);
	BaseShapeExtent.Y = FMath::Max(BaseShapeExtent.Y, KINDA_SMALL_NUMBER);
	BaseShapeExtent.Z = FMath::Max(BaseShapeExtent.Z, KINDA_SMALL_NUMBER);
	ScaleMultiplier = FVector::OneVector;
	SensorId = GetUniqueID();
	if (Emitter)
	{
		Emitter->SourceId = SensorId;
		Emitter->DeactivateEmitter();
	}
	bCritical = false;
	RegisterWithCore();
}

void ARadiationCriticalObject::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnregisterFromCore();
	Super::EndPlay(EndPlayReason);
}

void ARadiationCriticalObject::RegisterWithCore()
{
	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld()) { return; }
	if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
	{
		Sim->RegisterZone(TScriptInterface<IRadiationZoneInterface>(this));
	}
}

void ARadiationCriticalObject::UnregisterFromCore()
{
	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld()) { return; }
	if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
	{
		Sim->UnregisterZone(TScriptInterface<IRadiationZoneInterface>(this));
	}
}

void ARadiationCriticalObject::GetZoneShapes(TArray<FRadiationShape>& OutShapes) const
{
	FRadiationShape S;
	S.Type = ShapeType;
	S.WorldTransform = GetActorTransform();
	S.Extent = ShapeExtent;
	OutShapes.Add(S);
}

void ARadiationCriticalObject::OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact)
{
	if (Particle.SourceId == SensorId)
	{
		return;
	}
	const float Area = PI * ShapeExtent.X * ShapeExtent.X;
	if (Area <= KINDA_SMALL_NUMBER)
	{
		return;
	}
	const float Speed = FMath::Max(Particle.Velocity.Size(), KINDA_SMALL_NUMBER);
	const float Absorption = FMath::Clamp(ReferenceSpeed / Speed, 1.0f, AbsorptionCap);
	AccumulatedDose += Particle.Weight * Absorption / Area;

	if (!bCritical && AccumulatedDose >= CriticalDose)
	{
		bCritical = true;
		if (Emitter)
		{
			Emitter->ActivateEmitter();
		}
		OnCriticalReached.Broadcast();
	}
}

void ARadiationCriticalObject::OnSimulationRestart()
{
	ResetObject();
}

void ARadiationCriticalObject::ResetObject()
{
	AccumulatedDose = 0.0f;
	bCritical = false;
	if (Emitter)
	{
		Emitter->DeactivateEmitter();
	}
}

void ARadiationCriticalObject::SetZoneScaleMultiplier(FVector Multiplier)
{
	ScaleMultiplier = Multiplier;
	ShapeExtent = BaseShapeExtent * Multiplier;
	if (VisualMesh)
	{
		VisualMesh->SetRelativeScale3D(BaseMeshScale * Multiplier);
	}
}

void ARadiationCriticalObject::AttachVisualMeshTo(USceneComponent* Parent, FName SocketName)
{
	if (VisualMesh && Parent)
	{
		VisualMesh->AttachToComponent(Parent, FAttachmentTransformRules::KeepWorldTransform, SocketName);
	}
}

USceneComponent* ARadiationCriticalObject::FindComponentByName(FName Name) const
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
