#pragma once

#include "Math/IntPoint.h"
#include "Templates/SharedPointer.h"
#include "UI/Modal/MCPopupWidget.h"

class SWindow;
class UMCRootLayout;
class UObject;
class UUserWidget;

class FMCHelper
{
public:
	static UMCRootLayout* GetRootLayout(const UObject* InWorldContextObject);
	static UMCPopupWidget* ShowPopup(const UObject* InWorldContextObject, FName InPopupRowName, FOnPopupResult InOnPopupResult);
	static void FocusWidgetOnMouseHover(UUserWidget* InWidget);
	static TSharedPtr<SWindow> GetDisplayGameWindow();
	static FIntPoint DecodeDisplayResolution(int32 InValue);
};
