#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "World/ParcelActor.h"
#include "WorldDeltaSaveSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FParcelDeltaRecord
{
	GENERATED_BODY()

	UPROPERTY(SaveGame, BlueprintReadWrite)
	FName ParcelId;

	UPROPERTY(SaveGame, BlueprintReadWrite)
	EParcelState State = EParcelState::Contested;
};

USTRUCT(BlueprintType)
struct FWorldDeltaSaveData
{
	GENERATED_BODY()

	UPROPERTY(SaveGame, BlueprintReadWrite)
	TArray<FParcelDeltaRecord> Parcels;

	UPROPERTY(SaveGame, BlueprintReadWrite)
	int32 SaveVersion = 1;
};

/**
 * World Delta Save stub — persists parcel state only (never whole World Partition).
 * Death must leave this layer forward; Clone Bank restores the player separately.
 *
 * Clone-save economy note (Phase 0):
 * - Recording costs proposed 10% of current nanite load (see CloneBankSubsystem).
 * - Skilled play → fewer recordings → more nanites for Soma/drones.
 * - Do NOT merge clone blobs into this delta; keep layers paired but separate.
 */
UCLASS()
class GONEWRONG_API UWorldDeltaSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "WorldDelta")
	bool SaveWorldDelta(const FString& SlotName = TEXT("WorldDelta_Phase0"));

	UFUNCTION(BlueprintCallable, Category = "WorldDelta")
	bool LoadWorldDelta(const FString& SlotName = TEXT("WorldDelta_Phase0"));

	UFUNCTION(BlueprintCallable, Category = "WorldDelta")
	void CaptureFromWorld(UWorld* World);

	UFUNCTION(BlueprintCallable, Category = "WorldDelta")
	void ApplyToWorld(UWorld* World);

	UFUNCTION(BlueprintPure, Category = "WorldDelta")
	const FWorldDeltaSaveData& GetCachedDelta() const { return CachedDelta; }

protected:
	UPROPERTY()
	FWorldDeltaSaveData CachedDelta;

	static FString SlotPath(const FString& SlotName);
};
