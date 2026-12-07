#include "UI/List/MCSettingListItem_StepperChoice.h"
#include "CommonTextBlock.h"
#include "Data/DataTable/MCSettingTableRowData.h"

void UMCSettingListItem_StepperChoice::UpdateOptionSelection(const FMCSettingChoiceOption* InSelectedOption, int32)
{
	if (ValueText)
	{
		ValueText->SetText(InSelectedOption ? InSelectedOption->Label : FText::GetEmpty());
	}
}
