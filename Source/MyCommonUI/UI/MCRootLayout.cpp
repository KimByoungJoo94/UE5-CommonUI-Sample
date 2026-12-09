#include "UI/MCRootLayout.h"
#include "Blueprint/UserWidget.h"
#include "CommonInputModeTypes.h"
#include "Engine/Engine.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/World.h"
#include "MyCommonUIPlayerController.h"
#include "UI/Menu/MCPauseMenuWidget.h"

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
	if (ModalStack && ModalStack->GetNumWidgets() > 0)
	{
		return;
	}

	if (WidgetStack && SettingsScreenClass)
	{
		const TArray<UCommonActivatableWidget*>& WidgetArray = WidgetStack->GetWidgetList();
		if (WidgetArray.IsEmpty() || WidgetArray.Last()->IsA(SettingsScreenClass) == false)
		{
			WidgetStack->AddWidget(SettingsScreenClass);
		}
	}
}

void UMCRootLayout::OpenPauseMenu()
{
	if (ModalStack && ModalStack->GetNumWidgets() > 0)
	{
		return;
	}

	if (WidgetStack && PauseMenuClass && WidgetStack->GetNumWidgets() == 0)
	{
		WidgetStack->AddWidget(PauseMenuClass);
	}
}
