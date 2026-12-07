#include "RadiationModeratorVolume.h"

#include "RadiationMath.h"

ARadiationModeratorVolume::ARadiationModeratorVolume()
{
	ShapeType = ERadiationShapeType::OBB;
	ShapeExtent = FVector(60.0f, 60.0f, 60.0f);
	DebugColor = FLinearColor(0.4f, 0.9f, 0.9f, 1.0f);
}

void ARadiationModeratorVolume::OnInside(FRadiationParticleProxy& Particle, float Dt)
{
	RadiationMath::Moderate(Particle.Velocity, Drag, Dt, MinSpeed);
}
