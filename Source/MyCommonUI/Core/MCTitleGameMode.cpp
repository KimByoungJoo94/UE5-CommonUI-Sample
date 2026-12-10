#include "MCTitleGameMode.h"
#include "MyCommonUIPlayerController.h"

AMCTitleGameMode::AMCTitleGameMode()
{
	DefaultPawnClass = nullptr;
	SpectatorClass = nullptr;
	HUDClass = nullptr;
	bStartPlayersAsSpectators = true;
}

void AMCTitleGameMode::HandleStartingNewPlayer_Implementation(APlayerController* InNewPlayer)
{
	Super::HandleStartingNewPlayer_Implementation(InNewPlayer);

	if (AMyCommonUIPlayerController* PlayerController = Cast<AMyCommonUIPlayerController>(InNewPlayer))
	{
		PlayerController->PushTitleMenu();
	}
}
