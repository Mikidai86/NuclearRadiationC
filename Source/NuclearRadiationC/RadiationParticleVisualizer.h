#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RadiationParticleVisualizer.generated.h"

class UInstancedStaticMeshComponent;
class UStaticMesh;
class UMaterialInterface;

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationParticleVisualizer : public AActor
{
	GENERATED_BODY()

public:
	ARadiationParticleVisualizer();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Visual")
	TObjectPtr<UStaticMesh> ParticleMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Visual")
	TObjectPtr<UMaterialInterface> ParticleMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Visual", meta = (ClampMin = "0.0001"))
	float ParticleScale = 0.1f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Radiation|Visual")
	TObjectPtr<UInstancedStaticMeshComponent> InstancedMesh;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	void InitializeInstances();

	bool bInitialized = false;
	int32 Capacity = 0;
	TArray<int32> LastAliveList;
	TArray<FTransform> ScratchTransforms;
	TArray<float> LastWeights;
};
