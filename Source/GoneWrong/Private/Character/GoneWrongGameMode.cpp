#include "Character/GoneWrongGameMode.h"
#include "Character/GoneWrongCharacter.h"
#include "Greybox/ChicagoGreyboxWorld.h"
#include "Combat/KnifeWeapon.h"
#include "Combat/GunWeapon.h"
#include "Combat/GrenadeWeapon.h"
#include "EngineUtils.h"
#include "GoneWrong.h"

AGoneWrongGameMode::AGoneWrongGameMode()
{
	DefaultPawnClass = AGoneWrongCharacter::StaticClass();
}

void AGoneWrongGameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	bool bHasGreybox = false;
	for (TActorIterator<AChicagoGreyboxWorld> It(World); It; ++It)
	{
		bHasGreybox = true;
		break;
	}

	if (!bHasGreybox)
	{
		FActorSpawnParameters Params;
		Params.Name = TEXT("ChicagoGreyboxWorld_Auto");
		AChicagoGreyboxWorld* Greybox = World->SpawnActor<AChicagoGreyboxWorld>(
			AChicagoGreyboxWorld::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
		if (Greybox)
		{
			Greybox->RebuildGreybox();
			UE_LOG(LogGoneWrong, Log, TEXT("Auto-spawned Chicago greybox (no map actor found)."));
		}
	}

	// Ensure default pawn has weapon class defaults if using CDO path
	if (AGoneWrongCharacter* CDO = Cast<AGoneWrongCharacter>(DefaultPawnClass->GetDefaultObject()))
	{
		// Runtime pawns copy from BP or CDO; set on CDO for stub play without BPs.
	}
}
