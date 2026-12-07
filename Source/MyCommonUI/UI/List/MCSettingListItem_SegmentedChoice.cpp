#include "UI/List/MCSettingListItem_SegmentedChoice.h"
#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateColorBrush.h"
#include "CommonTextBlock.h"
#include "Components/Border.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Data/DataTable/MCSettingTableRowData.h"

void UMCSettingListItem_SegmentedChoice::RebuildOptions(const FMCSettingChoiceParam* InChoiceParam)
{
	if (OptionBox == nullptr || WidgetTree == nullptr)
	{
		return;
	}

	OptionBox->ClearChildren();
	if (InChoiceParam == nullptr)
	{
		return;
	}

	for (const FMCSettingChoiceOption& Option : InChoiceParam->OptionArray)
	{
		UCommonTextBlock* OptionText = WidgetTree->ConstructWidget<UCommonTextBlock>();
		if (OptionTextStyle)
		{
			OptionText->SetStyle(OptionTextStyle);
		}
		OptionText->SetText(Option.Label);
		OptionText->SetJustification(ETextJustify::Center);

		UBorder* OptionBorder = WidgetTree->ConstructWidget<UBorder>();
		OptionBorder->SetVisibility(ESlateVisibility::HitTestInvisible);
		OptionBorder->SetBrush(FSlateColorBrush(FLinearColor::White));
		OptionBorder->SetPadding(FMargin(10.0f, 4.0f));
		OptionBorder->SetHorizontalAlignment(HAlign_Center);
		OptionBorder->SetVerticalAlignment(VAlign_Center);
		OptionBorder->SetContent(OptionText);

		UHorizontalBoxSlot* OptionSlot = OptionBox->AddChildToHorizontalBox(OptionBorder);
		OptionSlot->SetPadding(FMargin(2.0f, 0.0f));
	}
}

void UMCSettingListItem_SegmentedChoice::UpdateOptionSelection(const FMCSettingChoiceOption*, int32 InSelectedOptionIndex)
{
	if (OptionBox == nullptr)
	{
		return;
	}

	for (int32 OptionIndex = 0; OptionIndex < OptionBox->GetChildrenCount(); ++OptionIndex)
	{
		if (UBorder* OptionBorder = Cast<UBorder>(OptionBox->GetChildAt(OptionIndex)))
		{
			OptionBorder->SetBrushColor(OptionIndex == InSelectedOptionIndex ? SelectedOptionColor : UnselectedOptionColor);
		}
	}
}
