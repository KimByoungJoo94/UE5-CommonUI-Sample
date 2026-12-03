#include "UI/List/MCSettingListItem_Slider.h"
#include "CommonTextBlock.h"
#include "Components/ListView.h"
#include "Components/Slider.h"
#include "Data/DataTable/MCSettingTableRowData.h"
#include "GameFramework/PlayerController.h"
#include "Input/NavigationReply.h"
#include "MyCommonUI.h"
#include "Settings/MCGameUserSettings.h"
#include "Templates/UnrealTemplate.h"

UMCSettingListItem_Slider::UMCSettingListItem_Slider()
{
	SetShouldUseFallbackDefaultInputAction(false);
}

void UMCSettingListItem_Slider::NativeConstruct()
{
	Super::NativeConstruct();

	BindUserSettingsDelegate();

	if (ValueSlider)
	{
		ValueSlider->IsFocusable = false;
		ValueSlider->OnValueChanged.RemoveDynamic(this, &ThisClass::OnSliderValueChanged);
		ValueSlider->OnValueChanged.AddDynamic(this, &ThisClass::OnSliderValueChanged);
		ValueSlider->OnMouseCaptureBegin.RemoveDynamic(this, &ThisClass::OnSliderMouseCaptureBegin);
		ValueSlider->OnMouseCaptureBegin.AddDynamic(this, &ThisClass::OnSliderMouseCaptureBegin);
	}
}

void UMCSettingListItem_Slider::NativeDestruct()
{
	UnbindUserSettingsDelegate();

	if (ValueSlider)
	{
		ValueSlider->OnValueChanged.RemoveDynamic(this, &ThisClass::OnSliderValueChanged);
		ValueSlider->OnMouseCaptureBegin.RemoveDynamic(this, &ThisClass::OnSliderMouseCaptureBegin);
	}

	Super::NativeDestruct();
}

FNavigationReply UMCSettingListItem_Slider::NativeOnNavigation(const FGeometry& MyGeometry, const FNavigationEvent& InNavigationEvent, const FNavigationReply& InDefaultReply)
{
	const EUINavigation NavigationType = InNavigationEvent.GetNavigationType();
	if (NavigationType == EUINavigation::Left)
	{
		StepValue(-1);
		return FNavigationReply::Stop();
	}

	if (NavigationType == EUINavigation::Right)
	{
		StepValue(1);
		return FNavigationReply::Stop();
	}

	return Super::NativeOnNavigation(MyGeometry, InNavigationEvent, InDefaultReply);
}

void UMCSettingListItem_Slider::UpdateSettingItem()
{
	const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData();
	if (SettingTableRowData == nullptr || SettingTableRowData->EntryType != EMCSettingEntryType::Slider)
	{
		if (ValueSlider)
		{
			ValueSlider->SetIsEnabled(false);
		}

		if (ValueText)
		{
			ValueText->SetText(FText::GetEmpty());
		}

		return;
	}

	const FMCSettingSliderParam& SliderParam = SettingTableRowData->SliderParam;
	if (ValueSlider)
	{
		const TGuardValue<bool> GuardUpdatingSlider(bUpdatingSlider, true);
		ValueSlider->SetIsEnabled(true);
		ValueSlider->SetMinValue(SliderParam.MinValue);
		ValueSlider->SetMaxValue(SliderParam.MaxValue);
		ValueSlider->SetStepSize(SliderParam.StepSize);
		ValueSlider->MouseUsesStep = true;
	}

	float InitialValue = SliderParam.DefaultValue;
	if (const UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
	{
		UserSettings->TryGetFloatSetting(SettingTableRowName, InitialValue);
	}

	ApplySliderValue(InitialValue, false);
}

void UMCSettingListItem_Slider::BindUserSettingsDelegate()
{
	if (UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
	{
		UserSettings->OnSettingChanged.RemoveAll(this);
		UserSettings->OnSettingChanged.AddUObject(this, &ThisClass::OnUserSettingChanged);
	}
}

void UMCSettingListItem_Slider::UnbindUserSettingsDelegate()
{
	if (UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
	{
		UserSettings->OnSettingChanged.RemoveAll(this);
	}
}

void UMCSettingListItem_Slider::StepValue(int32 InDirection)
{
	const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData();
	if (SettingTableRowData == nullptr || SettingTableRowData->EntryType != EMCSettingEntryType::Slider)
	{
		return;
	}

	const float StepSize = SettingTableRowData->SliderParam.StepSize;
	if (StepSize <= 0.0f)
	{
		return;
	}

	ApplySliderValue(CurrentValue + (StepSize * static_cast<float>(InDirection)), true);
}

void UMCSettingListItem_Slider::ApplySliderValue(float InRawValue, bool bInNotifyChange)
{
	const float NewValue = SnapAndClampValue(InRawValue);
	const bool bChanged = FMath::IsNearlyEqual(CurrentValue, NewValue) == false;
	CurrentValue = NewValue;

	if (ValueSlider)
	{
		const TGuardValue<bool> GuardUpdatingSlider(bUpdatingSlider, true);
		ValueSlider->SetValue(CurrentValue);
	}

	UpdateValueText(CurrentValue);

	if (bInNotifyChange && bChanged)
	{
		if (UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
		{
			if (UserSettings->TrySetFloatSetting(SettingTableRowName, CurrentValue) == false)
			{
				UE_LOG(LogMyCommonUI, Warning, TEXT("슬라이더 설정 반영 실패 [%s]: 일치하는 Config float 프로퍼티가 없습니다."), *SettingTableRowName.ToString());
			}
		}
	}
}

float UMCSettingListItem_Slider::SnapAndClampValue(float InRawValue) const
{
	const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData();
	if (SettingTableRowData == nullptr || SettingTableRowData->EntryType != EMCSettingEntryType::Slider)
	{
		return InRawValue;
	}

	const FMCSettingSliderParam& SliderParam = SettingTableRowData->SliderParam;
	if (SliderParam.MinValue >= SliderParam.MaxValue)
	{
		return SliderParam.MinValue;
	}

	const float ClampedValue = FMath::Clamp(InRawValue, SliderParam.MinValue, SliderParam.MaxValue);
	if (SliderParam.StepSize <= 0.0f)
	{
		return ClampedValue;
	}

	const float StepCount = FMath::RoundToFloat((ClampedValue - SliderParam.MinValue) / SliderParam.StepSize);
	return FMath::Clamp(SliderParam.MinValue + (StepCount * SliderParam.StepSize), SliderParam.MinValue, SliderParam.MaxValue);
}

void UMCSettingListItem_Slider::UpdateValueText(float InValue) const
{
	if (ValueText == nullptr)
	{
		return;
	}

	int32 FractionalDigits = 2;
	if (const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData())
	{
		const float StepSize = SettingTableRowData->SliderParam.StepSize;
		if (StepSize >= 1.0f && FMath::IsNearlyZero(FMath::Frac(StepSize)))
		{
			FractionalDigits = 0;
		}
	}

	FNumberFormattingOptions NumberFormat;
	NumberFormat.MinimumFractionalDigits = FractionalDigits;
	NumberFormat.MaximumFractionalDigits = FractionalDigits;
	ValueText->SetText(FText::AsNumber(InValue, &NumberFormat));
}

void UMCSettingListItem_Slider::OnSliderValueChanged(float InValue)
{
	if (bUpdatingSlider)
	{
		return;
	}

	ApplySliderValue(InValue, true);
}

void UMCSettingListItem_Slider::OnSliderMouseCaptureBegin()
{
	if (UListView* OwningListView = Cast<UListView>(GetOwningListView()))
	{
		if (UObject* ListItem = GetListItem())
		{
			OwningListView->SetSelectedItem(ListItem);
		}
	}

	if (APlayerController* OwningPlayer = GetOwningPlayer())
	{
		SetUserFocus(OwningPlayer);
	}
}

void UMCSettingListItem_Slider::OnUserSettingChanged(FName InPropertyName)
{
	if (InPropertyName.IsNone() || InPropertyName != SettingTableRowName)
	{
		return;
	}

	float SavedValue = CurrentValue;
	if (const UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
	{
		if (UserSettings->TryGetFloatSetting(SettingTableRowName, SavedValue))
		{
			ApplySliderValue(SavedValue, false);
		}
	}
}
