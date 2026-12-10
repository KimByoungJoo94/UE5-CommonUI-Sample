#include "UI/MCRootLayout.h"
#include "Blueprint/UserWidget.h"
#include "CommonInputModeTypes.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/GameInstance.h"
#include "Input/CommonUIActionRouterBase.h"
#include "Data/DataTable/MCPopupTableRowData.h"
#include "Subsystem/MCGameDataSubsystem.h"
#include "UI/Menu/MCPauseMenuWidget.h"
#include "UI/Menu/MCTitleMenuWidget.h"
#include "UI/Modal/MCModalWidget.h"

void UMCRootLayout::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (ModalStack)
	{
		ModalStack->OnDisplayedWidgetChanged().AddUObject(this, &ThisClass::OnDisplayedModalWidgetChanged);
		OnDisplayedModalWidgetChanged(ModalStack->GetActiveWidget());
	}
}

void UMCRootLayout::OnDisplayedModalWidgetChanged(UCommonActivatableWidget* InDisplayedModalWidget)
{
	if (WidgetStack == nullptr)
	{
		return;
	}

	const UMCModalWidget* ModalWidget = Cast<UMCModalWidget>(InDisplayedModalWidget);
	if (ModalWidget && ModalWidget->ShouldBlockWidgetStackInput())
	{
		if (WidgetStackEnabledBeforeModal.IsSet() == false)
		{
			WidgetStackEnabledBeforeModal = WidgetStack->GetIsEnabled();
			WidgetStack->SetIsEnabled(false);
		}
	}
	else if (WidgetStackEnabledBeforeModal.IsSet())
	{
		const bool bRestoreWidgetStackEnabled = WidgetStackEnabledBeforeModal.GetValue();
		WidgetStackEnabledBeforeModal.Reset();
		WidgetStack->SetIsEnabled(bRestoreWidgetStackEnabled);

		if (bRestoreWidgetStackEnabled && WidgetStack->GetActiveWidget())
		{
			if (UCommonUIActionRouterBase* ActionRouter = UCommonUIActionRouterBase::Get(*this))
			{
				ActionRouter->RefreshActiveRootFocus();
			}
		}
	}
}

bool UMCRootLayout::ShouldBlockWidgetStackPush() const
{
	if (WidgetStackEnabledBeforeModal.IsSet())
	{
		return true;
	}

	// Existing modal widgets, such as key capture, retain their original push guard.
	return ModalStack && ModalStack->GetNumWidgets() > 0 && Cast<UMCModalWidget>(ModalStack->GetActiveWidget()) == nullptr;
}

TOptional<FUIInputConfig> UMCRootLayout::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Game, EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown);
}

void UMCRootLayout::PushSettingsScreen()
{
	if (ShouldBlockWidgetStackPush())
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

void UMCRootLayout::PushPauseMenu()
{
	if (ShouldBlockWidgetStackPush())
	{
		return;
	}

	if (WidgetStack && PauseMenuClass && WidgetStack->GetNumWidgets() == 0)
	{
		WidgetStack->AddWidget(PauseMenuClass);
	}
}

void UMCRootLayout::PushTitleMenu()
{
	WBP_PlayerHUD->SetVisibility(ESlateVisibility::Collapsed);

	if (ShouldBlockWidgetStackPush())
	{
		return;
	}

	if (WidgetStack && TitleMenuClass && WidgetStack->GetNumWidgets() == 0)
	{
		WidgetStack->AddWidget(TitleMenuClass);
	}
}

UMCPopupWidget* UMCRootLayout::PushPopup(FName InPopupRowName, FOnPopupResult InOnPopupResult)
{
	if (ModalStack == nullptr || InPopupRowName.IsNone())
	{
		return nullptr;
	}

	const UMCGameDataSubsystem* GameDataSubsystem = UGameInstance::GetSubsystem<UMCGameDataSubsystem>(GetGameInstance());
	const FMCPopupTableRowData* PopupRowData = GameDataSubsystem
		? GameDataSubsystem->GetDataRow<FMCPopupTableRowData>(InPopupRowName) : nullptr;
	if (PopupRowData == nullptr || PopupRowData->PopupWidgetClass == nullptr)
	{
		return nullptr;
	}

	UMCPopupWidget* PopupWidget = CreateWidget<UMCPopupWidget>(this, PopupRowData->PopupWidgetClass);
	if (PopupWidget == nullptr || PopupWidget->InitializePopup(InPopupRowName, MoveTemp(InOnPopupResult)) == false)
	{
		return nullptr;
	}

	ModalStack->AddWidgetInstance(*PopupWidget);
	return PopupWidget;
}
