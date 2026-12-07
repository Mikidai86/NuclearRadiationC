#include "RadiationDosimeter.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "RadiationSimulationSubsystem.h"
#include "UObject/ConstructorHelpers.h"

ARadiationDosimeter::ARadiationDosimeter()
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

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		VisualMesh->SetStaticMesh(SphereMesh.Object);
	}
}

void ARadiationDosimeter::BeginPlay()
{
	Super::BeginPlay();
	SensorId = GetUniqueID();
	RegisterWithCore();
}

void ARadiationDosimeter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnregisterFromCore();
	Super::EndPlay(EndPlayReason);
}

void ARadiationDosimeter::RegisterWithCore()
{
	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld()) { return; }
	if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
	{
		Sim->RegisterZone(TScriptInterface<IRadiationZoneInterface>(this));
	}
}

void ARadiationDosimeter::UnregisterFromCore()
{
	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld()) { return; }
	if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
	{
		Sim->UnregisterZone(TScriptInterface<IRadiationZoneInterface>(this));
	}
}

void ARadiationDosimeter::GetZoneShapes(TArray<FRadiationShape>& OutShapes) const
{
	FRadiationShape S;
	S.Type = ERadiationShapeType::Sphere;
	S.WorldTransform = GetActorTransform();
	S.Extent = FVector(Radius, Radius, Radius);
	OutShapes.Add(S);
}

void ARadiationDosimeter::OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact)
{
	if (Particle.SourceId == SensorId)
	{
		return;
	}
	const float Area = PI * Radius * Radius;
	if (Area > KINDA_SMALL_NUMBER)
	{
		AccumulatedDose += Particle.Weight / Area;
	}
}

void ARadiationDosimeter::OnSimulationRestart()
{
	AccumulatedDose = 0.0f;
}

void ARadiationDosimeter::ResetDose()
{
	AccumulatedDose = 0.0f;
}
