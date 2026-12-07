#include "CoreMinimal.h"

#include "Containers/UnrealString.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"
#include "RadiationEmitterComponent.h"
#include "RadiationSimulationSubsystem.h"

namespace RadiationConsole
{
	static UWorld* GetPlayWorld()
	{
		if (GEngine)
		{
			if (UWorld* W = GEngine->GetCurrentPlayWorld())
			{
				return W;
			}
			for (const FWorldContext& Ctx : GEngine->GetWorldContexts())
			{
				if (Ctx.World() && (Ctx.WorldType == EWorldType::Game || Ctx.WorldType == EWorldType::PIE))
				{
					return Ctx.World();
				}
			}
		}
		return nullptr;
	}

	static URadiationSimulationSubsystem* GetSim()
	{
		UWorld* World = GetPlayWorld();
		return World ? World->GetSubsystem<URadiationSimulationSubsystem>() : nullptr;
	}

	static void LogAndShow(const FString& Text)
	{
		UE_LOG(LogTemp, Log, TEXT("%s"), *Text);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Cyan, Text);
		}
	}

	static void CmdInfo(const TArray<FString>& Args)
	{
		URadiationSimulationSubsystem* S = GetSim();
		if (!S)
		{
			LogAndShow(TEXT("Radiation: no play world / core (start PIE)."));
			return;
		}
		const FRadiationStats St = S->GetCurrentStats_Implementation();
		const int32 LiveAlive = S->GetActiveParticleCount_Implementation();
		const FString Text = FString::Printf(
			TEXT("Radiation: FPS=%.1f CPU=%.2fms GPU=%.2fms Sim=%.2fms Alive=%d/%d Exhausted=%d Objects=%d Speed=%.2f Paused=%d"),
			St.FPS, St.CPUMs, St.GPUMs, St.SimulationMs, LiveAlive, St.PoolCapacity,
			S->GetPoolExhaustedCount_Implementation(), S->GetSimulatedObjectCount_Implementation(), S->GetSimulationSpeed_Implementation(), S->IsSimulationPaused_Implementation() ? 1 : 0);
		LogAndShow(Text);
	}

	static void CmdPause(const TArray<FString>& Args)
	{
		URadiationSimulationSubsystem* S = GetSim();
		if (!S) { LogAndShow(TEXT("Radiation: no core.")); return; }
		const bool bNew = Args.Num() > 0 ? (FCString::Atoi(*Args[0]) != 0) : !S->IsSimulationPaused_Implementation();
		S->PauseSimulation_Implementation(bNew);
		LogAndShow(FString::Printf(TEXT("Radiation: pause = %d"), bNew ? 1 : 0));
	}

	static void CmdSpeed(const TArray<FString>& Args)
	{
		URadiationSimulationSubsystem* S = GetSim();
		if (!S) { LogAndShow(TEXT("Radiation: no core.")); return; }
		const float X = Args.Num() > 0 ? FCString::Atof(*Args[0]) : 1.0f;
		S->SetSimulationSpeed_Implementation(X);
		LogAndShow(FString::Printf(TEXT("Radiation: speed = %.2f"), S->GetSimulationSpeed_Implementation()));
	}

	static void CmdRestart(const TArray<FString>& Args)
	{
		URadiationSimulationSubsystem* S = GetSim();
		if (!S) { LogAndShow(TEXT("Radiation: no core.")); return; }
		if (Args.Num() > 0)
		{
			S->SetRandomSeed_Implementation(FCString::Atoi(*Args[0]));
		}
		S->RestartSimulation_Implementation();
		LogAndShow(TEXT("Radiation: restart done."));
	}

	static void CmdEmit(const TArray<FString>& Args)
	{
		UWorld* World = GetPlayWorld();
		URadiationSimulationSubsystem* S = GetSim();
		if (!S || !World) { LogAndShow(TEXT("Radiation: no core.")); return; }
		URadiationEmitterComponent* E = S->GetFirstEmitter();
		if (!E)
		{
			S->SpawnDefaultSourceIfNeeded(World);
			E = S->GetFirstEmitter();
		}
		if (E)
		{
			E->ActivateEmitter();
			LogAndShow(TEXT("Radiation: emitter started."));
		}
		else
		{
			LogAndShow(TEXT("Radiation: failed to create emitter."));
		}
	}

	static void CmdVisualizer(const TArray<FString>& Args)
	{
		UWorld* World = GetPlayWorld();
		URadiationSimulationSubsystem* S = GetSim();
		if (!S || !World) { LogAndShow(TEXT("Radiation: no core.")); return; }
		const bool bOff = Args.Num() > 0 && Args[0].Equals(TEXT("off"), ESearchCase::IgnoreCase);
		if (bOff)
		{
			S->DestroyVisualizer(World);
			LogAndShow(TEXT("Radiation: visualizer removed - simulation keeps running."));
		}
		else
		{
			S->SpawnVisualizerIfNeeded(World);
			LogAndShow(TEXT("Radiation: visualizer restored."));
		}
	}

	static FAutoConsoleCommand CmdRadiationInfo(TEXT("Radiation.Info"), TEXT("Simulation stats"),
		FConsoleCommandWithArgsDelegate::CreateStatic(&CmdInfo));
	static FAutoConsoleCommand CmdRadiationPause(TEXT("Radiation.Pause"), TEXT("Pause [0|1]"),
		FConsoleCommandWithArgsDelegate::CreateStatic(&CmdPause));
	static FAutoConsoleCommand CmdRadiationSpeed(TEXT("Radiation.Speed"), TEXT("Simulation speed <0.1..8>"),
		FConsoleCommandWithArgsDelegate::CreateStatic(&CmdSpeed));
	static FAutoConsoleCommand CmdRadiationRestart(TEXT("Radiation.Restart"), TEXT("Restart [Seed]"),
		FConsoleCommandWithArgsDelegate::CreateStatic(&CmdRestart));
	static FAutoConsoleCommand CmdRadiationEmit(TEXT("Radiation.Emit"), TEXT("Start the emitter"),
		FConsoleCommandWithArgsDelegate::CreateStatic(&CmdEmit));
	static FAutoConsoleCommand CmdRadiationVisualizer(TEXT("Radiation.Visualizer"), TEXT("Visualizer off|on"),
		FConsoleCommandWithArgsDelegate::CreateStatic(&CmdVisualizer));
}
