#include "RadiationBlockVolume.h"

ARadiationBlockVolume::ARadiationBlockVolume()
{
	ShapeType = ERadiationShapeType::OBB;
	ShapeExtent = FVector(50.0f);
	DebugColor = FLinearColor(0.9f, 0.1f, 0.1f, 1.0f);
}

void ARadiationBlockVolume::OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact)
{
	Particle.Alive = false;
}
