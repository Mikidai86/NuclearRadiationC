#pragma once

#include "CoreMinimal.h"
#include "RadiationCoreTypes.h"
#include "RadiationSimulationInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class URadiationSimulationInterface : public UInterface
{
	GENERATED_BODY()
};

class NUCLEARRADIATIONC_API IRadiationSimulationInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	void PauseSimulation(bool bPaused);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	void SetSimulationSpeed(float NewSpeed);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	float GetSimulationSpeed();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	bool IsSimulationPaused();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	void RestartSimulation();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	void SetRandomSeed(int32 NewSeed);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	int32 GetActiveParticleCount();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	int32 GetPoolCapacity();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	int32 GetPoolExhaustedCount();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	int32 GetSimulatedObjectCount();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Radiation|Simulation")
	FRadiationStats GetCurrentStats();
};
