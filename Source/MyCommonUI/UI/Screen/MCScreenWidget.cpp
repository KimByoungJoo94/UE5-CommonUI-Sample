#include "UI/Screen/MCScreenWidget.h"
#include "CommonActivatableWidgetSwitcher.h"
#include "CommonButtonBase.h"
#include "CommonInputModeTypes.h"
#include "Components/HorizontalBox.h"
#include "Config/MCGameConfig.h"
#include "Engine/EngineBaseTypes.h"
#include "Groups/CommonButtonGroupBase.h"
#include "Input/CommonUIInputTypes.h"
#include "MyCommonUI.h"

UMCScreenWidget::UMCScreenWidget(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer)
{
	bIsBackHandler = true;
	bAutoRestoreFocus = true;
}

TOptional<FUIInputConfig> UMCScreenWidget::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

void UMCScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (TabButtonContainer == nullptr || PanelSwitcher == nullptr)
	{
		return;
	}

	TArray<UCommonButtonBase*> TabButtonArray;
	for (UWidget* Child : TabButtonContainer->GetAllChildren())
	{
		if (UCommonButtonBase* TabButton = Cast<UCommonButtonBase>(Child))
		{
			TabButtonArray.Add(TabButton);
		}
	}

	const int32 PanelCount = PanelSwitcher->GetChildrenCount();
	if (TabButtonArray.IsEmpty() || TabButtonArray.Num() != PanelCount)
	{	
		UE_LOG(LogMyCommonUI, Warning, TEXT("TabButtonArray.IsEmpty() || TabButtonArray.Num() != PanelCount"));
		return;
	}

	TabButtonGroup = NewObject<UCommonButtonGroupBase>(this);
	for (UCommonButtonBase* TabButton : TabButtonArray)
	{
		TabButton->SetIsFocusable(false);
		TabButton->SetIsSelectable(true);
		TabButton->SetIsToggleable(false);
		TabButton->SetIsSelected(false, false);
		TabButtonGroup->AddWidget(TabButton);
	}

	TabButtonGroup->NativeOnSelectedButtonBaseChanged.AddUObject(this, &ThisClass::OnTabSelectionChanged);
	PanelSwitcher->OnTransitioningChanged.AddUObject(this, &ThisClass::OnPanelTransitioningChanged);
	TabButtonGroup->SelectButtonAtIndex(0, false);
	TabButtonGroup->SetSelectionRequired(true);

	const UMCGameConfig* GameConfig = GetDefault<UMCGameConfig>();
	const FDataTableRowHandle& PreviousTabAction = GameConfig->PreviousTabAction;
	if (PreviousTabAction.IsNull() == false)
	{
		PreviousTabActionHandle = RegisterUIActionBinding(
			FBindUIActionArgs(PreviousTabAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::OnPreviousTabAction)));
	}

	const FDataTableRowHandle& NextTabAction = GameConfig->NextTabAction;
	if (NextTabAction.IsNull() == false)
	{
		NextTabActionHandle = RegisterUIActionBinding(
			FBindUIActionArgs(NextTabAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::OnNextTabAction)));
	}
}

void UMCScreenWidget::NativeDestruct()
{
	PreviousTabActionHandle.Unregister();
	NextTabActionHandle.Unregister();

	if (PanelSwitcher)
	{
		PanelSwitcher->OnTransitioningChanged.RemoveAll(this);
	}

	if (TabButtonGroup)
	{
		TabButtonGroup->NativeOnSelectedButtonBaseChanged.RemoveAll(this);
		TabButtonGroup->RemoveAll();
		TabButtonGroup = nullptr;
	}

	Super::NativeDestruct();
}

UWidget* UMCScreenWidget::NativeGetDesiredFocusTarget() const
{
	if (PanelSwitcher)
	{
		const UCommonActivatableWidget* ActivePanel = Cast<UCommonActivatableWidget>(PanelSwitcher->GetActiveWidget());
		if (ActivePanel && ActivePanel->IsActivated())
		{
			return ActivePanel->GetDesiredFocusTarget();
		}
	}

	return Super::NativeGetDesiredFocusTarget();
}

void UMCScreenWidget::OnTabSelectionChanged(UCommonButtonBase* InSelectedButton, int32 InTabIndex)
{
	if (InSelectedButton && PanelSwitcher && PanelSwitcher->GetChildAt(InTabIndex))
	{
		PanelSwitcher->SetActiveWidgetIndex(InTabIndex);
	}
}

void UMCScreenWidget::OnPanelTransitioningChanged(bool bIsTransitioning)
{
	if (bIsTransitioning || IsActivated() == false || PanelSwitcher == nullptr)
	{
		return;
	}

	const UCommonActivatableWidget* ActivePanel = Cast<UCommonActivatableWidget>(PanelSwitcher->GetActiveWidget());
	APlayerController* OwningPlayer = GetOwningPlayer();
	if (ActivePanel == nullptr || ActivePanel->IsActivated() == false || OwningPlayer == nullptr)
	{
		return;
	}

	if (UWidget* FocusTarget = ActivePanel->GetDesiredFocusTarget())
	{
		FocusTarget->SetUserFocus(OwningPlayer);
	}
}

void UMCScreenWidget::OnPreviousTabAction()
{
	if (TabButtonGroup)
	{
		TabButtonGroup->SelectPreviousButton();
	}
}

void UMCScreenWidget::OnNextTabAction()
{
	if (TabButtonGroup)
	{
		TabButtonGroup->SelectNextButton();
	}
}
