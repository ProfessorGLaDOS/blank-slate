#include "AI/UndeadCharacter.h"
#include "Character/GoneWrongCharacter.h"
#include "Perception/PawnSensingComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/DamageEvents.h"
#include "GoneWrong.h"

AUndeadCharacter::AUndeadCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCharacterMovement()->MaxWalkSpeed = 280.f;
	GetCharacterMovement()->bOrientRotationToMovement = true;

	PawnSense = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSense"));
	PawnSense->SightRadius = 2200.f;
	PawnSense->SetPeripheralVisionAngle(70.f);
}

void AUndeadCharacter::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	if (PawnSense)
	{
		PawnSense->SightRadius = SightRadius;
		PawnSense->OnSeePawn.AddDynamic(this, &AUndeadCharacter::OnSeePawn);
	}
	// Heavy enclaves slightly faster / denser threat feel
	if (bHeavyEnclaveSpawn)
	{
		GetCharacterMovement()->MaxWalkSpeed = 320.f;
	}
}

void AUndeadCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	MeleeCooldown = FMath::Max(0.f, MeleeCooldown - DeltaTime);
	ChaseAndAttack(DeltaTime);
}

void AUndeadCharacter::OnSeePawn(APawn* Pawn)
{
	if (Cast<AGoneWrongCharacter>(Pawn))
	{
		ChaseTarget = Pawn;
	}
}

void AUndeadCharacter::ChaseAndAttack(float DeltaTime)
{
	if (!ChaseTarget)
	{
		// Fallback: find nearest player pawn
		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
		{
			if (APawn* P = PC->GetPawn())
			{
				if (FVector::Dist(P->GetActorLocation(), GetActorLocation()) < SightRadius)
				{
					ChaseTarget = P;
				}
			}
		}
	}

	if (!ChaseTarget)
	{
		return;
	}

	const FVector ToTarget = ChaseTarget->GetActorLocation() - GetActorLocation();
	const float Dist = ToTarget.Size2D();
	AddMovementInput(ToTarget.GetSafeNormal2D(), 1.f);

	if (Dist <= MeleeRange && MeleeCooldown <= 0.f)
	{
		MeleeCooldown = 1.1f;
		FPointDamageEvent Dmg(MeleeDamage, FHitResult(), ToTarget.GetSafeNormal(), nullptr);
		ChaseTarget->TakeDamage(MeleeDamage, Dmg, GetController(), this);
	}
}

float AUndeadCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	Health -= Applied;
	if (Health <= 0.f)
	{
		Die();
	}
	return Applied;
}

void AUndeadCharacter::Die()
{
	UE_LOG(LogGoneWrong, Log, TEXT("Undead %s down"), *GetName());
	Destroy();
}
