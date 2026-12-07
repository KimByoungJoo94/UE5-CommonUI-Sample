#include "UI/List/MCSettingListItem_StepperChoice.h"
#include "CommonTextBlock.h"
#include "Data/DataTable/MCSettingTableRowData.h"

void UMCSettingListItem_StepperChoice::NativeConstruct()
{
	Super::NativeConstruct();

	BindStepButton(PreviousOptionButton, -1);
	BindStepButton(NextOptionButton, 1);
}

void UMCSettingListItem_StepperChoice::NativeDestruct()
{
	if (PreviousOptionButton)
	{
		PreviousOptionButton->OnClicked().RemoveAll(this);
	}

	if (NextOptionButton)
	{
		NextOptionButton->OnClicked().RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UMCSettingListItem_StepperChoice::BindStepButton(UCommonButtonBase* InButton, int32 InDirection)
{
	if (InButton)
	{
		InButton->SetIsFocusable(false);
		InButton->SetShouldUseFallbackDefaultInputAction(false);
		InButton->OnClicked().RemoveAll(this);
		InButton->OnClicked().AddUObject(this, &ThisClass::OnStepButtonClicked, InDirection);
	}
}

void UMCSettingListItem_StepperChoice::OnStepButtonClicked(int32 InDirection)
{
	SelectAndFocusSettingItem();
	StepOption(InDirection);
}

void UMCSettingListItem_StepperChoice::UpdateOptionSelection(const FMCSettingChoiceOption* InSelectedOption, int32)
{
	if (ValueText)
	{
		ValueText->SetText(InSelectedOption ? InSelectedOption->Label : FText::GetEmpty());
	}
}
