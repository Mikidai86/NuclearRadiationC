#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RadiationZoneInterface.h"
#include "RadiationCriticalObject.generated.h"

class UStaticMeshComponent;
class URadiationEmitterComponent;
class UStaticMesh;
class USceneComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRadiationCriticalDelegate);

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationCriticalObject : public AActor, public IRadiationZoneInterface
{
	GENERATED_BODY()

public:
	ARadiationCriticalObject();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Critical")
	ERadiationShapeType ShapeType = ERadiationShapeType::Capsule;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Critical")
	FVector ShapeExtent = FVector(20.0f, 20.0f, 80.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Critical")
	float CriticalDose = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Critical")
	float ReferenceSpeed = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Critical")
	float AbsorptionCap = 5.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Radiation|Critical")
	float AccumulatedDose = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Radiation|Critical")
	bool bCritical = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Radiation|Visual")
	TObjectPtr<UStaticMeshComponent> VisualMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Radiation|Critical")
	TObjectPtr<URadiationEmitterComponent> Emitter;

	UPROPERTY(BlueprintAssignable, Category = "Radiation|Critical")
	FRadiationCriticalDelegate OnCriticalReached;

	UFUNCTION(BlueprintCallable, Category = "Radiation|Critical")
	float GetAccumulatedDose() const { return AccumulatedDose; }

	UFUNCTION(BlueprintCallable, Category = "Radiation|Critical")
	bool IsCritical() const { return bCritical; }

	UFUNCTION(BlueprintCallable, Category = "Radiation|Critical")
	void ResetObject();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Critical")
	UStaticMeshComponent* GetVisualMeshComponent() const { return VisualMesh; }

	UFUNCTION(BlueprintCallable, Category = "Radiation|Critical")
	void SetZoneScaleMultiplier(FVector Multiplier);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Critical")
	FVector GetScaleMultiplier() const { return ScaleMultiplier; }

	UFUNCTION(BlueprintCallable, Category = "Radiation|Critical")
	void AttachVisualMeshTo(USceneComponent* Parent, FName SocketName = NAME_None);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Critical")
	USceneComponent* FindComponentByName(FName Name) const;

	virtual void GetZoneShapes(TArray<FRadiationShape>& OutShapes) const override;
	virtual void OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact) override;
	virtual void OnSimulationRestart() override;
	virtual FLinearColor GetDebugColor() const override { return FLinearColor(1.0f, 0.4f, 0.0f, 1.0f); }

private:
	void RegisterWithCore();
	void UnregisterFromCore();

	int32 SensorId = 0;
	FVector BaseShapeExtent = FVector::ZeroVector;
	FVector BaseMeshScale = FVector::OneVector;
	FVector ScaleMultiplier = FVector::OneVector;
};
