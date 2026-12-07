// Copyright Epic Games, Inc. All Rights Reserved.

#include "RadiationSimulationLibrary.h"

#include "RadiationSimulationSubsystem.h"
#include "RadiationSceneManager.h"
#include "Engine/World.h"
#include "EngineUtils.h"

URadiationSimulationSubsystem* URadiationSimulationLibrary::GetRadiationSimulation(const UObject* WorldContextObject)
{
	if (!WorldContextObject)
	{
		return nullptr;
	}
	UWorld* World = WorldContextObject->GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return nullptr;
	}
	return World->GetSubsystem<URadiationSimulationSubsystem>();
}

ARadiationSceneManager* URadiationSimulationLibrary::GetRadiationSceneManager(const UObject* WorldContextObject)
{
	if (!WorldContextObject)
	{
		return nullptr;
	}
	UWorld* World = WorldContextObject->GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return nullptr;
	}
	for (TActorIterator<ARadiationSceneManager> It(World); It; ++It)
	{
		return *It;
	}
	return nullptr;
}
