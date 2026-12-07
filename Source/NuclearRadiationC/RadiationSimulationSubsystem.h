#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "UObject/ScriptInterface.h"
#include "RadiationCoreTypes.h"
#include "RadiationSimulationInterface.h"
#include "RadiationZoneInterface.h"
#include "RadiationSimulationSubsystem.generated.h"

class URadiationEmitterComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRadiationStatsDelegate, const FRadiationStats&, Stats);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRadiationBoolDelegate, bool, bPaused);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRadiationVoidDelegate);

UCLASS()
class NUCLEARRADIATIONC_API URadiationSimulationSubsystem : public UTickableWorldSubsystem, public IRadiationSimulationInterface
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	virtual TStatId GetStatId() const override;
	virtual void Tick(float DeltaTime) override;

	virtual void PauseSimulation_Implementation(bool bPaused) override;
	virtual void SetSimulationSpeed_Implementation(float NewSpeed) override;
	virtual float GetSimulationSpeed_Implementation() override;
	virtual bool IsSimulationPaused_Implementation() override;
	virtual void RestartSimulation_Implementation() override;
	virtual void SetRandomSeed_Implementation(int32 NewSeed) override;
	virtual int32 GetActiveParticleCount_Implementation() override;
	virtual int32 GetPoolCapacity_Implementation() override;
	virtual int32 GetPoolExhaustedCount_Implementation() override;
	virtual int32 GetSimulatedObjectCount_Implementation() override;
	virtual FRadiationStats GetCurrentStats_Implementation() override;

	void RegisterEmitter(URadiationEmitterComponent* Emitter);
	void UnregisterEmitter(URadiationEmitterComponent* Emitter);
	URadiationEmitterComponent* GetFirstEmitter() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Simulation")
	URadiationEmitterComponent* GetPrimaryEmitter() const { return GetFirstEmitter(); }

	void RegisterZone(const TScriptInterface<IRadiationZoneInterface>& Zone);
	void UnregisterZone(const TScriptInterface<IRadiationZoneInterface>& Zone);

	void SetGPUFrameMilliseconds(float Ms);

	int32 GetPoolCapacityValue() const { return PoolCapacity; }
	const TArray<FVector>& GetParticlePositions() const { return Positions; }
	const TArray<float>& GetParticleWeights() const { return Weights; }
	const TArray<bool>& GetAliveFlags() const { return Alive; }
	const TArray<int32>& GetAliveIndices() const { return AliveIndices; }

	void SpawnVisualizerIfNeeded(UWorld* World);
	void SpawnDefaultSourceIfNeeded(UWorld* World);
	void DestroyVisualizer(UWorld* World);

	UPROPERTY(BlueprintAssignable, Category = "Radiation|Events")
	FRadiationStatsDelegate OnStatsUpdated;

	UPROPERTY(BlueprintAssignable, Category = "Radiation|Events")
	FRadiationBoolDelegate OnSimPausedChanged;

	UPROPERTY(BlueprintAssignable, Category = "Radiation|Events")
	FRadiationVoidDelegate OnSimRestarted;

	UPROPERTY(BlueprintAssignable, Category = "Radiation|Events")
	FRadiationVoidDelegate OnPoolExhausted;

protected:
	virtual bool DoesSupportWorldType(EWorldType::Type WorldType) const override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

private:
	void AllocatePool(int32 Capacity);
	void StepSimulation(float Dt);
	void EmitOne(const FRadiationEmitterRuntimeParams& P);
	void DeactivateParticle(int32 SlotIndex, int32 AliveListPos);

	struct FEmitterRuntimeState
	{
		TWeakObjectPtr<URadiationEmitterComponent> Emitter;
		float EmissionAccumulator = 0.0f;
	};
	TArray<FEmitterRuntimeState> Emitters;

	TArray<FVector> Positions;
	TArray<FVector> Velocities;
	TArray<float> Weights;
	TArray<int8> Charges;
	TArray<float> Lifetimes;
	TArray<bool> Alive;
	TArray<int32> SourceIds;
	TArray<FVector> PrevPositions;
	TArray<int32> AliveIndices;
	TArray<int32> FreeIndices;
	int32 PoolCapacity = 0;

	TArray<TScriptInterface<IRadiationZoneInterface>> Zones;

	struct FRadiationCachedZone
	{
		IRadiationZoneInterface* Zone = nullptr;
		TArray<FRadiationShape> Shapes;
		TArray<FBox> Bounds;
	};
	TArray<FRadiationCachedZone> CachedZones;

	struct FRadiationSpatialEntry
	{
		int32 ZoneIndex = 0;
		int32 ShapeIndex = 0;
		int32 LastStamp = 0;
	};
	TMap<FIntVector, TArray<FRadiationSpatialEntry>> ZoneGrid;
	int32 ParticleStamp = 0;
	float ZoneCellSize = 200.0f;

	FRandomStream RandStream;
	int32 RandomSeed = 12345;

	float SimulationSpeed = 1.0f;
	float MinSimulationSpeed = 0.1f;
	float MaxSimulationSpeed = 8.0f;
	bool bPaused = false;
	float TimeAccumulator = 0.0f;
	float FixedStepSeconds = 1.0f / 120.0f;
	int32 MaxStepsPerFrame = 64;

	int32 PoolExhaustedCount = 0;
	bool bExhaustedBroadcastThisStep = false;

	float StatsAccumulator = 0.0f;
	float StatsIntervalSeconds = 0.25f;
	FRadiationStats CachedStats;
	float FpsEma = 0.0f;
	float CpuMsEma = 0.0f;
	float GpuMsEma = 0.0f;
	float SimMsEma = 0.0f;
	float LatestGpuMs = 0.0f;
	double LastTickTimeSeconds = 0.0;

	bool bPoolInitialized = false;
};
