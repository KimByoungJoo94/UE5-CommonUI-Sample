#pragma once

#include "UI/List/MCSettingListItem_Choice.h"
#include "MCSettingListItem_StepperChoice.generated.h"

class UCommonTextBlock;

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCSettingListItem_StepperChoice : public UMCSettingListItem_Choice
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void UpdateOptionSelection(const FMCSettingChoiceOption* InSelectedOption, int32 InSelectedOptionIndex) override;

private:
	void BindStepButton(UCommonButtonBase* InButton, int32 InDirection);
	void OnStepButtonClicked(int32 InDirection);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> ValueText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> PreviousOptionButton;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> NextOptionButton;
};
