#include "Combat/WeaponBase.h"
#include "Character/GoneWrongCharacter.h"
#include "AI/UndeadCharacter.h"
#include "Combat/GrenadeProjectile.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DamageEvents.h"
#include "GoneWrong.h"

AWeaponBase::AWeaponBase()
{
	PrimaryActorTick.bCanEverTick = false;
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(MeshComp);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AWeaponBase::StartFire(AGoneWrongCharacter* Wielder)
{
	if (!Wielder)
	{
		return;
	}

	if (WeaponType == EGoneWrongWeaponType::Gun)
	{
		bFiring = true;
		PerformFire(Wielder);
		GetWorldTimerManager().SetTimer(
			FireTimer, FTimerDelegate::CreateUObject(this, &AWeaponBase::PerformFire, Wielder), FireInterval, true);
	}
	else
	{
		PerformFire(Wielder);
	}
}

void AWeaponBase::StopFire(AGoneWrongCharacter* Wielder)
{
	bFiring = false;
	GetWorldTimerManager().ClearTimer(FireTimer);
}

void AWeaponBase::PerformFire(AGoneWrongCharacter* Wielder)
{
	if (!Wielder)
	{
		return;
	}

	const float Damage = BaseDamage * (WeaponType == EGoneWrongWeaponType::Knife ? Wielder->GetMeleeDamageMultiplier() : 1.f);

	if (WeaponType == EGoneWrongWeaponType::Grenade)
	{
		const FVector Origin = Wielder->GetActorLocation() + Wielder->GetActorForwardVector() * 80.f + FVector(0, 0, 60);
		const FVector Launch = Wielder->GetControlRotation().Vector() * 1800.f + FVector(0, 0, 400);
		FActorSpawnParameters Params;
		Params.Owner = Wielder;
		Params.Instigator = Wielder;
		if (AGrenadeProjectile* Grenade = GetWorld()->SpawnActor<AGrenadeProjectile>(
				AGrenadeProjectile::StaticClass(), Origin, Wielder->GetControlRotation(), Params))
		{
			Grenade->Launch(Launch, BaseDamage);
		}
		UE_LOG(LogGoneWrong, Verbose, TEXT("Grenade thrown"));
		return;
	}

	FHitResult Hit;
	if (TraceForward(Wielder, Hit))
	{
		if (AActor* HitActor = Hit.GetActor())
		{
			FPointDamageEvent DmgEvent(Damage, Hit, GetActorForwardVector(), nullptr);
			HitActor->TakeDamage(Damage, DmgEvent, Wielder->GetController(), Wielder);
			UE_LOG(LogGoneWrong, Verbose, TEXT("%s hit %s for %.1f"), *GetName(), *HitActor->GetName(), Damage);
		}
	}
}

bool AWeaponBase::TraceForward(AGoneWrongCharacter* Wielder, FHitResult& OutHit) const
{
	AController* C = Wielder->GetController();
	if (!C)
	{
		return false;
	}

	FVector Eye;
	FRotator Rot;
	C->GetPlayerViewPoint(Eye, Rot);
	const FVector End = Eye + Rot.Vector() * Range;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(WeaponTrace), false, Wielder);
	return GetWorld()->LineTraceSingleByChannel(OutHit, Eye, End, ECC_Pawn, Params);
}
