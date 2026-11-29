#include "World/CloneBankSubsystem.h"
#include "Character/GoneWrongCharacter.h"
#include "World/WorldDeltaSaveSubsystem.h"
#include "GoneWrong.h"

bool UCloneBankSubsystem::TryRecordClone(AGoneWrongCharacter* Character)
{
	if (!Character)
	{
		return false;
	}

	FString Reason;
	if (!Character->SpendNanitePercent(RecordCostPercent, Reason))
	{
		UE_LOG(LogGoneWrong, Warning, TEXT("Clone record failed: %s"), *Reason);
		return false;
	}

	FCloneRecording Rec;
	Rec.NaniteLoad = Character->GetNaniteLoad();
	Rec.SomaMeleeBonus = Character->GetSomaMeleeBonus();
	Rec.RecordedAt = FDateTime::UtcNow();
	Rec.Note = Reason;
	Recordings.Add(Rec);

	while (Recordings.Num() > MaxBackupSlots)
	{
		Recordings.RemoveAt(0);
	}

	// Flush world delta forward at record time (does not rewind on restore).
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UWorldDeltaSaveSubsystem* Delta = GI->GetSubsystem<UWorldDeltaSaveSubsystem>())
		{
			Delta->SaveWorldDelta();
		}
	}

	UE_LOG(LogGoneWrong, Log, TEXT("Clone recorded (%d/%d). %s"), Recordings.Num(), MaxBackupSlots, *Reason);
	return true;
}

bool UCloneBankSubsystem::RestoreLatestClone(AGoneWrongCharacter* Character)
{
	if (!Character || Recordings.Num() == 0)
	{
		UE_LOG(LogGoneWrong, Warning, TEXT("No clone available to restore."));
		return false;
	}

	const FCloneRecording& Rec = Recordings.Last();
	// World delta intentionally NOT rolled back — load current forward delta first.
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UWorldDeltaSaveSubsystem* Delta = GI->GetSubsystem<UWorldDeltaSaveSubsystem>())
		{
			Delta->LoadWorldDelta();
		}
	}

	Character->AddNaniteLoad(Rec.NaniteLoad - Character->GetNaniteLoad());
	Character->ApplySomaBuff(Rec.SomaMeleeBonus);
	UE_LOG(LogGoneWrong, Log, TEXT("Clone restored. World delta remains forward."));
	return true;
}
