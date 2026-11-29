#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NanitePickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;

/**
 * Phase 0: one nanite canister → Soma melee buff + nanite load.
 * Later: four-track progression (Soma/Sensorium/Cortex/Swarm).
 */
UCLASS()
class GONEWRONG_API ANanitePickup : public AActor
{
	GENERATED_BODY()

public:
	ANanitePickup();

	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nanite")
	float NaniteGrant = 15.f;

	/** Additive melee damage multiplier (0.35 = +35%). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nanite")
	float SomaBonus = 0.35f;

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> OverlapSphere;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Visual;

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
