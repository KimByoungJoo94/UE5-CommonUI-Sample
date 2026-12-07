#include "UI/List/MCSettingListItem_SegmentedChoice.h"
#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateColorBrush.h"
#include "CommonTextBlock.h"
#include "Components/ButtonSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/ScaleBox.h"
#include "Data/DataTable/MCSettingTableRowData.h"

UMCSettingChoiceOptionButton::UMCSettingChoiceOptionButton()
{
	InitIsFocusable(false);
	SetClickMethod(EButtonClickMethod::PreciseClick);
}

void UMCSettingChoiceOptionButton::SetClickHandler(FSimpleDelegate InClickHandler)
{
	ClickHandler = MoveTemp(InClickHandler);
	OnClicked.AddUniqueDynamic(this, &ThisClass::HandleClicked);
}

void UMCSettingChoiceOptionButton::HandleClicked()
{
	ClickHandler.ExecuteIfBound();
}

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

	const FSlateColorBrush OptionBrush(FLinearColor::White);
	const FButtonStyle OptionStyle = FButtonStyle()
		.SetNormal(OptionBrush)
		.SetHovered(OptionBrush)
		.SetPressed(OptionBrush)
		.SetNormalPadding(FMargin(0.0f))
		.SetPressedPadding(FMargin(0.0f));

	for (int32 OptionIndex = 0; OptionIndex < InChoiceParam->OptionArray.Num(); ++OptionIndex)
	{
		const FMCSettingChoiceOption& Option = InChoiceParam->OptionArray[OptionIndex];
		UCommonTextBlock* OptionText = WidgetTree->ConstructWidget<UCommonTextBlock>();
		if (OptionTextStyle)
		{
			OptionText->SetStyle(OptionTextStyle);
		}
		OptionText->SetText(Option.Label);
		OptionText->SetJustification(ETextJustify::Center);

		UScaleBox* OptionTextBox = WidgetTree->ConstructWidget<UScaleBox>();
		OptionTextBox->SetStretch(EStretch::ScaleToFit);
		OptionTextBox->SetStretchDirection(EStretchDirection::DownOnly);
		OptionTextBox->SetVisibility(ESlateVisibility::HitTestInvisible);
		OptionTextBox->SetContent(OptionText);

		UMCSettingChoiceOptionButton* OptionButton = WidgetTree->ConstructWidget<UMCSettingChoiceOptionButton>();
		OptionButton->SetStyle(OptionStyle);
		OptionButton->SetClickHandler(FSimpleDelegate::CreateUObject(this, &ThisClass::OnOptionButtonClicked, OptionIndex));

		UButtonSlot* ButtonSlot = CastChecked<UButtonSlot>(OptionButton->SetContent(OptionTextBox));
		ButtonSlot->SetPadding(FMargin(10.0f, 4.0f));
		ButtonSlot->SetHorizontalAlignment(HAlign_Fill);

		UHorizontalBoxSlot* OptionSlot = OptionBox->AddChildToHorizontalBox(OptionButton);
		OptionSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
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
		if (UMCSettingChoiceOptionButton* OptionButton = Cast<UMCSettingChoiceOptionButton>(OptionBox->GetChildAt(OptionIndex)))
		{
			OptionButton->SetBackgroundColor(OptionIndex == InSelectedOptionIndex ? SelectedOptionColor : UnselectedOptionColor);
		}
	}
}

void UMCSettingListItem_SegmentedChoice::OnOptionButtonClicked(int32 InOptionIndex)
{
	SelectAndFocusSettingItem();
	SelectOption(InOptionIndex);
}
