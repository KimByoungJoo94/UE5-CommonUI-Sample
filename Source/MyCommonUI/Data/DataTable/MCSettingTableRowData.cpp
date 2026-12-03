#include "Data/DataTable/MCSettingTableRowData.h"

#if WITH_EDITOR
#include "Math/UnrealMathUtility.h"
#include "Misc/DataValidation.h"

EDataValidationResult FMCSettingTableRowData::IsDataValid(FDataValidationContext& Context) const
{
	if (EntryType != EMCSettingEntryType::Slider)
	{
		return FTableRowBase::IsDataValid(Context);
	}

	if (FMath::IsFinite(SliderParam.MinValue) == false || FMath::IsFinite(SliderParam.MaxValue) == false
		|| FMath::IsFinite(SliderParam.StepSize) == false || FMath::IsFinite(SliderParam.DefaultValue) == false)
	{
		Context.AddError(NSLOCTEXT("MCSettingTableRowData", "NonFiniteSliderValue", "Slider values must be finite."));
		return EDataValidationResult::Invalid;
	}

	if (SliderParam.MinValue >= SliderParam.MaxValue || SliderParam.StepSize <= 0.0f
		|| SliderParam.DefaultValue < SliderParam.MinValue || SliderParam.DefaultValue > SliderParam.MaxValue)
	{
		Context.AddError(NSLOCTEXT("MCSettingTableRowData", "InvalidSliderRange", "A slider needs Min Value < Max Value, a positive Step Size, and a Default Value within the range."));
		return EDataValidationResult::Invalid;
	}

	return EDataValidationResult::Valid;
}
#endif
