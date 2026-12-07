#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameFramework/Actor.h"
#include "RadiationCoreTypes.h"
#include "RadiationScenePreset.generated.h"

USTRUCT(BlueprintType)
struct NUCLEARRADIATIONC_API FRadiationEmitterSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter")
	ERadiationFlowMode Mode = ERadiationFlowMode::Omni;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter", meta = (ClampMin = "0"))
	float Intensity = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter", meta = (ClampMin = "0.01"))
	float EmissionRate = 2000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter", meta = (ClampMin = "0", ClampMax = "180"))
	float ConeHalfAngleDeg = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter", meta = (ClampMin = "0", ClampMax = "90"))
	float BeamJitterDeg = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter", meta = (ClampMin = "0.1"))
	float ParticleSpeed = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter", meta = (ClampMin = "-1", ClampMax = "1"))
	int32 Charge = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter", meta = (ClampMin = "0.05"))
	float LifetimeMin = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter", meta = (ClampMin = "0.05"))
	float LifetimeMax = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Emitter")
	bool bAutoStartEmitting = true;
};

USTRUCT(BlueprintType)
struct NUCLEARRADIATIONC_API FRadiationSceneObjectEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Object")
	TSubclassOf<AActor> ActorClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Object")
	FTransform Transform = FTransform::Identity;
};

UCLASS(BlueprintType)
class NUCLEARRADIATIONC_API URadiationScenePreset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Scene")
	FString SceneName = TEXT("Scene");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Scene")
	TSubclassOf<AActor> SourceClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Scene")
	FTransform SourceTransform = FTransform(FVector(0.0f, 0.0f, 150.0f));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Scene")
	FRadiationEmitterSettings EmitterSettings;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Scene")
	TArray<FRadiationSceneObjectEntry> Objects;
};
