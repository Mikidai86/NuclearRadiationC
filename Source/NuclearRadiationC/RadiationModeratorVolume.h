#pragma once

#include "CoreMinimal.h"
#include "RadiationZoneBase.h"
#include "RadiationModeratorVolume.generated.h"

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationModeratorVolume : public ARadiationZoneBase
{
	GENERATED_BODY()

public:
	ARadiationModeratorVolume();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Moderator")
	float Drag = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Moderator")
	float MinSpeed = 10.0f;

	virtual void OnInside(FRadiationParticleProxy& Particle, float Dt) override;
};
