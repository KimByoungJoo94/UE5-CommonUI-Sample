#pragma once

#include "GameFramework/GameModeBase.h"
#include "MCTitleGameMode.generated.h"

UCLASS()
class MYCOMMONUI_API AMCTitleGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMCTitleGameMode();

protected:
	virtual void HandleStartingNewPlayer_Implementation(APlayerController* InNewPlayer) override;
};
