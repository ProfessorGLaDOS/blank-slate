#include "World/WorldDeltaSaveSubsystem.h"
#include "World/ParcelActor.h"
#include "EngineUtils.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "GoneWrong.h"

void UWorldDeltaSaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogGoneWrong, Log, TEXT("WorldDeltaSaveSubsystem ready (delta-only; no full WP dump)."));
}

FString UWorldDeltaSaveSubsystem::SlotPath(const FString& SlotName)
{
	return FPaths::ProjectSavedDir() / TEXT("SaveGames") / (SlotName + TEXT(".gwd"));
}

void UWorldDeltaSaveSubsystem::CaptureFromWorld(UWorld* World)
{
	CachedDelta.Parcels.Reset();
	if (!World)
	{
		return;
	}
	for (TActorIterator<AParcelActor> It(World); It; ++It)
	{
		FParcelDeltaRecord Rec;
		Rec.ParcelId = It->ParcelId;
		Rec.State = It->ParcelState;
		CachedDelta.Parcels.Add(Rec);
	}
}

void UWorldDeltaSaveSubsystem::ApplyToWorld(UWorld* World)
{
	if (!World)
	{
		return;
	}
	TMap<FName, EParcelState> Lookup;
	for (const FParcelDeltaRecord& Rec : CachedDelta.Parcels)
	{
		Lookup.Add(Rec.ParcelId, Rec.State);
	}
	for (TActorIterator<AParcelActor> It(World); It; ++It)
	{
		if (const EParcelState* Found = Lookup.Find(It->ParcelId))
		{
			It->SetParcelState(*Found);
		}
	}
}

bool UWorldDeltaSaveSubsystem::SaveWorldDelta(const FString& SlotName)
{
	if (UWorld* World = GetWorld())
	{
		CaptureFromWorld(World);
	}

	// Simple text stub — Phase 1 can move to USaveGame / binary without changing the API.
	FString Body = FString::Printf(TEXT("version=%d\n"), CachedDelta.SaveVersion);
	for (const FParcelDeltaRecord& Rec : CachedDelta.Parcels)
	{
		Body += FString::Printf(TEXT("%s=%d\n"), *Rec.ParcelId.ToString(), static_cast<int32>(Rec.State));
	}

	const FString Path = SlotPath(SlotName);
	IFileManager::Get().MakeDirectory(*FPaths::GetPath(Path), true);
	const bool bOk = FFileHelper::SaveStringToFile(Body, *Path);
	UE_LOG(LogGoneWrong, Log, TEXT("WorldDelta save %s (%d parcels) → %s"),
		bOk ? TEXT("OK") : TEXT("FAIL"), CachedDelta.Parcels.Num(), *Path);
	return bOk;
}

bool UWorldDeltaSaveSubsystem::LoadWorldDelta(const FString& SlotName)
{
	FString Body;
	const FString Path = SlotPath(SlotName);
	if (!FFileHelper::LoadFileToString(Body, *Path))
	{
		UE_LOG(LogGoneWrong, Warning, TEXT("WorldDelta load miss: %s"), *Path);
		return false;
	}

	CachedDelta.Parcels.Reset();
	TArray<FString> Lines;
	Body.ParseIntoArrayLines(Lines);
	for (const FString& Line : Lines)
	{
		FString Key, Val;
		if (!Line.Split(TEXT("="), &Key, &Val))
		{
			continue;
		}
		if (Key == TEXT("version"))
		{
			CachedDelta.SaveVersion = FCString::Atoi(*Val);
			continue;
		}
		FParcelDeltaRecord Rec;
		Rec.ParcelId = FName(*Key);
		Rec.State = static_cast<EParcelState>(FCString::Atoi(*Val));
		CachedDelta.Parcels.Add(Rec);
	}

	if (UWorld* World = GetWorld())
	{
		ApplyToWorld(World);
	}
	UE_LOG(LogGoneWrong, Log, TEXT("WorldDelta loaded %d parcels from %s"), CachedDelta.Parcels.Num(), *Path);
	return true;
}
