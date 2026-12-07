#pragma once

#include "CoreMinimal.h"
#include "RadiationZoneBase.h"
#include "RadiationAttenuationVolume.generated.h"

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationAttenuationVolume : public ARadiationZoneBase
{
	GENERATED_BODY()

public:
	ARadiationAttenuationVolume();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Attenuation")
	float Density = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Attenuation")
	float AttenuationCoefficient = 0.02f;

	virtual void OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact) override;

	UFUNCTION(BlueprintCallable, Category = "Radiation|Attenuation")
	float GetTheoreticalTransmission(float ThicknessCm) const;
};
