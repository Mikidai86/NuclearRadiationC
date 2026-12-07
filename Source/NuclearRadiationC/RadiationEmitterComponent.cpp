#include "RadiationEmitterComponent.h"

#include "RadiationSimulationSubsystem.h"
#include "Engine/World.h"

URadiationEmitterComponent::URadiationEmitterComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bActive = bAutoStartEmitting;
}

void URadiationEmitterComponent::OnRegister()
{
	Super::OnRegister();
	UWorld* World = GetWorld();
	if (World && World->IsGameWorld())
	{
		if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
		{
			Sim->RegisterEmitter(this);
		}
	}
}

void URadiationEmitterComponent::OnUnregister()
{
	UWorld* World = GetWorld();
	if (World && World->IsGameWorld())
	{
		if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
		{
			Sim->UnregisterEmitter(this);
		}
	}
	Super::OnUnregister();
}

void URadiationEmitterComponent::BeginPlay()
{
	Super::BeginPlay();
	bActive = bAutoStartEmitting;
}

void URadiationEmitterComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UWorld* World = GetWorld();
	if (World && World->IsGameWorld())
	{
		if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
		{
			Sim->UnregisterEmitter(this);
		}
	}
	Super::EndPlay(EndPlayReason);
}

void URadiationEmitterComponent::ActivateEmitter()
{
	bActive = true;
}

void URadiationEmitterComponent::DeactivateEmitter()
{
	bActive = false;
}

bool URadiationEmitterComponent::IsEmitterActive() const
{
	return bActive;
}

void URadiationEmitterComponent::SetMode(ERadiationFlowMode NewMode)
{
	Mode = NewMode;
}

void URadiationEmitterComponent::SetIntensity(float NewIntensity)
{
	Intensity = FMath::Max(0.0f, NewIntensity);
}

void URadiationEmitterComponent::SetEmissionRate(float NewRate)
{
	EmissionRate = FMath::Max(0.01f, NewRate);
}

void URadiationEmitterComponent::SetConeHalfAngle(float Degrees)
{
	ConeHalfAngleDeg = FMath::Clamp(Degrees, 0.0f, 180.0f);
}

void URadiationEmitterComponent::SetBeamJitter(float Degrees)
{
	BeamJitterDeg = FMath::Clamp(Degrees, 0.0f, 90.0f);
}

void URadiationEmitterComponent::SetParticleSpeed(float NewSpeed)
{
	ParticleSpeed = FMath::Max(0.1f, NewSpeed);
}

void URadiationEmitterComponent::SetCharge(int32 NewCharge)
{
	Charge = FMath::Clamp(NewCharge, -1, 1);
}

void URadiationEmitterComponent::SetChargeMode(int32 InMode)
{
	bRandomCharge = (InMode == 3);
	if (!bRandomCharge)
	{
		Charge = (InMode == 0) ? 1 : ((InMode == 1) ? -1 : 0);
	}
}

void URadiationEmitterComponent::SetLifetimeRange(float Min, float Max)
{
	LifetimeMin = FMath::Max(0.05f, FMath::Min(Min, Max));
	LifetimeMax = FMath::Max(0.05f, FMath::Max(Min, Max));
}

FRadiationEmitterRuntimeParams URadiationEmitterComponent::GatherRuntimeParams() const
{
	FRadiationEmitterRuntimeParams P;
	P.bActive = bActive;
	P.Mode = Mode;
	P.Intensity = Intensity;
	P.EmissionRate = EmissionRate;
	P.ConeHalfAngleDeg = ConeHalfAngleDeg;
	P.BeamJitterDeg = BeamJitterDeg;
	P.Speed = ParticleSpeed;
	P.Charge = Charge;
	P.bRandomCharge = bRandomCharge;
	P.LifetimeMin = LifetimeMin;
	P.LifetimeMax = LifetimeMax;
	P.SourceId = SourceId;

	const AActor* Owner = GetOwner();
	const FTransform T = Owner ? Owner->GetActorTransform() : FTransform::Identity;
	P.Location = T.GetLocation();
	P.Rotation = T.GetRotation().Rotator();
	P.Direction = T.GetRotation().GetForwardVector();
	return P;
}
