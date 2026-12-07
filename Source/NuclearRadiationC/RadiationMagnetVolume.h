#pragma once

#include "CoreMinimal.h"
#include "RadiationZoneBase.h"
#include "RadiationMagnetVolume.generated.h"

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationMagnetVolume : public ARadiationZoneBase
{
	GENERATED_BODY()

public:
	ARadiationMagnetVolume();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Magnet")
	float FieldStrength = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Magnet")
	FVector FieldDirection = FVector(0.0f, 0.0f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Magnet")
	bool bEnabled = true;

	virtual bool IsZoneActive() const override { return bEnabled; }
	virtual void OnInside(FRadiationParticleProxy& Particle, float Dt) override;

	UFUNCTION(BlueprintCallable, Category = "Radiation|Magnet")
	void SetEnabled(bool bInEnabled);
};
