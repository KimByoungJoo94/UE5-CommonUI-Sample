#include "Data/DataTable/MCSettingTableRowData.h"

#if WITH_EDITOR
#include "Containers/Set.h"
#include "Math/UnrealMathUtility.h"
#include "Misc/DataValidation.h"
#include "Settings/MCGameUserSettings.h"

EDataValidationResult FMCSettingTableRowData::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult ValidationResult = EDataValidationResult::Valid;
	const UMCGameUserSettings* DefaultSettings = GetDefault<UMCGameUserSettings>();

	switch (EntryType)
	{
	case EMCSettingEntryType::KeyBinding:
		break;

	case EMCSettingEntryType::Slider:
	{
		if (SettingTag.IsValid() == false)
		{
			Context.AddError(NSLOCTEXT("MCSettingTableRowData", "MissingSliderSettingTag", "A slider setting requires a valid SettingTag."));
			ValidationResult = EDataValidationResult::Invalid;
		}
		else if (DefaultSettings && DefaultSettings->HasFloatSetting(SettingTag) == false)
		{
			Context.AddError(FText::Format(
				NSLOCTEXT("MCSettingTableRowData", "UnregisteredFloatSettingTag", "SettingTag '{0}' is not registered as a float setting in UMCGameUserSettings."),
				FText::FromName(SettingTag.GetTagName())));
			ValidationResult = EDataValidationResult::Invalid;
		}

		if (FMath::IsFinite(SliderParam.MinValue) == false || FMath::IsFinite(SliderParam.MaxValue) == false
			|| FMath::IsFinite(SliderParam.StepSize) == false || FMath::IsFinite(SliderParam.DefaultValue) == false)
		{
			Context.AddError(NSLOCTEXT("MCSettingTableRowData", "NonFiniteSliderValue", "Slider values must be finite."));
			ValidationResult = EDataValidationResult::Invalid;
		}
		else if (SliderParam.MinValue >= SliderParam.MaxValue || SliderParam.StepSize <= 0.0f
			|| SliderParam.DefaultValue < SliderParam.MinValue || SliderParam.DefaultValue > SliderParam.MaxValue)
		{
			Context.AddError(NSLOCTEXT("MCSettingTableRowData", "InvalidSliderRange", "A slider needs Min Value < Max Value, a positive Step Size, and a Default Value within the range."));
			ValidationResult = EDataValidationResult::Invalid;
		}

		break;
	}

	case EMCSettingEntryType::StepperChoice:
	case EMCSettingEntryType::SegmentedChoice:
	{
		if (SettingTag.IsValid() == false)
		{
			Context.AddError(NSLOCTEXT("MCSettingTableRowData", "MissingChoiceSettingTag", "A choice setting requires a valid SettingTag."));
			ValidationResult = EDataValidationResult::Invalid;
		}
		else if (DefaultSettings && DefaultSettings->HasChoiceSetting(SettingTag) == false)
		{
			Context.AddError(FText::Format(
				NSLOCTEXT("MCSettingTableRowData", "UnregisteredChoiceSettingTag", "SettingTag '{0}' is not registered as a choice setting in UMCGameUserSettings."),
				FText::FromName(SettingTag.GetTagName())));
			ValidationResult = EDataValidationResult::Invalid;
		}

		if (ChoiceParam.OptionArray.Num() < 2)
		{
			Context.AddError(NSLOCTEXT("MCSettingTableRowData", "TooFewChoiceOptions", "A choice needs at least two options."));
			ValidationResult = EDataValidationResult::Invalid;
			break;
		}

		TSet<FGameplayTag> OptionTagSet;
		OptionTagSet.Reserve(ChoiceParam.OptionArray.Num());
		for (const FMCSettingChoiceOption& Option : ChoiceParam.OptionArray)
		{
			if (Option.OptionTag.IsValid() == false)
			{
				Context.AddError(NSLOCTEXT("MCSettingTableRowData", "InvalidChoiceOptionTag", "Every choice option requires a valid OptionTag."));
				ValidationResult = EDataValidationResult::Invalid;
				break;
			}

			if (OptionTagSet.Contains(Option.OptionTag))
			{
				Context.AddError(FText::Format(
					NSLOCTEXT("MCSettingTableRowData", "DuplicateChoiceOptionTag", "Choice OptionTag '{0}' is used by more than one option."),
					FText::FromName(Option.OptionTag.GetTagName())));
				ValidationResult = EDataValidationResult::Invalid;
				break;
			}

			OptionTagSet.Add(Option.OptionTag);
		}

		if (ValidationResult == EDataValidationResult::Valid && ChoiceParam.OptionArray.IsValidIndex(ChoiceParam.DefaultOptionIndex) == false)
		{
			Context.AddError(NSLOCTEXT("MCSettingTableRowData", "InvalidDefaultChoiceOptionIndex", "DefaultOptionIndex must be a valid index in OptionArray."));
			ValidationResult = EDataValidationResult::Invalid;
		}

		break;
	}

	default:
		ValidationResult = FTableRowBase::IsDataValid(Context);
		break;
	}

	return ValidationResult;
}
#endif
