#include "World/ParcelActor.h"
#include "Character/GoneWrongCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GoneWrong.h"

AParcelActor::AParcelActor()
{
	PrimaryActorTick.bCanEverTick = false;

	GroundProxy = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GroundProxy"));
	SetRootComponent(GroundProxy);
	GroundProxy->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GroundProxy->SetRelativeScale3D(FVector(4.f, 4.f, 0.1f));

	StructureProxy = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StructureProxy"));
	StructureProxy->SetupAttachment(GroundProxy);
	StructureProxy->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	StructureProxy->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
	StructureProxy->SetRelativeScale3D(FVector(1.5f, 1.5f, 1.5f));

	InteractVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractVolume"));
	InteractVolume->SetupAttachment(GroundProxy);
	InteractVolume->SetBoxExtent(FVector(250.f, 250.f, 200.f));
	InteractVolume->SetRelativeLocation(FVector(0.f, 0.f, 200.f));
	InteractVolume->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		GroundProxy->SetStaticMesh(Cube.Object);
		StructureProxy->SetStaticMesh(Cube.Object);
	}
}

void AParcelActor::BeginPlay()
{
	Super::BeginPlay();
	RefreshVisuals();
	InteractVolume->OnComponentBeginOverlap.AddDynamic(this, &AParcelActor::OnInteractOverlap);
}

void AParcelActor::SetParcelState(EParcelState NewState)
{
	ParcelState = NewState;
	RefreshVisuals();
	UE_LOG(LogGoneWrong, Log, TEXT("Parcel %s → %s"), *ParcelId.ToString(), *GetStateLabel());
}

void AParcelActor::AdvanceTowardFortified()
{
	switch (ParcelState)
	{
	case EParcelState::Contested: SetParcelState(EParcelState::Cleared); break;
	case EParcelState::Cleared: SetParcelState(EParcelState::Fortified); break;
	case EParcelState::Damaged: SetParcelState(EParcelState::Cleared); break;
	default: break;
	}
}

FString AParcelActor::GetStateLabel() const
{
	switch (ParcelState)
	{
	case EParcelState::Contested: return TEXT("Contested");
	case EParcelState::Cleared: return TEXT("Cleared");
	case EParcelState::Fortified: return TEXT("Fortified");
	case EParcelState::CivicWorkshop: return TEXT("CivicWorkshop");
	case EParcelState::Damaged: return TEXT("Damaged");
	default: return TEXT("Unknown");
	}
}

void AParcelActor::OnInteractOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<AGoneWrongCharacter>(OtherActor))
	{
		// Phase 0: walking onto the demo parcel advances Contested → Cleared → Fortified.
		AdvanceTowardFortified();
	}
}

void AParcelActor::RefreshVisuals()
{
	// Scale / tint proxies stand in for Level Instance swaps (Phase 1).
	switch (ParcelState)
	{
	case EParcelState::Contested:
		StructureProxy->SetRelativeScale3D(FVector(1.2f, 1.2f, 0.8f));
		StructureProxy->SetVisibility(true);
		break;
	case EParcelState::Cleared:
		StructureProxy->SetRelativeScale3D(FVector(0.6f, 0.6f, 0.3f));
		break;
	case EParcelState::Fortified:
		StructureProxy->SetRelativeScale3D(FVector(1.8f, 1.8f, 2.0f));
		break;
	case EParcelState::CivicWorkshop:
		StructureProxy->SetRelativeScale3D(FVector(2.0f, 2.0f, 1.4f));
		break;
	case EParcelState::Damaged:
		StructureProxy->SetRelativeScale3D(FVector(1.0f, 1.0f, 0.5f));
		break;
	}
}
