#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

class AGoneWrongCharacter;

UENUM(BlueprintType)
enum class EGoneWrongWeaponType : uint8
{
	Knife,
	Gun,
	Grenade
};

/** Phase 0 weapon stub — knife / gun / grenade. */
UCLASS()
class GONEWRONG_API AWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	AWeaponBase();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	EGoneWrongWeaponType WeaponType = EGoneWrongWeaponType::Knife;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	float BaseDamage = 20.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	float Range = 150.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	float FireInterval = 0.4f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UStaticMeshComponent> MeshComp;

	virtual void StartFire(AGoneWrongCharacter* Wielder);
	virtual void StopFire(AGoneWrongCharacter* Wielder);

protected:
	virtual void PerformFire(AGoneWrongCharacter* Wielder);
	bool TraceForward(AGoneWrongCharacter* Wielder, FHitResult& OutHit) const;

	FTimerHandle FireTimer;
	bool bFiring = false;
};
