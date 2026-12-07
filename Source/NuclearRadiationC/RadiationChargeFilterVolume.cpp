#include "RadiationChargeFilterVolume.h"

ARadiationChargeFilterVolume::ARadiationChargeFilterVolume()
{
	ShapeType = ERadiationShapeType::OBB;
	ShapeExtent = FVector(50.0f, 50.0f, 1.0f);
	DebugColor = FLinearColor(0.2f, 1.0f, 0.2f, 1.0f);
}

void ARadiationChargeFilterVolume::OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact)
{
	if (Particle.Charge != AllowedCharge)
	{
		Particle.Alive = false;
	}
}
