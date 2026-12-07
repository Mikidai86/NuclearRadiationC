#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RadiationZoneInterface.h"
#include "RadiationZoneBase.generated.h"

class UStaticMeshComponent;
class UStaticMesh;
class USceneComponent;

UCLASS(Abstract, Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationZoneBase : public AActor, public IRadiationZoneInterface
{
	GENERATED_BODY()

public:
	ARadiationZoneBase();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Zone")
	ERadiationShapeType ShapeType = ERadiationShapeType::OBB;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Zone")
	FVector ShapeExtent = FVector(50.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Zone")
	TArray<FRadiationShapeElement> ExtraShapes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Zone")
	bool bDebugDraw = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Zone")
	FLinearColor DebugColor = FLinearColor(1.0f, 0.0f, 1.0f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radiation|Zone")
	FVector ShapeOffset = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Radiation|Visual")
	TObjectPtr<UStaticMeshComponent> VisualMesh;

	virtual void GetZoneShapes(TArray<FRadiationShape>& OutShapes) const override;
	virtual bool IsZoneActive() const override { return true; }
	virtual FLinearColor GetDebugColor() const override { return DebugColor; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Zone")
	UStaticMeshComponent* GetVisualMeshComponent() const { return VisualMesh; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Zone")
	FVector GetZoneCenter() const;

	UFUNCTION(BlueprintCallable, Category = "Radiation|Zone")
	void SetZoneExtent(FVector NewExtent);

	UFUNCTION(BlueprintCallable, Category = "Radiation|Zone")
	void SetZoneScaleMultiplier(FVector Multiplier);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Zone")
	FVector GetScaleMultiplier() const { return ScaleMultiplier; }

	UFUNCTION(BlueprintCallable, Category = "Radiation|Visual")
	void AttachVisualMeshTo(USceneComponent* Parent, FName SocketName = NAME_None);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Radiation|Visual")
	USceneComponent* FindComponentByName(FName Name) const;

protected:
	void RegisterWithCore();
	void UnregisterFromCore();

	FVector BaseShapeExtent = FVector::ZeroVector;
	FVector BaseMeshScale = FVector::OneVector;
	FVector ScaleMultiplier = FVector::OneVector;
};
