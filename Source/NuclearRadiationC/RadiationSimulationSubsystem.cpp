#include "RadiationSimulationSubsystem.h"

#include "RadiationEmitterComponent.h"
#include "RadiationSettings.h"
#include "RadiationZoneGeometry.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "HAL/PlatformTime.h"
#include "Math/RandomStream.h"
#include "Stats/Stats.h"
#include "UObject/ScriptInterface.h"

void URadiationSimulationSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	const URadiationSettings* Settings = GetDefault<URadiationSettings>();
	PoolCapacity = FMath::Max(256, Settings->PoolCapacity);
	FixedStepSeconds = FMath::Clamp(Settings->FixedStepSeconds, 0.0001f, 1.0f);
	MaxStepsPerFrame = FMath::Clamp(Settings->MaxStepsPerFrame, 1, 1024);
	MinSimulationSpeed = FMath::Clamp(Settings->MinSimulationSpeed, 0.1f, 8.0f);
	MaxSimulationSpeed = FMath::Clamp(Settings->MaxSimulationSpeed, 0.1f, 8.0f);
	StatsIntervalSeconds = FMath::Max(0.05f, Settings->StatsIntervalSeconds);
	RandomSeed = Settings->DefaultRandomSeed;
	RandStream.Initialize(RandomSeed);

	AllocatePool(PoolCapacity);
	bPoolInitialized = true;

	CachedStats.PoolCapacity = PoolCapacity;
}

void URadiationSimulationSubsystem::Deinitialize()
{
	Emitters.Reset();
	Super::Deinitialize();
}

bool URadiationSimulationSubsystem::DoesSupportWorldType(EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void URadiationSimulationSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	if (!InWorld.IsGameWorld())
	{
		return;
	}

	const URadiationSettings* Settings = GetDefault<URadiationSettings>();
	if (Settings->bAutoCreateVisualizer)
	{
		SpawnVisualizerIfNeeded(&InWorld);
	}
	if (Settings->bAutoCreateDefaultSource)
	{
		SpawnDefaultSourceIfNeeded(&InWorld);
	}
}

TStatId URadiationSimulationSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(URadiationSimulationSubsystem, STATGROUP_Tickables);
}

void URadiationSimulationSubsystem::Tick(float DeltaTime)
{
	if (!bPoolInitialized)
	{
		return;
	}

	const float ClampedDt = FMath::Clamp(DeltaTime, 0.0f, 0.25f);

	const uint64 SimStartCycles = FPlatformTime::Cycles64();
	if (!bPaused && SimulationSpeed > KINDA_SMALL_NUMBER)
	{
		TimeAccumulator += ClampedDt * SimulationSpeed;
		int32 Steps = 0;
		while (TimeAccumulator >= FixedStepSeconds && Steps < MaxStepsPerFrame)
		{
			StepSimulation(FixedStepSeconds);
			TimeAccumulator -= FixedStepSeconds;
			++Steps;
		}
		if (Steps >= MaxStepsPerFrame)
		{
			TimeAccumulator = 0.0f;
		}
	}
	const float SimMs = static_cast<float>(FPlatformTime::ToMilliseconds64(FPlatformTime::Cycles64() - SimStartCycles));

	const double NowSeconds = FPlatformTime::Seconds();
	const float FrameMs = (LastTickTimeSeconds > 0.0) ? static_cast<float>((NowSeconds - LastTickTimeSeconds) * 1000.0) : 0.0f;
	LastTickTimeSeconds = NowSeconds;

	if (ClampedDt <= 0.1f && ClampedDt > KINDA_SMALL_NUMBER)
	{
		FpsEma = (FpsEma <= 0.0f) ? (1.0f / ClampedDt) : FMath::Lerp(FpsEma, 1.0f / ClampedDt, 0.15f);
	}
	CpuMsEma = (CpuMsEma <= 0.0f) ? FrameMs : FMath::Lerp(CpuMsEma, FrameMs, 0.15f);
	GpuMsEma = (GpuMsEma <= 0.0f) ? LatestGpuMs : FMath::Lerp(GpuMsEma, LatestGpuMs, 0.15f);
	SimMsEma = (SimMsEma <= 0.0f) ? SimMs : FMath::Lerp(SimMsEma, SimMs, 0.15f);

	CachedStats.FPS = FpsEma;
	CachedStats.CPUMs = CpuMsEma;
	CachedStats.GPUMs = GpuMsEma;
	CachedStats.SimulationMs = SimMsEma;
	CachedStats.ActiveParticles = AliveIndices.Num();
	CachedStats.PoolCapacity = PoolCapacity;
	CachedStats.PoolExhaustedCount = PoolExhaustedCount;
	CachedStats.SimulatedObjects = Emitters.Num() + Zones.Num();

	StatsAccumulator += DeltaTime;
	if (StatsAccumulator >= StatsIntervalSeconds)
	{
		StatsAccumulator = 0.0f;
		OnStatsUpdated.Broadcast(CachedStats);
	}
}

void URadiationSimulationSubsystem::PauseSimulation_Implementation(bool bPausedIn)
{
	if (bPaused == bPausedIn)
	{
		return;
	}
	bPaused = bPausedIn;
	if (bPaused)
	{
		TimeAccumulator = 0.0f;
	}
	OnSimPausedChanged.Broadcast(bPaused);
}

void URadiationSimulationSubsystem::SetSimulationSpeed_Implementation(float NewSpeed)
{
	if (NewSpeed <= 0.05f)
	{
		PauseSimulation_Implementation(true);
		return;
	}
	SimulationSpeed = FMath::Clamp(NewSpeed, MinSimulationSpeed, MaxSimulationSpeed);
}

float URadiationSimulationSubsystem::GetSimulationSpeed_Implementation()
{
	return SimulationSpeed;
}

bool URadiationSimulationSubsystem::IsSimulationPaused_Implementation()
{
	return bPaused;
}

void URadiationSimulationSubsystem::RestartSimulation_Implementation()
{
	for (int32 Idx : AliveIndices)
	{
		Alive[Idx] = false;
		FreeIndices.Add(Idx);
	}
	AliveIndices.Reset();

	for (FEmitterRuntimeState& E : Emitters)
	{
		E.EmissionAccumulator = 0.0f;
	}

	PoolExhaustedCount = 0;
	RandStream.Initialize(RandomSeed);
	TimeAccumulator = 0.0f;

	for (const TScriptInterface<IRadiationZoneInterface>& Z : Zones)
	{
		if (IRadiationZoneInterface* Zone = Z.GetInterface())
		{
			Zone->OnSimulationRestart();
		}
	}

	OnSimRestarted.Broadcast();
}

void URadiationSimulationSubsystem::SetRandomSeed_Implementation(int32 NewSeed)
{
	RandomSeed = NewSeed;
}

int32 URadiationSimulationSubsystem::GetActiveParticleCount_Implementation()
{
	return AliveIndices.Num();
}

int32 URadiationSimulationSubsystem::GetPoolCapacity_Implementation()
{
	return PoolCapacity;
}

int32 URadiationSimulationSubsystem::GetPoolExhaustedCount_Implementation()
{
	return PoolExhaustedCount;
}

int32 URadiationSimulationSubsystem::GetSimulatedObjectCount_Implementation()
{
	return Emitters.Num() + Zones.Num();
}

FRadiationStats URadiationSimulationSubsystem::GetCurrentStats_Implementation()
{
	return CachedStats;
}

void URadiationSimulationSubsystem::RegisterEmitter(URadiationEmitterComponent* Emitter)
{
	if (!Emitter)
	{
		return;
	}
	for (FEmitterRuntimeState& E : Emitters)
	{
		if (E.Emitter == Emitter)
		{
			return;
		}
	}
	FEmitterRuntimeState State;
	State.Emitter = Emitter;
	State.EmissionAccumulator = 0.0f;
	Emitters.Add(State);
}

void URadiationSimulationSubsystem::UnregisterEmitter(URadiationEmitterComponent* Emitter)
{
	Emitters.RemoveAll([Emitter](const FEmitterRuntimeState& E)
	{
		return E.Emitter == Emitter;
	});
}

URadiationEmitterComponent* URadiationSimulationSubsystem::GetFirstEmitter() const
{
	for (const FEmitterRuntimeState& E : Emitters)
	{
		if (E.Emitter.IsValid() && E.Emitter->bIsPrimarySource)
		{
			return E.Emitter.Get();
		}
	}
	for (const FEmitterRuntimeState& E : Emitters)
	{
		if (E.Emitter.IsValid())
		{
			return E.Emitter.Get();
		}
	}
	return nullptr;
}

void URadiationSimulationSubsystem::RegisterZone(const TScriptInterface<IRadiationZoneInterface>& Zone)
{
	if (!Zone.GetInterface())
	{
		return;
	}
	Zones.AddUnique(Zone);
}

void URadiationSimulationSubsystem::UnregisterZone(const TScriptInterface<IRadiationZoneInterface>& Zone)
{
	Zones.Remove(Zone);
}

void URadiationSimulationSubsystem::SetGPUFrameMilliseconds(float Ms)
{
	LatestGpuMs = FMath::Max(0.0f, Ms);
}

void URadiationSimulationSubsystem::AllocatePool(int32 Capacity)
{
	PoolCapacity = Capacity;
	Positions.SetNum(Capacity);
	Velocities.SetNum(Capacity);
	Weights.SetNum(Capacity);
	Charges.SetNum(Capacity);
	Lifetimes.SetNum(Capacity);
	Alive.Init(false, Capacity);
	SourceIds.SetNum(Capacity);
	PrevPositions.SetNum(Capacity);
	AliveIndices.Reset();
	AliveIndices.Reserve(Capacity);
	FreeIndices.Reset();
	FreeIndices.Reserve(Capacity);
}

void URadiationSimulationSubsystem::StepSimulation(float Dt)
{
	bExhaustedBroadcastThisStep = false;

	for (FEmitterRuntimeState& E : Emitters)
	{
		if (!E.Emitter.IsValid())
		{
			continue;
		}
		const FRadiationEmitterRuntimeParams P = E.Emitter->GatherRuntimeParams();
		if (!P.bActive)
		{
			E.EmissionAccumulator = 0.0f;
			continue;
		}
		E.EmissionAccumulator += FMath::Max(P.EmissionRate, 0.01f) * Dt;
		while (E.EmissionAccumulator >= 1.0f)
		{
			E.EmissionAccumulator -= 1.0f;
			EmitOne(P);
		}
	}

	CachedZones.Reset();
	for (const TScriptInterface<IRadiationZoneInterface>& Z : Zones)
	{
		IRadiationZoneInterface* Zone = Z.GetInterface();
		if (!Zone || !Zone->IsZoneActive())
		{
			continue;
		}
		FRadiationCachedZone CZ;
		CZ.Zone = Zone;
		Zone->GetZoneShapes(CZ.Shapes);
		CZ.Bounds.Reserve(CZ.Shapes.Num());
		for (const FRadiationShape& Shape : CZ.Shapes)
		{
			CZ.Bounds.Add(RadiationGeometry::GetBounds(Shape));
		}
		CachedZones.Add(MoveTemp(CZ));
	}

	ZoneGrid.Reset();
	for (int32 zi = 0; zi < CachedZones.Num(); ++zi)
	{
		const FRadiationCachedZone& CZ = CachedZones[zi];
		for (int32 si = 0; si < CZ.Shapes.Num(); ++si)
		{
			const FBox& B = CZ.Bounds[si];
			const FIntVector MinC(FMath::FloorToInt(B.Min.X / ZoneCellSize), FMath::FloorToInt(B.Min.Y / ZoneCellSize), FMath::FloorToInt(B.Min.Z / ZoneCellSize));
			const FIntVector MaxC(FMath::FloorToInt(B.Max.X / ZoneCellSize), FMath::FloorToInt(B.Max.Y / ZoneCellSize), FMath::FloorToInt(B.Max.Z / ZoneCellSize));
			for (int32 cx = MinC.X; cx <= MaxC.X; ++cx)
			{
				for (int32 cy = MinC.Y; cy <= MaxC.Y; ++cy)
				{
					for (int32 cz = MinC.Z; cz <= MaxC.Z; ++cz)
					{
						FRadiationSpatialEntry E;
						E.ZoneIndex = zi;
						E.ShapeIndex = si;
						ZoneGrid.FindOrAdd(FIntVector(cx, cy, cz)).Add(E);
					}
				}
			}
		}
	}

	for (int32 i = 0; i < AliveIndices.Num(); ++i)
	{
		const int32 Idx = AliveIndices[i];
		if (!Alive[Idx])
		{
			continue;
		}

		PrevPositions[Idx] = Positions[Idx];
		Positions[Idx] += Velocities[Idx] * Dt;

		const FVector SegMin = FVector::Min(PrevPositions[Idx], Positions[Idx]);
		const FVector SegMax = FVector::Max(PrevPositions[Idx], Positions[Idx]);

		FRadiationParticleProxy Proxy(Positions[Idx], Velocities[Idx], Weights[Idx], Charges[Idx], Lifetimes[Idx], Alive[Idx], SourceIds[Idx]);

		++ParticleStamp;
		const FIntVector MinC(FMath::FloorToInt(SegMin.X / ZoneCellSize), FMath::FloorToInt(SegMin.Y / ZoneCellSize), FMath::FloorToInt(SegMin.Z / ZoneCellSize));
		const FIntVector MaxC(FMath::FloorToInt(SegMax.X / ZoneCellSize), FMath::FloorToInt(SegMax.Y / ZoneCellSize), FMath::FloorToInt(SegMax.Z / ZoneCellSize));
		for (int32 cx = MinC.X; cx <= MaxC.X && Alive[Idx]; ++cx)
		{
			for (int32 cy = MinC.Y; cy <= MaxC.Y && Alive[Idx]; ++cy)
			{
				for (int32 cz = MinC.Z; cz <= MaxC.Z && Alive[Idx]; ++cz)
				{
					TArray<FRadiationSpatialEntry>* Entries = ZoneGrid.Find(FIntVector(cx, cy, cz));
					if (!Entries)
					{
						continue;
					}
					for (FRadiationSpatialEntry& E : *Entries)
					{
						if (E.LastStamp == ParticleStamp)
						{
							continue;
						}
						E.LastStamp = ParticleStamp;

						const FRadiationCachedZone& CZ = CachedZones[E.ZoneIndex];
						const FBox& B = CZ.Bounds[E.ShapeIndex];
						if (SegMax.X < B.Min.X || SegMin.X > B.Max.X ||
							SegMax.Y < B.Min.Y || SegMin.Y > B.Max.Y ||
							SegMax.Z < B.Min.Z || SegMin.Z > B.Max.Z)
						{
							continue;
						}

						const FRadiationShape& Shape = CZ.Shapes[E.ShapeIndex];
						const bool bInStart = RadiationGeometry::ContainsPoint(Shape, PrevPositions[Idx]);
						const bool bInEnd = RadiationGeometry::ContainsPoint(Shape, Positions[Idx]);

						FRadiationZoneContact Contact;
						const bool bHit = RadiationGeometry::SegmentIntersect(Shape, PrevPositions[Idx], Positions[Idx], Contact);
						if (bHit && !bInStart)
						{
							CZ.Zone->OnBoundaryEnter(Proxy, Contact);
						}
						else if (bHit && !bInEnd)
						{
							CZ.Zone->OnBoundaryExit(Proxy, Contact);
						}

						if (bInEnd)
						{
							CZ.Zone->OnInside(Proxy, Dt);
						}

						if (!Alive[Idx])
						{
							break;
						}
					}
				}
			}
		}

		Lifetimes[Idx] -= Dt;
		if (Lifetimes[Idx] <= 0.0f)
		{
			Alive[Idx] = false;
		}
	}

	for (int32 i = AliveIndices.Num() - 1; i >= 0; --i)
	{
		const int32 Idx = AliveIndices[i];
		if (!Alive[Idx])
		{
			AliveIndices.RemoveAtSwap(i, EAllowShrinking::No);
			FreeIndices.Add(Idx);
		}
	}
}

void URadiationSimulationSubsystem::DeactivateParticle(int32 SlotIndex, int32 AliveListPos)
{
	Alive[SlotIndex] = false;
	FreeIndices.Add(SlotIndex);
	AliveIndices.RemoveAtSwap(AliveListPos, EAllowShrinking::No);
}

void URadiationSimulationSubsystem::EmitOne(const FRadiationEmitterRuntimeParams& P)
{
	int32 Slot = INDEX_NONE;
	if (FreeIndices.Num() > 0)
	{
		Slot = FreeIndices.Pop(EAllowShrinking::No);
	}
	else if (AliveIndices.Num() + FreeIndices.Num() < PoolCapacity)
	{
		Slot = AliveIndices.Num() + FreeIndices.Num();
	}
	else
	{
		++PoolExhaustedCount;
		if (!bExhaustedBroadcastThisStep)
		{
			bExhaustedBroadcastThisStep = true;
			OnPoolExhausted.Broadcast();
		}
		return;
	}

	FVector Dir;
	switch (P.Mode)
	{
	case ERadiationFlowMode::Omni:
	{
		const float Z = RandStream.FRandRange(-1.0f, 1.0f);
		const float Ang = RandStream.FRandRange(0.0f, UE_TWO_PI);
		const float R = FMath::Sqrt(FMath::Max(1.0f - Z * Z, 0.0f));
		Dir.Set(R * FMath::Cos(Ang), R * FMath::Sin(Ang), Z);
		break;
	}
	case ERadiationFlowMode::Cone:
	{
		const float HalfAngleRad = FMath::DegreesToRadians(FMath::Clamp(P.ConeHalfAngleDeg, 0.0f, 180.0f) * 0.5f);
		const float CosHalf = FMath::Cos(HalfAngleRad);
		const float CosTheta = RandStream.FRandRange(CosHalf, 1.0f);
		const float Phi = RandStream.FRandRange(0.0f, UE_TWO_PI);
		const float SinTheta = FMath::Sqrt(FMath::Max(1.0f - CosTheta * CosTheta, 0.0f));
		const FVector LocalDir(CosTheta, SinTheta * FMath::Cos(Phi), SinTheta * FMath::Sin(Phi));
		Dir = P.Rotation.RotateVector(LocalDir);
		break;
	}
	case ERadiationFlowMode::Beam:
	default:
	{
		const float JitterRad = FMath::DegreesToRadians(FMath::Clamp(P.BeamJitterDeg, 0.0f, 90.0f));
		if (JitterRad <= 0.0001f)
		{
			Dir = P.Direction;
		}
		else
		{
			const float CosJ = FMath::Cos(JitterRad);
			const float CosTheta = RandStream.FRandRange(CosJ, 1.0f);
			const float Phi = RandStream.FRandRange(0.0f, UE_TWO_PI);
			const float SinTheta = FMath::Sqrt(FMath::Max(1.0f - CosTheta * CosTheta, 0.0f));
			Dir = P.Rotation.RotateVector(FVector(CosTheta, SinTheta * FMath::Cos(Phi), SinTheta * FMath::Sin(Phi)));
		}
		break;
	}
	}

	Positions[Slot] = P.Location;
	Velocities[Slot] = Dir.GetSafeNormal() * FMath::Max(P.Speed, 0.0f);
	Weights[Slot] = P.Intensity / FMath::Max(P.EmissionRate, 0.01f);
	Charges[Slot] = P.bRandomCharge
		? static_cast<int8>(RandStream.RandRange(-1, 1))
		: static_cast<int8>(FMath::Clamp(P.Charge, -1, 1));
	SourceIds[Slot] = P.SourceId;
	const float Lo = FMath::Min(P.LifetimeMin, P.LifetimeMax);
	const float Hi = FMath::Max(P.LifetimeMin, P.LifetimeMax);
	Lifetimes[Slot] = RandStream.FRandRange(Lo, Hi);
	Alive[Slot] = true;
	AliveIndices.Add(Slot);
}

void URadiationSimulationSubsystem::SpawnVisualizerIfNeeded(UWorld* World)
{
	if (!World || !World->IsGameWorld())
	{
		return;
	}
	const URadiationSettings* Settings = GetDefault<URadiationSettings>();
	UClass* VisClass = Settings->VisualizerClass.LoadSynchronous();
	if (!VisClass)
	{
		VisClass = LoadClass<AActor>(nullptr, TEXT("/Script/NuclearRadiationC.RadiationParticleVisualizer"));
	}
	if (!VisClass)
	{
		return;
	}
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		if (It->IsA(VisClass))
		{
			return;
		}
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	World->SpawnActor<AActor>(VisClass, FTransform(FVector::ZeroVector), Params);
}

void URadiationSimulationSubsystem::SpawnDefaultSourceIfNeeded(UWorld* World)
{
	if (!World || !World->IsGameWorld())
	{
		return;
	}
	const URadiationSettings* Settings = GetDefault<URadiationSettings>();
	UClass* SourceClass = Settings->SourceClass.LoadSynchronous();
	if (!SourceClass)
	{
		SourceClass = LoadClass<AActor>(nullptr, TEXT("/Game/Radiation/Blueprints/BP_Source.BP_Source_C"));
	}
	if (!SourceClass)
	{
		return;
	}
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		if (It->IsA(SourceClass))
		{
			return;
		}
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* Source = World->SpawnActor<AActor>(SourceClass, FTransform(FVector(0.0f, 0.0f, 150.0f)), Params);
	if (Source)
	{
		if (URadiationEmitterComponent* Emitter = Source->FindComponentByClass<URadiationEmitterComponent>())
		{
			Emitter->bIsPrimarySource = true;
		}
	}
}

void URadiationSimulationSubsystem::DestroyVisualizer(UWorld* World)
{
	if (!World)
	{
		return;
	}
	const URadiationSettings* Settings = GetDefault<URadiationSettings>();
	UClass* VisClass = Settings->VisualizerClass.LoadSynchronous();
	if (!VisClass)
	{
		VisClass = LoadClass<AActor>(nullptr, TEXT("/Script/NuclearRadiationC.RadiationParticleVisualizer"));
	}
	if (!VisClass)
	{
		return;
	}
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		if (It->IsA(VisClass))
		{
			It->Destroy();
			return;
		}
	}
}
