// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RadiationSimulationLibrary.generated.h"

class URadiationSimulationSubsystem;
class ARadiationSceneManager;

UCLASS()
class NUCLEARRADIATIONC_API URadiationSimulationLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation", meta = (WorldContext = "WorldContextObject"))
	static URadiationSimulationSubsystem* GetRadiationSimulation(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation", meta = (WorldContext = "WorldContextObject"))
	static ARadiationSceneManager* GetRadiationSceneManager(const UObject* WorldContextObject);
};
