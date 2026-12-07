#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "RadiationSettings.generated.h"

class AActor;

UCLASS(config = Game, defaultconfig, meta = (DisplayName = "Radiation Simulation"))
class NUCLEARRADIATIONC_API URadiationSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	virtual FName GetCategoryName() const override { return FName(TEXT("Project")); }

	UPROPERTY(config, EditAnywhere, Category = "Simulation", meta = (ClampMin = "256", ClampMax = "1048576"))
	int32 PoolCapacity = 16384;

	UPROPERTY(config, EditAnywhere, Category = "Simulation", meta = (ClampMin = "0.0001", ClampMax = "1.0"))
	float FixedStepSeconds = 1.0f / 120.0f;

	UPROPERTY(config, EditAnywhere, Category = "Simulation", meta = (ClampMin = "1", ClampMax = "1024"))
	int32 MaxStepsPerFrame = 64;

	UPROPERTY(config, EditAnywhere, Category = "Simulation", meta = (ClampMin = "0.1", ClampMax = "8.0"))
	float MinSimulationSpeed = 0.1f;

	UPROPERTY(config, EditAnywhere, Category = "Simulation", meta = (ClampMin = "0.1", ClampMax = "8.0"))
	float MaxSimulationSpeed = 8.0f;

	UPROPERTY(config, EditAnywhere, Category = "Simulation", meta = (ClampMin = "0.05"))
	float StatsIntervalSeconds = 0.25f;

	UPROPERTY(config, EditAnywhere, Category = "Simulation")
	int32 DefaultRandomSeed = 12345;

	UPROPERTY(config, EditAnywhere, Category = "Bootstrap")
	bool bAutoCreateVisualizer = true;

	UPROPERTY(config, EditAnywhere, Category = "Bootstrap")
	bool bAutoCreateDefaultSource = true;

	UPROPERTY(config, EditAnywhere, Category = "Bootstrap", meta = (MetaClass = "/Script/Engine.Actor"))
	TSoftClassPtr<AActor> SourceClass;

	UPROPERTY(config, EditAnywhere, Category = "Visualizer", meta = (MetaClass = "/Script/Engine.Actor"))
	TSoftClassPtr<AActor> VisualizerClass;

	UPROPERTY(config, EditAnywhere, Category = "Visualizer", meta = (AllowedClasses = "/Script/Engine.StaticMesh"))
	FSoftObjectPath ParticleMeshPath;

	UPROPERTY(config, EditAnywhere, Category = "Visualizer", meta = (AllowedClasses = "/Script/Engine.MaterialInterface"))
	FSoftObjectPath ParticleMaterialPath;

	UPROPERTY(config, EditAnywhere, Category = "Visualizer", meta = (ClampMin = "0.0001"))
	float ParticleScale = 0.1f;
};
