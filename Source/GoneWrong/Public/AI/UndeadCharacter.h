#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UndeadCharacter.generated.h"

class UPawnSensingComponent;

/**
 * Dumb undead AI stub — senses player, chases, melee swipes.
 * Phase 0: no Behavior Tree; simple tick chase. Cap ambient count via greybox.
 */
UCLASS()
class GONEWRONG_API AUndeadCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AUndeadCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Undead")
	float MaxHealth = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Undead")
	float MeleeDamage = 12.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Undead")
	float MeleeRange = 140.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Undead")
	float SightRadius = 2200.f;

	/** Light districts should keep sparse spawns; heavy enclaves spike locally. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Undead")
	bool bHeavyEnclaveSpawn = false;

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPawnSensingComponent> PawnSense;

	UPROPERTY()
	TObjectPtr<AActor> ChaseTarget;

	float Health = 60.f;
	float MeleeCooldown = 0.f;

	UFUNCTION()
	void OnSeePawn(APawn* Pawn);

	void ChaseAndAttack(float DeltaTime);
	void Die();
};
