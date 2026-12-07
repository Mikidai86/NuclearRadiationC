#pragma once

#include "CoreMinimal.h"
#include "RadiationZoneTypes.h"
#include "RadiationZoneInterface.generated.h"

UINTERFACE(MinimalAPI)
class URadiationZoneInterface : public UInterface
{
	GENERATED_BODY()
};

class NUCLEARRADIATIONC_API IRadiationZoneInterface
{
	GENERATED_BODY()

public:
	virtual void GetZoneShapes(TArray<FRadiationShape>& OutShapes) const = 0;
	virtual bool IsZoneActive() const { return true; }
	virtual void OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact) {}
	virtual void OnBoundaryExit(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact) {}
	virtual void OnInside(FRadiationParticleProxy& Particle, float Dt) {}
	virtual void OnSimulationRestart() {}
	virtual FLinearColor GetDebugColor() const { return FLinearColor(1.0f, 0.0f, 1.0f, 1.0f); }
};
