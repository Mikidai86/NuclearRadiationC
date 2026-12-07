#pragma once

#include "CoreMinimal.h"
#include "RadiationZoneTypes.generated.h"

UENUM(BlueprintType)
enum class ERadiationShapeType : uint8
{
	OBB UMETA(DisplayName = "Box"),
	Sphere UMETA(DisplayName = "Sphere"),
	Capsule UMETA(DisplayName = "Capsule")
};

struct FRadiationShape
{
	ERadiationShapeType Type = ERadiationShapeType::OBB;
	FTransform WorldTransform = FTransform::Identity;
	FVector Extent = FVector(50.0f);
};

struct FRadiationZoneContact
{
	FVector EntryPoint = FVector::ZeroVector;
	FVector ExitPoint = FVector::ZeroVector;
	FVector EntryNormal = FVector::UpVector;
	float ChordLength = 0.0f;
	bool bHasExit = false;
};

struct FRadiationParticleProxy
{
	FVector& Position;
	FVector& Velocity;
	float& Weight;
	int8& Charge;
	float& Lifetime;
	bool& Alive;
	int32& SourceId;

	FRadiationParticleProxy(FVector& InPos, FVector& InVel, float& InW, int8& InC, float& InL, bool& InA, int32& InS)
		: Position(InPos), Velocity(InVel), Weight(InW), Charge(InC), Lifetime(InL), Alive(InA), SourceId(InS) {}
};

USTRUCT(BlueprintType)
struct FRadiationShapeElement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Zone")
	ERadiationShapeType Type = ERadiationShapeType::OBB;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Zone")
	FVector Extent = FVector(50.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Zone")
	FTransform RelativeTransform = FTransform::Identity;
};
