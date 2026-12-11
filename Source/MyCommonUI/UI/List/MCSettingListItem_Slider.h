#pragma once

#include "UI/List/MCSettingListItem.h"
#include "MCSettingListItem_Slider.generated.h"

class UCommonTextBlock;
class USlider;

// 슬라이더 설정 항목 위젯 (마우스 드래그 및 키보드·패드 좌우 입력으로 범위 내 값 조절)
UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCSettingListItem_Slider : public UMCSettingListItem
{
	GENERATED_BODY()

public:
	UMCSettingListItem_Slider();

	float GetCurrentValue() const { return CurrentValue; }

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual FNavigationReply NativeOnNavigation(const FGeometry& MyGeometry, const FNavigationEvent& InNavigationEvent, const FNavigationReply& InDefaultReply) override;
	virtual void UpdateSettingItem() override;

private:
	void BindUserSettingsDelegate();
	void UnbindUserSettingsDelegate();

	void StepValue(int32 InDirection);
	void ApplySliderValue(float InRawValue, bool bInNotifyChange);
	float SnapAndClampValue(float InRawValue) const;
	void UpdateValueText(float InValue) const;

	void OnUserSettingChanged(FGameplayTag InSettingTag);

	UFUNCTION()
	void OnSliderValueChanged(float InValue);

	UFUNCTION()
	void OnSliderMouseCaptureBegin();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USlider> ValueSlider;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> ValueText;

	float CurrentValue = 0.0f;
	bool bUpdatingSlider = false;
};
