#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RadiationZoneInterface.h"
#include "RadiationDosimeter.generated.h"

class UStaticMeshComponent;
class UStaticMesh;

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationDosimeter : public AActor, public IRadiationZoneInterface
{
	GENERATED_BODY()

public:
	ARadiationDosimeter();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Dosimeter")
	float Radius = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Dosimeter")
	float DoseMax = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Dosimeter")
	FLinearColor ColorAtZero = FLinearColor(0.0f, 0.9f, 0.0f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Dosimeter")
	FLinearColor ColorAtMax = FLinearColor(1.0f, 0.0f, 0.0f, 1.0f);

	UPROPERTY(BlueprintReadOnly, Category = "Radiation|Dosimeter")
	float AccumulatedDose = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Radiation|Visual")
	TObjectPtr<UStaticMeshComponent> VisualMesh;

	UFUNCTION(BlueprintCallable, Category = "Radiation|Dosimeter")
	float GetDose() const { return AccumulatedDose; }

	UFUNCTION(BlueprintCallable, Category = "Radiation|Dosimeter")
	void ResetDose();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Dosimeter")
	UStaticMeshComponent* GetVisualMeshComponent() const { return VisualMesh; }

	virtual void GetZoneShapes(TArray<FRadiationShape>& OutShapes) const override;
	virtual void OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact) override;
	virtual void OnSimulationRestart() override;
	virtual FLinearColor GetDebugColor() const override { return FLinearColor(0.2f, 1.0f, 0.2f, 1.0f); }

private:
	void RegisterWithCore();
	void UnregisterFromCore();

	int32 SensorId = 0;
};
