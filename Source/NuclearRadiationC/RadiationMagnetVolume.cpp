#include "RadiationMagnetVolume.h"

#include "RadiationMath.h"

ARadiationMagnetVolume::ARadiationMagnetVolume()
{
	ShapeType = ERadiationShapeType::OBB;
	ShapeExtent = FVector(100.0f, 100.0f, 100.0f);
	DebugColor = FLinearColor(1.0f, 0.2f, 0.6f, 1.0f);
}

void ARadiationMagnetVolume::OnInside(FRadiationParticleProxy& Particle, float Dt)
{
	if (Particle.Charge == 0)
	{
		return;
	}
	const FVector B = FieldDirection.GetSafeNormal() * FieldStrength;
	RadiationMath::BorisStep(Particle.Velocity, B, static_cast<float>(Particle.Charge), Dt);
}

void ARadiationMagnetVolume::SetEnabled(bool bInEnabled)
{
	bEnabled = bInEnabled;
}
