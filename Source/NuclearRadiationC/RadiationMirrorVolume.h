#pragma once

#include "CoreMinimal.h"
#include "RadiationZoneBase.h"
#include "RadiationMirrorVolume.generated.h"

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationMirrorVolume : public ARadiationZoneBase
{
	GENERATED_BODY()

public:
	ARadiationMirrorVolume();

	virtual void OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact) override;
};
