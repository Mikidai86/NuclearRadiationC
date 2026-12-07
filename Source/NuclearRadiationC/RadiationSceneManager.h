#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RadiationScenePreset.h"
#include "RadiationSceneManager.generated.h"

class URadiationEmitterComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRadiationSceneChangedDelegate, int32, SceneIndex, const FString&, SceneName);

UCLASS(Blueprintable, ClassGroup = (Radiation))
class NUCLEARRADIATIONC_API ARadiationSceneManager : public AActor
{
	GENERATED_BODY()

public:
	ARadiationSceneManager();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Scenes")
	TArray<TObjectPtr<URadiationScenePreset>> Presets;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Scenes")
	int32 StartSceneIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Scenes")
	bool bApplyOnBeginPlay = true;

	UPROPERTY(BlueprintAssignable, Category = "Scenes")
	FRadiationSceneChangedDelegate OnSceneChanged;

	UFUNCTION(BlueprintCallable, Category = "Scenes")
	void SetActiveScene(int32 SceneIndex);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Scenes")
	int32 GetSceneCount() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Scenes")
	TArray<FString> GetSceneNames() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Scenes")
	int32 GetActiveSceneIndex() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Scenes")
	FString GetActiveSceneName() const;

	UFUNCTION(BlueprintCallable, Category = "Scenes")
	void SetActiveSceneByName(const FString& SceneName);

private:
	void ApplyScene(int32 SceneIndex);
	void DestroySpawnedActors();
	void DestroyExistingSources();
	void SpawnSource(URadiationScenePreset* Preset);
	void SpawnObjects(URadiationScenePreset* Preset);
	void ApplyEmitterSettings(URadiationEmitterComponent* Emitter, const FRadiationEmitterSettings& Settings);

	AActor* SpawnClassActor(TSubclassOf<AActor> ActorClass, const FTransform& Transform);

	TArray<TWeakObjectPtr<AActor>> SpawnedActors;
	int32 ActiveSceneIndex = INDEX_NONE;
	bool bPendingInitialApply = false;
};
