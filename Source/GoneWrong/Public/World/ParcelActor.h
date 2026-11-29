#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ParcelActor.generated.h"

UENUM(BlueprintType)
enum class EParcelState : uint8
{
	Contested UMETA(DisplayName = "Contested/Ruined"),
	Cleared,
	Fortified,
	CivicWorkshop,
	Damaged
};

/**
 * One mutable Chicago parcel for Phase 0 World Delta Save proof.
 * Cooked baseline stays immutable; this actor's state is the delta.
 */
UCLASS()
class GONEWRONG_API AParcelActor : public AActor
{
	GENERATED_BODY()

public:
	AParcelActor();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parcel")
	FName ParcelId = TEXT("SS_Foothold_Block_2_2");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parcel")
	EParcelState ParcelState = EParcelState::Contested;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Parcel")
	TObjectPtr<UStaticMeshComponent> GroundProxy;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Parcel")
	TObjectPtr<UStaticMeshComponent> StructureProxy;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Parcel")
	TObjectPtr<class UBoxComponent> InteractVolume;

	UFUNCTION(BlueprintCallable, Category = "Parcel")
	void SetParcelState(EParcelState NewState);

	UFUNCTION(BlueprintCallable, Category = "Parcel")
	void AdvanceTowardFortified();

	UFUNCTION(BlueprintPure, Category = "Parcel")
	FString GetStateLabel() const;

protected:
	virtual void BeginPlay() override;
	void RefreshVisuals();

	UFUNCTION()
	void OnInteractOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
