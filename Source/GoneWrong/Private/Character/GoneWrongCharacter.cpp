#include "Character/GoneWrongCharacter.h"
#include "Combat/WeaponBase.h"
#include "Combat/KnifeWeapon.h"
#include "Combat/GunWeapon.h"
#include "Combat/GrenadeWeapon.h"
#include "World/CloneBankSubsystem.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GoneWrong.h"

AGoneWrongCharacter::AGoneWrongCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 350.f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SocketOffset = FVector(0.f, 50.f, 60.f);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	KnifeClass = AKnifeWeapon::StaticClass();
	GunClass = AGunWeapon::StaticClass();
	GrenadeClass = AGrenadeWeapon::StaticClass();
}

void AGoneWrongCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	SpawnDefaultWeapons();
	EquipWeaponSlot(0);
}

void AGoneWrongCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AGoneWrongCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (JumpAction)
		{
			EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
			EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		}
		if (MoveAction)
		{
			EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AGoneWrongCharacter::Move);
		}
		if (LookAction)
		{
			EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AGoneWrongCharacter::Look);
		}
		if (FireAction)
		{
			EIC->BindAction(FireAction, ETriggerEvent::Started, this, &AGoneWrongCharacter::Fire);
			EIC->BindAction(FireAction, ETriggerEvent::Completed, this, &AGoneWrongCharacter::StopFire);
		}
		if (Weapon1Action)
		{
			EIC->BindAction(Weapon1Action, ETriggerEvent::Started, this, &AGoneWrongCharacter::SelectWeapon1);
		}
		if (Weapon2Action)
		{
			EIC->BindAction(Weapon2Action, ETriggerEvent::Started, this, &AGoneWrongCharacter::SelectWeapon2);
		}
		if (Weapon3Action)
		{
			EIC->BindAction(Weapon3Action, ETriggerEvent::Started, this, &AGoneWrongCharacter::SelectWeapon3);
		}
		if (RecordCloneAction)
		{
			EIC->BindAction(RecordCloneAction, ETriggerEvent::Started, this, &AGoneWrongCharacter::RequestCloneRecord);
		}
	}
	// Always bind legacy mappings so play works before Enhanced Input assets exist.
	BindLegacyInput(PlayerInputComponent);
}

void AGoneWrongCharacter::BindLegacyInput(UInputComponent* PlayerInputComponent)
{
	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AGoneWrongCharacter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AGoneWrongCharacter::MoveRight);
	PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &AGoneWrongCharacter::Fire);
	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Released, this, &AGoneWrongCharacter::StopFire);
	PlayerInputComponent->BindAction(TEXT("Weapon1"), IE_Pressed, this, &AGoneWrongCharacter::SelectWeapon1);
	PlayerInputComponent->BindAction(TEXT("Weapon2"), IE_Pressed, this, &AGoneWrongCharacter::SelectWeapon2);
	PlayerInputComponent->BindAction(TEXT("Weapon3"), IE_Pressed, this, &AGoneWrongCharacter::SelectWeapon3);
	PlayerInputComponent->BindAction(TEXT("RecordClone"), IE_Pressed, this, &AGoneWrongCharacter::RequestCloneRecord);
}

void AGoneWrongCharacter::SelectWeapon1() { EquipWeaponSlot(0); }
void AGoneWrongCharacter::SelectWeapon2() { EquipWeaponSlot(1); }
void AGoneWrongCharacter::SelectWeapon3() { EquipWeaponSlot(2); }

void AGoneWrongCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	MoveForward(Axis.Y);
	MoveRight(Axis.X);
}

void AGoneWrongCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void AGoneWrongCharacter::MoveForward(float Value)
{
	if (Controller && !FMath::IsNearlyZero(Value))
	{
		const FRotator Yaw(0.f, Controller->GetControlRotation().Yaw, 0.f);
		AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), Value);
	}
}

void AGoneWrongCharacter::MoveRight(float Value)
{
	if (Controller && !FMath::IsNearlyZero(Value))
	{
		const FRotator Yaw(0.f, Controller->GetControlRotation().Yaw, 0.f);
		AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), Value);
	}
}

void AGoneWrongCharacter::Fire()
{
	if (WeaponSlots.IsValidIndex(ActiveWeaponIndex) && WeaponSlots[ActiveWeaponIndex])
	{
		WeaponSlots[ActiveWeaponIndex]->StartFire(this);
	}
}

void AGoneWrongCharacter::StopFire()
{
	if (WeaponSlots.IsValidIndex(ActiveWeaponIndex) && WeaponSlots[ActiveWeaponIndex])
	{
		WeaponSlots[ActiveWeaponIndex]->StopFire(this);
	}
}

void AGoneWrongCharacter::EquipWeaponSlot(int32 SlotIndex)
{
	ActiveWeaponIndex = FMath::Clamp(SlotIndex, 0, 2);
	for (int32 i = 0; i < WeaponSlots.Num(); ++i)
	{
		if (WeaponSlots[i])
		{
			WeaponSlots[i]->SetActorHiddenInGame(i != ActiveWeaponIndex);
		}
	}
	UE_LOG(LogGoneWrong, Log, TEXT("Equipped weapon slot %d"), ActiveWeaponIndex);
}

void AGoneWrongCharacter::SpawnDefaultWeapons()
{
	WeaponSlots.SetNum(3);
	auto SpawnSlot = [this](int32 Index, TSubclassOf<AWeaponBase> Class) -> AWeaponBase*
	{
		if (!Class)
		{
			return nullptr;
		}
		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.Instigator = this;
		AWeaponBase* W = GetWorld()->SpawnActor<AWeaponBase>(Class, GetActorTransform(), Params);
		if (W)
		{
			W->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("hand_rSocket"));
			// Mesh may be null on stub — fall back to root
			if (!GetMesh() || !GetMesh()->DoesSocketExist(TEXT("hand_rSocket")))
			{
				W->AttachToComponent(GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
				W->SetActorRelativeLocation(FVector(40.f, 20.f, 40.f));
			}
		}
		return W;
	};

	WeaponSlots[0] = SpawnSlot(0, KnifeClass);
	WeaponSlots[1] = SpawnSlot(1, GunClass);
	WeaponSlots[2] = SpawnSlot(2, GrenadeClass);
}

void AGoneWrongCharacter::AddNaniteLoad(float Amount)
{
	NaniteLoad = FMath::Clamp(NaniteLoad + Amount, 0.f, 100.f);
}

bool AGoneWrongCharacter::SpendNanitePercent(float PercentOfCurrent, FString& OutReason)
{
	if (NaniteLoad <= 0.f)
	{
		OutReason = TEXT("No nanite load to spend.");
		return false;
	}
	const float Cost = NaniteLoad * (PercentOfCurrent / 100.f);
	NaniteLoad = FMath::Max(0.f, NaniteLoad - Cost);
	OutReason = FString::Printf(TEXT("Spent %.1f nanites (%.0f%% tax). Remaining %.1f."), Cost, PercentOfCurrent, NaniteLoad);
	return true;
}

void AGoneWrongCharacter::ApplySomaBuff(float Bonus)
{
	SomaMeleeBonus = FMath::Max(SomaMeleeBonus, Bonus);
	UE_LOG(LogGoneWrong, Log, TEXT("Soma melee bonus now +%.0f%%"), SomaMeleeBonus * 100.f);
}

void AGoneWrongCharacter::RequestCloneRecord()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UCloneBankSubsystem* CloneBank = GI->GetSubsystem<UCloneBankSubsystem>())
		{
			CloneBank->TryRecordClone(this);
		}
	}
}
