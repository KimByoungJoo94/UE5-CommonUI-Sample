#include "UI/List/MCSettingListItem_Choice.h"
#include "Data/DataTable/MCSettingTableRowData.h"
#include "Input/NavigationReply.h"
#include "MyCommonUI.h"
#include "Settings/MCGameUserSettings.h"

UMCSettingListItem_Choice::UMCSettingListItem_Choice()
{
	SetShouldUseFallbackDefaultInputAction(false);
}

void UMCSettingListItem_Choice::NativeConstruct()
{
	Super::NativeConstruct();

	if (UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
	{
		UserSettings->OnSettingChanged.RemoveAll(this);
		UserSettings->OnSettingChanged.AddUObject(this, &ThisClass::OnUserSettingChanged);
	}
}

void UMCSettingListItem_Choice::NativeDestruct()
{
	if (UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
	{
		UserSettings->OnSettingChanged.RemoveAll(this);
	}

	Super::NativeDestruct();
}

FNavigationReply UMCSettingListItem_Choice::NativeOnNavigation(const FGeometry& MyGeometry, const FNavigationEvent& InNavigationEvent, const FNavigationReply& InDefaultReply)
{
	const EUINavigation NavigationType = InNavigationEvent.GetNavigationType();
	if (NavigationType == EUINavigation::Left && StepOption(-1))
	{
		return FNavigationReply::Stop();
	}

	if (NavigationType == EUINavigation::Right && StepOption(1))
	{
		return FNavigationReply::Stop();
	}

	return Super::NativeOnNavigation(MyGeometry, InNavigationEvent, InDefaultReply);
}

void UMCSettingListItem_Choice::UpdateSettingItem()
{
	const FMCSettingChoiceParam* ChoiceParam = GetChoiceParam();
	RebuildOptions(ChoiceParam);
	RefreshSelection(ChoiceParam);
}

void UMCSettingListItem_Choice::RefreshSelection(const FMCSettingChoiceParam* InChoiceParam)
{
	if (InChoiceParam == nullptr || InChoiceParam->OptionArray.IsEmpty())
	{
		SelectedOptionIndex = INDEX_NONE;
		UpdateOptionSelection(nullptr, SelectedOptionIndex);
		return;
	}

	SelectedOptionIndex = InChoiceParam->OptionArray.IsValidIndex(InChoiceParam->DefaultOptionIndex)
		? InChoiceParam->DefaultOptionIndex
		: 0;

	FGameplayTag SavedOptionTag;
	const FGameplayTag SettingTag = GetSettingTag();
	const UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get();
	if (SettingTag.IsValid() && UserSettings && UserSettings->TryGetChoiceSetting(SettingTag, SavedOptionTag))
	{
		const int32 SavedOptionIndex = InChoiceParam->OptionArray.IndexOfByPredicate(
			[&SavedOptionTag](const FMCSettingChoiceOption& Option)
			{
				return Option.OptionTag.MatchesTagExact(SavedOptionTag);
			});
		if (SavedOptionIndex != INDEX_NONE)
		{
			SelectedOptionIndex = SavedOptionIndex;
		}
	}

	UpdateOptionSelection(&InChoiceParam->OptionArray[SelectedOptionIndex], SelectedOptionIndex);
}

const FMCSettingChoiceParam* UMCSettingListItem_Choice::GetChoiceParam() const
{
	const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData();
	if (SettingTableRowData == nullptr)
	{
		return nullptr;
	}

	switch (SettingTableRowData->EntryType)
	{
	case EMCSettingEntryType::StepperChoice:
	case EMCSettingEntryType::SegmentedChoice:
		return &SettingTableRowData->ChoiceParam;
	default:
		return nullptr;
	}
}

bool UMCSettingListItem_Choice::StepOption(int32 InDirection)
{
	const FMCSettingChoiceParam* ChoiceParam = GetChoiceParam();
	if (ChoiceParam == nullptr || ChoiceParam->OptionArray.IsValidIndex(SelectedOptionIndex) == false)
	{
		return false;
	}

	const int32 NextOptionIndex = FMath::Clamp(SelectedOptionIndex + InDirection, 0, ChoiceParam->OptionArray.Num() - 1);
	ApplyOptionSelection(*ChoiceParam, NextOptionIndex);
	return true;
}

void UMCSettingListItem_Choice::SelectOption(int32 InOptionIndex)
{
	if (const FMCSettingChoiceParam* ChoiceParam = GetChoiceParam())
	{
		ApplyOptionSelection(*ChoiceParam, InOptionIndex);
	}
}

void UMCSettingListItem_Choice::ApplyOptionSelection(const FMCSettingChoiceParam& InChoiceParam, int32 InOptionIndex)
{
	if (InOptionIndex == SelectedOptionIndex || InChoiceParam.OptionArray.IsValidIndex(InOptionIndex) == false)
	{
		return;
	}

	SelectedOptionIndex = InOptionIndex;
	const FMCSettingChoiceOption& SelectedOption = InChoiceParam.OptionArray[SelectedOptionIndex];
	UpdateOptionSelection(&SelectedOption, SelectedOptionIndex);

	if (UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
	{
		const FGameplayTag SettingTag = GetSettingTag();
		if (UserSettings->TrySetChoiceSetting(SettingTag, SelectedOption.OptionTag) == false)
		{
			RefreshSelection(&InChoiceParam);
			UE_LOG(LogMyCommonUI, Warning, TEXT("선택 설정 저장 실패 [%s / %s]"), *SettingTableRowName.ToString(), *SettingTag.ToString());
		}
	}
}

void UMCSettingListItem_Choice::OnUserSettingChanged(FGameplayTag InSettingTag)
{
	const FGameplayTag SettingTag = GetSettingTag();
	if (InSettingTag.IsValid() && SettingTag.IsValid() && InSettingTag.MatchesTagExact(SettingTag))
	{
		RefreshSelection(GetChoiceParam());
	}
}
