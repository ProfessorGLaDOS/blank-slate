#include "Greybox/ChicagoGreyboxWorld.h"
#include "World/ParcelActor.h"
#include "AI/UndeadCharacter.h"
#include "Nanite/NanitePickup.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "GameFramework/PlayerStart.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "GoneWrong.h"

AChicagoGreyboxWorld::AChicagoGreyboxWorld()
{
	PrimaryActorTick.bCanEverTick = false;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		CubeMesh = Cube.Object;
	}
}

void AChicagoGreyboxWorld::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

void AChicagoGreyboxWorld::BeginPlay()
{
	Super::BeginPlay();
	if (SpawnedActors.Num() == 0)
	{
		RebuildGreybox();
	}
}

void AChicagoGreyboxWorld::ClearSpawned()
{
	for (AActor* A : SpawnedActors)
	{
		if (IsValid(A))
		{
			A->Destroy();
		}
	}
	SpawnedActors.Reset();
}

AActor* AChicagoGreyboxWorld::SpawnBox(const FVector& Location, const FVector& Scale, const FRotator& Rot)
{
	UWorld* World = GetWorld();
	if (!World || !CubeMesh)
	{
		return nullptr;
	}

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AStaticMeshActor* Box = World->SpawnActor<AStaticMeshActor>(Location, Rot, Params);
	if (!Box)
	{
		return nullptr;
	}
	UStaticMeshComponent* Comp = Box->GetStaticMeshComponent();
	Comp->SetMobility(EComponentMobility::Stationary);
	Comp->SetStaticMesh(CubeMesh);
	Comp->SetWorldScale3D(Scale);
	Comp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SpawnedActors.Add(Box);
	return Box;
}

void AChicagoGreyboxWorld::RebuildGreybox()
{
	ClearSpawned();

	const FVector FootholdOrigin = GetActorLocation();
	BuildFoothold(FootholdOrigin);

	// Corridor runs north from foothold toward Loop (compressed Chicago N–S).
	const float GridExtent = BlockSizeCm * FootholdBlocksXY;
	const FVector CorridorStart = FootholdOrigin + FVector(GridExtent * 0.5f, GridExtent * 0.5f, 0.f);
	const FVector LoopOrigin = CorridorStart + FVector(0.f, BlockSizeCm * 4.f, 0.f);
	BuildCorridor(CorridorStart, LoopOrigin);
	BuildLoopStub(LoopOrigin);

	const FVector MedicalOrigin = LoopOrigin + FVector(-BlockSizeCm * 2.5f, BlockSizeCm * 0.5f, 0.f);
	BuildMedicalStub(MedicalOrigin);

	UE_LOG(LogGoneWrong, Log,
		TEXT("Chicago greybox rebuilt: Foothold %dx%d @ %s | Loop @ %s | Medical @ %s"),
		FootholdBlocksXY, FootholdBlocksXY, *FootholdOrigin.ToCompactString(),
		*LoopOrigin.ToCompactString(), *MedicalOrigin.ToCompactString());
}

void AChicagoGreyboxWorld::BuildFoothold(const FVector& Origin)
{
	// Ground plane under grid
	SpawnBox(Origin + FVector(BlockSizeCm * FootholdBlocksXY * 0.5f, BlockSizeCm * FootholdBlocksXY * 0.5f, -50.f),
		FVector(FootholdBlocksXY * 8.f, FootholdBlocksXY * 8.f, 0.1f));

	for (int32 X = 0; X < FootholdBlocksXY; ++X)
	{
		for (int32 Y = 0; Y < FootholdBlocksXY; ++Y)
		{
			const FVector BlockCenter = Origin + FVector((X + 0.5f) * BlockSizeCm, (Y + 0.5f) * BlockSizeCm, 0.f);

			// Street ribbon (low slab)
			SpawnBox(BlockCenter + FVector(0.f, 0.f, 5.f), FVector(7.5f, 7.5f, 0.05f));

			// Low-rise bungalow / two-flat proxies on alternating lots
			if ((X + Y) % 2 == 0)
			{
				const float H = 1.2f + (X % 3) * 0.3f;
				SpawnBox(BlockCenter + FVector(1500.f, 1500.f, H * 50.f), FVector(2.5f, 2.0f, H));
			}
			else if ((X * 3 + Y) % 5 == 0)
			{
				// Vacant lot — skip structure
			}
			else
			{
				SpawnBox(BlockCenter + FVector(-1200.f, 800.f, 80.f), FVector(2.0f, 2.2f, 1.6f));
			}
		}
	}

	// Safehouse + clone recorder (center-south)
	const FVector Safehouse = Origin + FVector(BlockSizeCm * 2.5f, BlockSizeCm * 1.0f, 0.f);
	SpawnBox(Safehouse + FVector(0.f, 0.f, 150.f), FVector(3.5f, 3.0f, 3.0f));
	SpawnBox(Safehouse + FVector(250.f, 0.f, 100.f), FVector(0.6f, 0.6f, 2.0f)); // recorder pillar
	SpawnPlayerStart(Safehouse + FVector(-300.f, 0.f, 100.f));

	// Mutable demo parcel (World Delta target)
	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters Params;
		Params.Owner = this;
		AParcelActor* Parcel = World->SpawnActor<AParcelActor>(
			AParcelActor::StaticClass(),
			Safehouse + FVector(BlockSizeCm, 0.f, 50.f),
			FRotator::ZeroRotator,
			Params);
		if (Parcel)
		{
			Parcel->ParcelId = TEXT("SS_Foothold_SafehouseAdjacent");
			Parcel->ParcelState = EParcelState::Contested;
			SpawnedActors.Add(Parcel);
		}

		ANanitePickup* Pickup = World->SpawnActor<ANanitePickup>(
			ANanitePickup::StaticClass(),
			Safehouse + FVector(400.f, 400.f, 60.f),
			FRotator::ZeroRotator,
			Params);
		if (Pickup)
		{
			SpawnedActors.Add(Pickup);
		}
	}

	SpawnUndeadCluster(Origin + FVector(BlockSizeCm * 3.5f, BlockSizeCm * 3.5f, 100.f), FootholdUndeadCount, false, BlockSizeCm * 1.2f);
}

void AChicagoGreyboxWorld::BuildCorridor(const FVector& From, const FVector& To)
{
	const FVector Mid = (From + To) * 0.5f;
	const FVector Delta = To - From;
	const float Len = Delta.Size2D();
	const float Yaw = FMath::RadiansToDegrees(FMath::Atan2(Delta.Y, Delta.X));
	// Dan Ryan / river corridor strip — flat road + barriers
	SpawnBox(Mid + FVector(0.f, 0.f, 10.f), FVector(Len / 100.f, 2.5f, 0.08f), FRotator(0.f, Yaw, 0.f));
	SpawnBox(Mid + FVector(0.f, 180.f, 80.f), FVector(Len / 100.f, 0.15f, 1.2f), FRotator(0.f, Yaw, 0.f));
	SpawnBox(Mid + FVector(0.f, -180.f, 80.f), FVector(Len / 100.f, 0.15f, 1.2f), FRotator(0.f, Yaw, 0.f));
	SpawnUndeadCluster(Mid + FVector(0.f, 0.f, 100.f), 2, false, 600.f);
}

void AChicagoGreyboxWorld::BuildLoopStub(const FVector& Origin)
{
	// Street canyon floor
	SpawnBox(Origin + FVector(0.f, 0.f, -40.f), FVector(12.f, 12.f, 0.1f));
	// Mid-rise / tower wing proxies (heavy nanite district — NO Chaos; static only)
	SpawnBox(Origin + FVector(-2000.f, -1500.f, 1200.f), FVector(4.f, 4.f, 24.f));
	SpawnBox(Origin + FVector(2200.f, -1000.f, 900.f), FVector(3.5f, 3.5f, 18.f));
	SpawnBox(Origin + FVector(0.f, 2000.f, 700.f), FVector(5.f, 3.f, 14.f));
	// Optional L-track stub
	SpawnBox(Origin + FVector(0.f, -2500.f, 600.f), FVector(10.f, 0.4f, 0.3f));
	SpawnBox(Origin + FVector(-3000.f, -2500.f, 400.f), FVector(0.5f, 0.5f, 8.f));
	SpawnBox(Origin + FVector(3000.f, -2500.f, 400.f), FVector(0.5f, 0.5f, 8.f));

	if (UWorld* World = GetWorld())
	{
		ANanitePickup* HeavyLoot = World->SpawnActor<ANanitePickup>(
			ANanitePickup::StaticClass(), Origin + FVector(0.f, 0.f, 80.f), FRotator::ZeroRotator);
		if (HeavyLoot)
		{
			HeavyLoot->NaniteGrant = 25.f;
			HeavyLoot->SomaBonus = 0.45f;
			SpawnedActors.Add(HeavyLoot);
		}
	}

	SpawnUndeadCluster(Origin + FVector(0.f, 0.f, 100.f), LoopUndeadCount, true, 1800.f);
}

void AChicagoGreyboxWorld::BuildMedicalStub(const FVector& Origin)
{
	SpawnBox(Origin + FVector(0.f, 0.f, -40.f), FVector(8.f, 10.f, 0.1f));
	// Connected wing interiors (exterior shells for Phase 0)
	SpawnBox(Origin + FVector(-800.f, 0.f, 400.f), FVector(5.f, 3.5f, 8.f));
	SpawnBox(Origin + FVector(900.f, 200.f, 350.f), FVector(4.f, 4.f, 7.f));
	SpawnBox(Origin + FVector(0.f, 0.f, 200.f), FVector(1.5f, 1.5f, 4.f)); // link hall

	SpawnUndeadCluster(Origin + FVector(0.f, 0.f, 100.f), MedicalUndeadCount, true, 1200.f);
}

void AChicagoGreyboxWorld::SpawnUndeadCluster(const FVector& Center, int32 Count, bool bHeavy, float Radius)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	int32 Existing = 0;
	for (AActor* A : SpawnedActors)
	{
		if (Cast<AUndeadCharacter>(A))
		{
			++Existing;
		}
	}

	const int32 ToSpawn = FMath::Min(Count, MaxSimulatedUndead - Existing);
	for (int32 i = 0; i < ToSpawn; ++i)
	{
		const float Ang = (2.f * PI * i) / FMath::Max(1, ToSpawn);
		const FVector Pos = Center + FVector(FMath::Cos(Ang) * Radius * 0.5f, FMath::Sin(Ang) * Radius * 0.5f, 0.f);
		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		AUndeadCharacter* Undead = World->SpawnActor<AUndeadCharacter>(AUndeadCharacter::StaticClass(), Pos, FRotator::ZeroRotator, Params);
		if (Undead)
		{
			Undead->bHeavyEnclaveSpawn = bHeavy;
			SpawnedActors.Add(Undead);
		}
	}
}

void AChicagoGreyboxWorld::SpawnPlayerStart(const FVector& Location)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	FActorSpawnParameters Params;
	Params.Owner = this;
	APlayerStart* PS = World->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), Location, FRotator::ZeroRotator, Params);
	if (PS)
	{
		SpawnedActors.Add(PS);
	}
}
