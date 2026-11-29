#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ChicagoGreyboxWorld.generated.h"

class AParcelActor;
class AUndeadCharacter;
class ANanitePickup;

/**
 * Procedural Chicago Phase 0 greybox:
 * - South Side Grid Foothold (light): 5×5 Chicago blocks, safehouse, clone recorder, sparse undead
 * - Short corridor strip toward core
 * - Loop enclave stub (heavy clear block)
 * - Medical District pocket stub (heavy clear block)
 *
 * World Partition-ready: place this actor in a WP map; cells align to BlockSizeCm.
 * No full Chaos — static mesh boxes only (staged swaps later).
 */
UCLASS()
class GONEWRONG_API AChicagoGreyboxWorld : public AActor
{
	GENERATED_BODY()

public:
	AChicagoGreyboxWorld();

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, CallInEditor, Category = "Greybox")
	void RebuildGreybox();

	/** Chicago block size in cm (compressed — not 1:1 GIS). ~80m. */
	UPROPERTY(EditAnywhere, Category = "Greybox|Layout")
	float BlockSizeCm = 8000.f;

	UPROPERTY(EditAnywhere, Category = "Greybox|Layout")
	int32 FootholdBlocksXY = 5;

	UPROPERTY(EditAnywhere, Category = "Greybox|AI")
	int32 FootholdUndeadCount = 4;

	UPROPERTY(EditAnywhere, Category = "Greybox|AI")
	int32 LoopUndeadCount = 8;

	UPROPERTY(EditAnywhere, Category = "Greybox|AI")
	int32 MedicalUndeadCount = 6;

	/** Hard cap for Phase 0 ambient fully-simulated undead (design plan ~24 combat radius). */
	UPROPERTY(EditAnywhere, Category = "Greybox|AI")
	int32 MaxSimulatedUndead = 24;

protected:
	UPROPERTY()
	TArray<TObjectPtr<AActor>> SpawnedActors;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;

	void ClearSpawned();
	AActor* SpawnBox(const FVector& Location, const FVector& Scale, const FRotator& Rot = FRotator::ZeroRotator);
	void BuildFoothold(const FVector& Origin);
	void BuildCorridor(const FVector& From, const FVector& To);
	void BuildLoopStub(const FVector& Origin);
	void BuildMedicalStub(const FVector& Origin);
	void SpawnUndeadCluster(const FVector& Center, int32 Count, bool bHeavy, float Radius);
	void SpawnPlayerStart(const FVector& Location);
};
