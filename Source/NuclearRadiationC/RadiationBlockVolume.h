#pragma once

#include "CoreMinimal.h"
#include "RadiationZoneBase.h"
#include "RadiationBlockVolume.generated.h"

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationBlockVolume : public ARadiationZoneBase
{
	GENERATED_BODY()

public:
	ARadiationBlockVolume();

	virtual void OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact) override;
};
