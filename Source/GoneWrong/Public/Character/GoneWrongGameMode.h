#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GoneWrongGameMode.generated.h"

UCLASS()
class GONEWRONG_API AGoneWrongGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGoneWrongGameMode();

	virtual void BeginPlay() override;
};
