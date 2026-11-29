#include "Combat/GrenadeProjectile.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GoneWrong.h"

AGrenadeProjectile::AGrenadeProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(12.f);
	Collision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	SetRootComponent(Collision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = Collision;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = true;
	ProjectileMovement->Bounciness = 0.3f;
	ProjectileMovement->ProjectileGravityScale = 1.f;
}

void AGrenadeProjectile::BeginPlay()
{
	Super::BeginPlay();
	GetWorldTimerManager().SetTimer(FuseHandle, this, &AGrenadeProjectile::Explode, FuseTime, false);
}

void AGrenadeProjectile::Launch(const FVector& Velocity, float InDamage)
{
	Damage = InDamage;
	ProjectileMovement->Velocity = Velocity;
}

void AGrenadeProjectile::Explode()
{
	TArray<AActor*> Ignored;
	Ignored.Add(this);
	Ignored.Add(GetOwner());
	UGameplayStatics::ApplyRadialDamage(
		this, Damage, GetActorLocation(), ExplosionRadius, nullptr, Ignored, this, GetInstigatorController(), true);
	UE_LOG(LogGoneWrong, Log, TEXT("Grenade exploded at %s (r=%.0f dmg=%.0f)"), *GetActorLocation().ToCompactString(), ExplosionRadius, Damage);
	Destroy();
}
