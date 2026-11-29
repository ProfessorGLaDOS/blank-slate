#include "Nanite/NanitePickup.h"
#include "Character/GoneWrongCharacter.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GoneWrong.h"

ANanitePickup::ANanitePickup()
{
	PrimaryActorTick.bCanEverTick = false;

	OverlapSphere = CreateDefaultSubobject<USphereComponent>(TEXT("OverlapSphere"));
	OverlapSphere->InitSphereRadius(80.f);
	OverlapSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	SetRootComponent(OverlapSphere);

	Visual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Visual"));
	Visual->SetupAttachment(OverlapSphere);
	Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Visual->SetRelativeScale3D(FVector(0.4f));
}

void ANanitePickup::BeginPlay()
{
	Super::BeginPlay();
	OverlapSphere->OnComponentBeginOverlap.AddDynamic(this, &ANanitePickup::OnOverlap);
}

void ANanitePickup::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AGoneWrongCharacter* Player = Cast<AGoneWrongCharacter>(OtherActor))
	{
		Player->AddNaniteLoad(NaniteGrant);
		Player->ApplySomaBuff(SomaBonus);
		UE_LOG(LogGoneWrong, Log, TEXT("Nanite pickup: +%.0f load, Soma +%.0f%%"), NaniteGrant, SomaBonus * 100.f);
		Destroy();
	}
}
