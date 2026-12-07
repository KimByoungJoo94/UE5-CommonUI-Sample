#include "Data/DataTable/MCSettingTableRowData.h"

#if WITH_EDITOR
#include "Containers/Set.h"
#include "Math/UnrealMathUtility.h"
#include "Misc/DataValidation.h"

EDataValidationResult FMCSettingTableRowData::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult ValidationResult = EDataValidationResult::Valid;

	switch (EntryType)
	{
	case EMCSettingEntryType::KeyBinding:
		break;

	case EMCSettingEntryType::Slider:
	{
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
		if (ChoiceParam.OptionArray.Num() < 2)
		{
			Context.AddError(NSLOCTEXT("MCSettingTableRowData", "TooFewChoiceOptions", "A choice needs at least two options."));
			ValidationResult = EDataValidationResult::Invalid;
			break;
		}

		TSet<int32> OptionValueSet;
		OptionValueSet.Reserve(ChoiceParam.OptionArray.Num());
		for (const FMCSettingChoiceOption& Option : ChoiceParam.OptionArray)
		{
			if (OptionValueSet.Contains(Option.Value))
			{
				Context.AddError(FText::Format(NSLOCTEXT("MCSettingTableRowData", "DuplicateChoiceValue", "Choice value {0} is used by more than one option."), Option.Value));
				ValidationResult = EDataValidationResult::Invalid;
				break;
			}

			OptionValueSet.Add(Option.Value);
		}

		if (ValidationResult == EDataValidationResult::Valid && OptionValueSet.Contains(ChoiceParam.DefaultValue) == false)
		{
			Context.AddError(NSLOCTEXT("MCSettingTableRowData", "MissingDefaultChoiceValue", "The default choice value must match an option value."));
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
