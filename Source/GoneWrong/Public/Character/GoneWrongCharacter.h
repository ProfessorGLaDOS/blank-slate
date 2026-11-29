#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GoneWrongCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class AWeaponBase;
struct FInputActionValue;

/**
 * Phase 0 third-person player stub.
 * Standard kit: knife / gun / grenade. Nanite load feeds clone tax + Soma buff.
 */
UCLASS()
class GONEWRONG_API AGoneWrongCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AGoneWrongCharacter();

	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaTime) override;

	/** Current nanite load (0–100). Recording costs X% of this. */
	UFUNCTION(BlueprintCallable, Category = "Nanite")
	float GetNaniteLoad() const { return NaniteLoad; }

	UFUNCTION(BlueprintCallable, Category = "Nanite")
	void AddNaniteLoad(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Nanite")
	bool SpendNanitePercent(float PercentOfCurrent, FString& OutReason);

	UFUNCTION(BlueprintCallable, Category = "Nanite")
	float GetMeleeDamageMultiplier() const { return 1.f + SomaMeleeBonus; }

	UFUNCTION(BlueprintCallable, Category = "Nanite")
	void ApplySomaBuff(float Bonus);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void EquipWeaponSlot(int32 SlotIndex);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> FireAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AimAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> Weapon1Action;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> Weapon2Action;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> Weapon3Action;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> RecordCloneAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nanite")
	float NaniteLoad = 40.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nanite")
	float SomaMeleeBonus = 0.f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<AWeaponBase> KnifeClass;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<AWeaponBase> GunClass;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<AWeaponBase> GrenadeClass;

	UPROPERTY()
	TArray<TObjectPtr<AWeaponBase>> WeaponSlots;

	UPROPERTY()
	int32 ActiveWeaponIndex = 0;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Fire();
	void StopFire();
	void SelectWeapon1();
	void SelectWeapon2();
	void SelectWeapon3();
	void RequestCloneRecord();
	void SpawnDefaultWeapons();
	void BindLegacyInput(UInputComponent* PlayerInputComponent);

public:
	UFUNCTION(BlueprintPure, Category = "Nanite")
	float GetSomaMeleeBonus() const { return SomaMeleeBonus; }
};
