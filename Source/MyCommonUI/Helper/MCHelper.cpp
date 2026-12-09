#include "Helper/MCHelper.h"
#include "Blueprint/UserWidget.h"
#include "CommonInputSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "HAL/PlatformProperties.h"
#include "Misc/CoreMisc.h"
#include "Widgets/SWindow.h"
#include "MyCommonUIPlayerController.h"
#include "UI/MCRootLayout.h"

UMCRootLayout* FMCHelper::GetRootLayout(const UObject* InWorldContextObject)
{
	if (InWorldContextObject == nullptr)
	{
		return nullptr;
	}

	if (const AMyCommonUIPlayerController* PlayerController = Cast<AMyCommonUIPlayerController>(InWorldContextObject))
	{
		return PlayerController->GetRootLayout();
	}

	if (const UUserWidget* UserWidget = Cast<UUserWidget>(InWorldContextObject))
	{
		if (const AMyCommonUIPlayerController* PlayerController = UserWidget->GetOwningPlayer<AMyCommonUIPlayerController>())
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

UMCPopupWidget* FMCHelper::ShowPopup(const UObject* InWorldContextObject, FName InPopupRowName, FOnPopupResult InOnPopupResult)
{
	UMCRootLayout* RootLayout = GetRootLayout(InWorldContextObject);
	return RootLayout ? RootLayout->PushPopup(InPopupRowName, MoveTemp(InOnPopupResult)) : nullptr;
}

void FMCHelper::FocusWidgetOnMouseHover(UUserWidget* InWidget)
{
	if (InWidget == nullptr)
	{
		return;
	}

	const UCommonInputSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UCommonInputSubsystem>(InWidget->GetOwningLocalPlayer());
	if (InputSubsystem && InputSubsystem->GetCurrentInputType() == ECommonInputType::MouseAndKeyboard
		&& InputSubsystem->GetIsGamepadSimulatedClick() == false)
	{
		if (APlayerController* OwningPlayer = InWidget->GetOwningPlayer())
		{
			if (InWidget->HasUserFocus(OwningPlayer) == false && InWidget->HasUserFocusedDescendants(OwningPlayer) == false)
			{
				InWidget->SetUserFocus(OwningPlayer);
			}
		}
	}
}

TSharedPtr<SWindow> FMCHelper::GetDisplayGameWindow()
{
	if (IsRunningGame() == false || FPlatformProperties::SupportsWindowedMode() == false
		|| FPlatformProperties::HasFixedResolution() || GEngine == nullptr || GEngine->GameViewport == nullptr)
	{
		return nullptr;
	}

	const TSharedPtr<SWindow> GameWindow = GEngine->GameViewport->GetWindow();
	return GameWindow.IsValid() && GameWindow->GetNativeWindow().IsValid() ? GameWindow : nullptr;
}

FIntPoint FMCHelper::DecodeDisplayResolution(int32 InValue)
{
	return FIntPoint(static_cast<uint32>(InValue) >> 16, InValue & 0xffff);
}
