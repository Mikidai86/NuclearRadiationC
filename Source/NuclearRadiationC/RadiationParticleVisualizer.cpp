#include "RadiationParticleVisualizer.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/World.h"
#include "HAL/PlatformTime.h"
#include "RadiationSettings.h"
#include "RadiationSimulationSubsystem.h"
#include "RHI.h"

ARadiationParticleVisualizer::ARadiationParticleVisualizer()
{
	PrimaryActorTick.bCanEverTick = true;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	InstancedMesh = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("InstancedMesh"));
	InstancedMesh->SetupAttachment(Root);
}

void ARadiationParticleVisualizer::BeginPlay()
{
	Super::BeginPlay();

	URadiationSimulationSubsystem* Sim = GetWorld() ? GetWorld()->GetSubsystem<URadiationSimulationSubsystem>() : nullptr;
	if (!Sim)
	{
		return;
	}

	Capacity = Sim->GetPoolCapacityValue();
	InitializeInstances();
	bInitialized = true;
}

void ARadiationParticleVisualizer::InitializeInstances()
{
	const URadiationSettings* Settings = GetDefault<URadiationSettings>();

	if (!ParticleMesh)
	{
		if (Settings && Settings->ParticleMeshPath.IsValid())
		{
			ParticleMesh = Cast<UStaticMesh>(Settings->ParticleMeshPath.TryLoad());
		}
		if (!ParticleMesh)
		{
			ParticleMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
		}
	}
	if (!ParticleMaterial && Settings && Settings->ParticleMaterialPath.IsValid())
	{
		ParticleMaterial = Cast<UMaterialInterface>(Settings->ParticleMaterialPath.TryLoad());
	}

	InstancedMesh->SetStaticMesh(ParticleMesh);
	if (ParticleMaterial)
	{
		InstancedMesh->SetMaterial(0, ParticleMaterial);
	}
	InstancedMesh->SetNumCustomDataFloats(1);
	InstancedMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	InstancedMesh->SetCastShadow(false);
	InstancedMesh->SetCullDistance(0.0f);
	InstancedMesh->bAffectDistanceFieldLighting = false;

	InstancedMesh->PreAllocateInstancesMemory(Capacity);
	const FTransform ZeroTransform(FQuat::Identity, FVector::ZeroVector, FVector::ZeroVector);
	for (int32 i = 0; i < Capacity; ++i)
	{
		InstancedMesh->AddInstance(ZeroTransform, true);
	}

	InstancedMesh->Bounds = FBoxSphereBounds(FBox(FVector(-200000.0), FVector(200000.0)));

	LastAliveList.Reset();
	LastAliveList.Reserve(Capacity);
	ScratchTransforms.Reset();
}

void ARadiationParticleVisualizer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bInitialized)
	{
		return;
	}

	URadiationSimulationSubsystem* Sim = GetWorld() ? GetWorld()->GetSubsystem<URadiationSimulationSubsystem>() : nullptr;
	if (!Sim)
	{
		return;
	}

	const TArray<int32>& Alive = Sim->GetAliveIndices();
	const TArray<bool>& Flags = Sim->GetAliveFlags();
	const TArray<FVector>& Positions = Sim->GetParticlePositions();
	const TArray<float>& Weights = Sim->GetParticleWeights();

	if (Alive.Num() == 0 && LastAliveList.Num() == 0)
	{
		Sim->SetGPUFrameMilliseconds(static_cast<float>(FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles())));
		return;
	}

	ScratchTransforms.SetNumUninitialized(Alive.Num(), EAllowShrinking::No);
	if (LastWeights.Num() < Positions.Num())
	{
		LastWeights.SetNumZeroed(Positions.Num(), EAllowShrinking::No);
		for (int32 i = 0; i < LastWeights.Num(); ++i)
		{
			LastWeights[i] = -1.0f;
		}
	}
	for (int32 i = 0; i < Alive.Num(); ++i)
	{
		const int32 Idx = Alive[i];
		ScratchTransforms[i] = FTransform(FQuat::Identity, Positions[Idx], FVector(ParticleScale));
		InstancedMesh->UpdateInstanceTransform(Idx, ScratchTransforms[i], true, false, true);
		if (Weights[Idx] != LastWeights[Idx])
		{
			InstancedMesh->SetCustomDataValue(Idx, 0, Weights[Idx], false);
			LastWeights[Idx] = Weights[Idx];
		}
	}

	const FTransform ZeroTransform(FQuat::Identity, FVector::ZeroVector, FVector::ZeroVector);
	for (int32 Idx : LastAliveList)
	{
		if (!Flags.IsValidIndex(Idx) || !Flags[Idx])
		{
			InstancedMesh->UpdateInstanceTransform(Idx, ZeroTransform, true, false, true);
		}
	}

	InstancedMesh->Bounds = FBoxSphereBounds(FBox(FVector(-200000.0), FVector(200000.0)));

	InstancedMesh->MarkRenderStateDirty();

	LastAliveList = Alive;

	Sim->SetGPUFrameMilliseconds(static_cast<float>(FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles())));
}
