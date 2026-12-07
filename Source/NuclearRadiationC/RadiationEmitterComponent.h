#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RadiationCoreTypes.h"
#include "RadiationEmitterComponent.generated.h"

UCLASS(ClassGroup = (Radiation), meta = (BlueprintSpawnableComponent, DisplayName = "Radiation Emitter"))
class NUCLEARRADIATIONC_API URadiationEmitterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URadiationEmitterComponent();

	virtual void OnRegister() override;
	virtual void OnUnregister() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission")
	ERadiationFlowMode Mode = ERadiationFlowMode::Omni;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission", meta = (ClampMin = "0.0"))
	float Intensity = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission", meta = (ClampMin = "0.01"))
	float EmissionRate = 2000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission", meta = (ClampMin = "0.0", ClampMax = "180.0"))
	float ConeHalfAngleDeg = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission", meta = (ClampMin = "0.0", ClampMax = "90.0"))
	float BeamJitterDeg = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission", meta = (ClampMin = "0.1"))
	float ParticleSpeed = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission", meta = (ClampMin = "-1", ClampMax = "1", Tooltip = "Charge sign of emitted particles (-1/0/+1). The magnetic field affects only charged particles."))
	int32 Charge = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission", meta = (Tooltip = "When true, each emitted particle gets a random charge from -1/0/+1."))
	bool bRandomCharge = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission", meta = (ClampMin = "0.05"))
	float LifetimeMin = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission", meta = (ClampMin = "0.05"))
	float LifetimeMax = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission")
	bool bAutoStartEmitting = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission")
	bool bActive = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission")
	int32 SourceId = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Emission")
	bool bIsPrimarySource = false;

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void ActivateEmitter();

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void DeactivateEmitter();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Emitter")
	bool IsEmitterActive() const;

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void SetMode(ERadiationFlowMode NewMode);

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void SetIntensity(float NewIntensity);

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void SetEmissionRate(float NewRate);

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void SetConeHalfAngle(float Degrees);

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void SetBeamJitter(float Degrees);

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void SetParticleSpeed(float NewSpeed);

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void SetCharge(int32 NewCharge);

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter", meta = (Tooltip = "0 = positive, 1 = negative, 2 = neutral, 3 = random (-1/0/+1 per particle)"))
	void SetChargeMode(int32 InMode);

	UFUNCTION(BlueprintCallable, Category = "Radiation|Emitter")
	void SetLifetimeRange(float Min, float Max);

	FRadiationEmitterRuntimeParams GatherRuntimeParams() const;
};
