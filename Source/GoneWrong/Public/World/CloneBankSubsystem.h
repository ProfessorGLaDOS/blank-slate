#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CloneBankSubsystem.generated.h"

class AGoneWrongCharacter;

USTRUCT(BlueprintType)
struct FCloneRecording
{
	GENERATED_BODY()

	UPROPERTY(SaveGame, BlueprintReadWrite)
	float NaniteLoad = 0.f;

	UPROPERTY(SaveGame, BlueprintReadWrite)
	float SomaMeleeBonus = 0.f;

	UPROPERTY(SaveGame, BlueprintReadWrite)
	FDateTime RecordedAt;

	UPROPERTY(SaveGame, BlueprintReadWrite)
	FString Note;
};

/**
 * Diegetic nanite clone bank (player layer only).
 *
 * Economy (proposed, pending user lock):
 * - Create recording: spend X% of current nanite load (proposed X=10).
 * - Keep N backups (proposed N=3); rotate cheap/free.
 * - On death: World Delta stays at death moment; restore applies a clone onto that world.
 * - Skill loop: better play → fewer recordings → lower save-tax → more power for combat/drones.
 */
UCLASS()
class GONEWRONG_API UCloneBankSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Clone")
	float RecordCostPercent = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Clone")
	int32 MaxBackupSlots = 3;

	UFUNCTION(BlueprintCallable, Category = "Clone")
	bool TryRecordClone(AGoneWrongCharacter* Character);

	UFUNCTION(BlueprintCallable, Category = "Clone")
	bool RestoreLatestClone(AGoneWrongCharacter* Character);

	UFUNCTION(BlueprintPure, Category = "Clone")
	int32 GetRecordingCount() const { return Recordings.Num(); }

protected:
	UPROPERTY()
	TArray<FCloneRecording> Recordings;
};
