#include "RadiationSceneManager.h"

#include "EngineUtils.h"
#include "RadiationCriticalObject.h"
#include "RadiationEmitterComponent.h"
#include "RadiationSimulationSubsystem.h"

ARadiationSceneManager::ARadiationSceneManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARadiationSceneManager::BeginPlay()
{
	Super::BeginPlay();

	if (bApplyOnBeginPlay)
	{
		bPendingInitialApply = true;
	}
}

void ARadiationSceneManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bPendingInitialApply)
	{
		bPendingInitialApply = false;
		ApplyScene(StartSceneIndex);
		SetActorTickEnabled(false);
	}
}

void ARadiationSceneManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	DestroySpawnedActors();
	Super::EndPlay(EndPlayReason);
}

void ARadiationSceneManager::SetActiveScene(int32 SceneIndex)
{
	ApplyScene(SceneIndex);
}

void ARadiationSceneManager::SetActiveSceneByName(const FString& SceneName)
{
	for (int32 Idx = 0; Idx < Presets.Num(); ++Idx)
	{
		if (Presets[Idx] && Presets[Idx]->SceneName.Equals(SceneName))
		{
			ApplyScene(Idx);
			return;
		}
	}
}

int32 ARadiationSceneManager::GetSceneCount() const
{
	return Presets.Num();
}

TArray<FString> ARadiationSceneManager::GetSceneNames() const
{
	TArray<FString> Names;
	for (const TObjectPtr<URadiationScenePreset>& Preset : Presets)
	{
		Names.Add(Preset ? Preset->SceneName : TEXT(""));
	}
	return Names;
}

int32 ARadiationSceneManager::GetActiveSceneIndex() const
{
	return ActiveSceneIndex;
}

FString ARadiationSceneManager::GetActiveSceneName() const
{
	if (Presets.IsValidIndex(ActiveSceneIndex) && Presets[ActiveSceneIndex])
	{
		return Presets[ActiveSceneIndex]->SceneName;
	}
	return TEXT("");
}

void ARadiationSceneManager::ApplyScene(int32 SceneIndex)
{
	UWorld* World = GetWorld();
	if (!World || !Presets.IsValidIndex(SceneIndex))
	{
		return;
	}
	URadiationScenePreset* Preset = Presets[SceneIndex];
	if (!Preset)
	{
		return;
	}

	DestroySpawnedActors();
	DestroyExistingSources();

	SpawnSource(Preset);
	SpawnObjects(Preset);

	if (URadiationSimulationSubsystem* Sim = World->GetSubsystem<URadiationSimulationSubsystem>())
	{
		Sim->RestartSimulation_Implementation();
	}

	ActiveSceneIndex = SceneIndex;
	OnSceneChanged.Broadcast(SceneIndex, Preset->SceneName);
}

void ARadiationSceneManager::DestroySpawnedActors()
{
	for (TWeakObjectPtr<AActor>& Actor : SpawnedActors)
	{
		if (Actor.IsValid())
		{
			Actor->Destroy();
		}
	}
	SpawnedActors.Reset();
}

void ARadiationSceneManager::DestroyExistingSources()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Actor = *It;
		if (!IsValid(Actor))
		{
			continue;
		}
		if (Actor->IsA<ARadiationCriticalObject>())
		{
			continue;
		}
		if (URadiationEmitterComponent* Emitter = Actor->FindComponentByClass<URadiationEmitterComponent>())
		{
			Actor->Destroy();
		}
	}
}

AActor* ARadiationSceneManager::SpawnClassActor(TSubclassOf<AActor> ActorClass, const FTransform& Transform)
{
	UWorld* World = GetWorld();
	if (!World || !ActorClass)
	{
		return nullptr;
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* Actor = World->SpawnActor<AActor>(ActorClass, Transform, Params);
	if (Actor)
	{
		SpawnedActors.Add(Actor);
	}
	return Actor;
}

void ARadiationSceneManager::SpawnSource(URadiationScenePreset* Preset)
{
	TSubclassOf<AActor> SourceClass = Preset->SourceClass;
	if (!SourceClass)
	{
		SourceClass = LoadClass<AActor>(nullptr, TEXT("/Game/Radiation/Blueprints/BP_Source.BP_Source_C"));
	}
	if (!SourceClass)
	{
		return;
	}

	AActor* Source = SpawnClassActor(SourceClass, Preset->SourceTransform);
	if (!Source)
	{
		return;
	}

	if (URadiationEmitterComponent* Emitter = Source->FindComponentByClass<URadiationEmitterComponent>())
	{
		ApplyEmitterSettings(Emitter, Preset->EmitterSettings);
		Emitter->bIsPrimarySource = true;
	}
}

void ARadiationSceneManager::ApplyEmitterSettings(URadiationEmitterComponent* Emitter, const FRadiationEmitterSettings& Settings)
{
	if (!Emitter)
	{
		return;
	}
	Emitter->SetMode(Settings.Mode);
	Emitter->SetIntensity(Settings.Intensity);
	Emitter->SetEmissionRate(Settings.EmissionRate);
	Emitter->SetConeHalfAngle(Settings.ConeHalfAngleDeg);
	Emitter->SetBeamJitter(Settings.BeamJitterDeg);
	Emitter->SetParticleSpeed(Settings.ParticleSpeed);
	Emitter->SetCharge(Settings.Charge);
	Emitter->SetLifetimeRange(Settings.LifetimeMin, Settings.LifetimeMax);
	Emitter->bAutoStartEmitting = Settings.bAutoStartEmitting;
	if (Settings.bAutoStartEmitting)
	{
		Emitter->ActivateEmitter();
	}
	else
	{
		Emitter->DeactivateEmitter();
	}
}

void ARadiationSceneManager::SpawnObjects(URadiationScenePreset* Preset)
{
	for (const FRadiationSceneObjectEntry& Entry : Preset->Objects)
	{
		SpawnClassActor(Entry.ActorClass, Entry.Transform);
	}
}
