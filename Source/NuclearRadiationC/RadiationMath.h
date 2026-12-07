#pragma once

#include "CoreMinimal.h"

namespace RadiationMath
{
	NUCLEARRADIATIONC_API void BorisStep(FVector& Velocity, const FVector& B, float qOverM, float Dt);
	NUCLEARRADIATIONC_API void BorisPush(FVector& Position, FVector& Velocity, const FVector& B, float qOverM, float Dt);
	NUCLEARRADIATIONC_API void Reflect(FVector& Velocity, const FVector& Normal);
	NUCLEARRADIATIONC_API void Moderate(FVector& Velocity, float Drag, float Dt, float MinSpeed);
}
