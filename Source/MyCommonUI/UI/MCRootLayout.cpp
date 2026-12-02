#include "UI/MCRootLayout.h"
#include "Blueprint/UserWidget.h"
#include "CommonInputModeTypes.h"
#include "Engine/Engine.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/World.h"
#include "MyCommonUIPlayerController.h"

UMCRootLayout* UMCRootLayout::Get(const UObject* InWorldContextObject)
{
	if (InWorldContextObject == nullptr)
	{
		return nullptr;
	}

	if (const UUserWidget* Widget = Cast<UUserWidget>(InWorldContextObject))
	{
		if (const AMyCommonUIPlayerController* PlayerController = Widget->GetOwningPlayer<AMyCommonUIPlayerController>())
		{
			return PlayerController->GetRootLayout();
		}
	}

	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(InWorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
	if (World == nullptr)
	{
		return nullptr;
	}

	const AMyCommonUIPlayerController* PlayerController = World->GetFirstPlayerController<AMyCommonUIPlayerController>();
	return PlayerController ? PlayerController->GetRootLayout() : nullptr;
}

TOptional<FUIInputConfig> UMCRootLayout::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Game, EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown);
}

void UMCRootLayout::OpenSettingsScreen()
{
	const bool bHasActiveModal = ModalStack && ModalStack->GetActiveWidget() != nullptr;
	if (bHasActiveModal)
	{
		return;
	}

	if (ScreenStack && SettingsScreenClass && ScreenStack->GetActiveWidget() == nullptr)
	{
		ScreenStack->AddWidget(SettingsScreenClass);
	}
}
