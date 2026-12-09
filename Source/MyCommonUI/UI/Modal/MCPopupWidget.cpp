#include "UI/Modal/MCPopupWidget.h"
#include "CommonInputModeTypes.h"
#include "CommonInputSettings.h"
#include "CommonTextBlock.h"
#include "Components/HorizontalBox.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/GameInstance.h"
#include "ICommonInputModule.h"
#include "Input/CommonUIInputTypes.h"
#include "Data/DataTable/MCPopupTableRowData.h"
#include "Helper/MCGameplayTags.h"
#include "Helper/MCHelper.h"
#include "MyCommonUI.h"
#include "Subsystem/MCGameDataSubsystem.h"
#include "UI/Parts/MCHoldProgressButton.h"

UMCPopupWidget::UMCPopupWidget(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer)
{
	bBlocksWidgetStackInput = true;
	bIsBackHandler = true;
	bIsBackActionDisplayedInActionBar = true;
	bAutoRestoreFocus = true;
}

TOptional<FUIInputConfig> UMCPopupWidget::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

void UMCPopupWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	const FDataTableRowHandle ConfirmAction = ICommonInputModule::GetSettings().GetDefaultClickAction();
	if (ConfirmAction.IsNull() == false)
	{
		// Slate handles confirmation on the focused button. This binding exposes its prompt to the action bar.
		FBindUIActionArgs ConfirmActionArgs(ConfirmAction, true, FSimpleDelegate::CreateLambda([] {}));
		ConfirmActionArgs.bConsumeInput = false;
		RegisterUIActionBinding(ConfirmActionArgs);
	}
}

bool UMCPopupWidget::InitializePopup(FName InPopupRowName, FOnPopupResult InOnPopupResult)
{
	OnPopupResult.Unbind();

	const UMCGameDataSubsystem* GameDataSubsystem = UGameInstance::GetSubsystem<UMCGameDataSubsystem>(GetGameInstance());
	const FMCPopupTableRowData* PopupRowData = GameDataSubsystem
		? GameDataSubsystem->GetDataRow<FMCPopupTableRowData>(InPopupRowName) : nullptr;
	if (PopupRowData == nullptr || PopupRowData->ButtonDataArray.IsEmpty() || PopupButtonClass == nullptr)
	{
		return false;
	}

	DefaultFocusButton = nullptr;
	QuestionTextBlock->SetText(PopupRowData->QuestionText);
	ButtonContainer->ClearChildren();

	for (const FMCPopupButtonData& PopupButtonData : PopupRowData->ButtonDataArray)
	{
		if (PopupButtonData.PopupResultTag.IsValid() == false)
		{
			UE_LOG(LogMyCommonUI, Warning, TEXT("Popup row '%s' has a button without a result tag."), *InPopupRowName.ToString());
			return false;
		}

		UMCHoldProgressButton* PopupButton = CreateWidget<UMCHoldProgressButton>(this, PopupButtonClass);
		if (PopupButton == nullptr)
		{
			return false;
		}

		PopupButton->SetLabelText(PopupButtonData.LabelText);
		PopupButton->SetRequiresHold(PopupButtonData.bRequiresHold);
		PopupButton->OnClicked().AddUObject(this, &ThisClass::HandlePopupResult, PopupButtonData.PopupResultTag);
		PopupButton->OnHovered().AddStatic(&FMCHelper::FocusWidgetOnMouseHover, static_cast<UUserWidget*>(PopupButton));
		ButtonContainer->AddChildToHorizontalBox(PopupButton);

		if (DefaultFocusButton == nullptr || PopupButtonData.PopupResultTag.MatchesTagExact(MCGameplayTags::PopupResultCancel))
		{
			DefaultFocusButton = PopupButton;
		}
	}

	OnPopupResult = MoveTemp(InOnPopupResult);
	return true;
}

bool UMCPopupWidget::NativeOnHandleBackAction()
{
	HandlePopupResult(MCGameplayTags::PopupResultCancel);
	return true;
}

UWidget* UMCPopupWidget::NativeGetDesiredFocusTarget() const
{
	return DefaultFocusButton;
}

void UMCPopupWidget::HandlePopupResult(FGameplayTag InPopupResultTag)
{
	if (IsActivated() == false)
	{
		return;
	}

	FOnPopupResult OnPopupResultCallback = MoveTemp(OnPopupResult);
	OnPopupResult.Unbind();
	DeactivateWidget();
	OnPopupResultCallback.ExecuteIfBound(InPopupResultTag);
}
