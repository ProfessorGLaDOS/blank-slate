#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GrenadeProjectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class GONEWRONG_API AGrenadeProjectile : public AActor
{
	GENERATED_BODY()

public:
	AGrenadeProjectile();

	void Launch(const FVector& Velocity, float InDamage);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	UPROPERTY(EditDefaultsOnly, Category = "Grenade")
	float FuseTime = 2.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Grenade")
	float ExplosionRadius = 400.f;

	float Damage = 80.f;

	FTimerHandle FuseHandle;

	void Explode();
};
