#pragma once

#include "CoreMinimal.h"
#include "RadiationCoreTypes.generated.h"

UENUM(BlueprintType)
enum class ERadiationFlowMode : uint8
{
	Omni UMETA(DisplayName = "Omnidirectional"),
	Cone UMETA(DisplayName = "Cone"),
	Beam UMETA(DisplayName = "Beam")
};

USTRUCT(BlueprintType)
struct NUCLEARRADIATIONC_API FRadiationStats
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Radiation") float FPS = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Radiation") float CPUMs = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Radiation") float GPUMs = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Radiation") float SimulationMs = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Radiation") int32 ActiveParticles = 0;
	UPROPERTY(BlueprintReadOnly, Category = "Radiation") int32 PoolCapacity = 0;
	UPROPERTY(BlueprintReadOnly, Category = "Radiation") int32 PoolExhaustedCount = 0;
	UPROPERTY(BlueprintReadOnly, Category = "Radiation") int32 SimulatedObjects = 0;
};

struct NUCLEARRADIATIONC_API FRadiationEmitterRuntimeParams
{
	bool bActive = true;
	ERadiationFlowMode Mode = ERadiationFlowMode::Omni;
	float Intensity = 1000.0f;
	float EmissionRate = 2000.0f;
	float ConeHalfAngleDeg = 30.0f;
	float BeamJitterDeg = 0.0f;
	float Speed = 300.0f;
	int32 Charge = 0;
	bool bRandomCharge = false;
	float LifetimeMin = 2.0f;
	float LifetimeMax = 8.0f;
	FVector Location = FVector::ZeroVector;
	FRotator Rotation = FRotator::ZeroRotator;
	FVector Direction = FVector::ForwardVector;
	int32 SourceId = 0;
};
