#include "Helper/MCHelper.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "HAL/PlatformProperties.h"
#include "Misc/CoreMisc.h"
#include "Widgets/SWindow.h"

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
