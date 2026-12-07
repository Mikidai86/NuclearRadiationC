#include "RadiationMirrorVolume.h"

#include "RadiationMath.h"

ARadiationMirrorVolume::ARadiationMirrorVolume()
{
	ShapeType = ERadiationShapeType::OBB;
	ShapeExtent = FVector(50.0f, 50.0f, 1.0f);
	DebugColor = FLinearColor(0.5f, 0.7f, 1.0f, 1.0f);
}

void ARadiationMirrorVolume::OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact)
{
	RadiationMath::Reflect(Particle.Velocity, Contact.EntryNormal);
	Particle.Position = Contact.EntryPoint + Contact.EntryNormal * 0.5f;
}
