#pragma once

#include "CoreMinimal.h"
#include "RadiationZoneTypes.h"

namespace RadiationGeometry
{
	NUCLEARRADIATIONC_API bool ContainsPoint(const FRadiationShape& Shape, const FVector& WorldPoint);
	NUCLEARRADIATIONC_API bool SegmentIntersect(const FRadiationShape& Shape, const FVector& Start, const FVector& End, FRadiationZoneContact& OutContact);
	NUCLEARRADIATIONC_API FBox GetBounds(const FRadiationShape& Shape);
	NUCLEARRADIATIONC_API FVector ToLocal(const FRadiationShape& Shape, const FVector& WorldPoint);
	NUCLEARRADIATIONC_API FVector ToWorld(const FRadiationShape& Shape, const FVector& LocalPoint);
}
