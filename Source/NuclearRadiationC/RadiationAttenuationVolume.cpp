#include "RadiationAttenuationVolume.h"

ARadiationAttenuationVolume::ARadiationAttenuationVolume()
{
	ShapeType = ERadiationShapeType::OBB;
	ShapeExtent = FVector(50.0f);
	DebugColor = FLinearColor(0.9f, 0.6f, 0.1f, 1.0f);
}

void ARadiationAttenuationVolume::OnBoundaryEnter(FRadiationParticleProxy& Particle, const FRadiationZoneContact& Contact)
{
	const float T = FMath::Exp(-AttenuationCoefficient * Density * Contact.ChordLength);
	Particle.Weight *= T;
}

float ARadiationAttenuationVolume::GetTheoreticalTransmission(float ThicknessCm) const
{
	return FMath::Exp(-AttenuationCoefficient * Density * FMath::Max(0.0f, ThicknessCm));
}
