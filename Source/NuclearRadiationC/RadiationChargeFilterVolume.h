#pragma once

#include "CoreMinimal.h"
#include "RadiationZoneBase.h"
#include "RadiationChargeFilterVolume.generated.h"

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationChargeFilterVolume : public ARadiationZoneBase
{
	GENERATED_BODY()

public:
	ARadiationChargeFilterVolume();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Filter")
	int32 AllowedCharge = 1;

	virtual void OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact) override;
};
