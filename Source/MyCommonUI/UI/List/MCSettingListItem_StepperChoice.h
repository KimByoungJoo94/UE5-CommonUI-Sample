#pragma once

#include "UI/List/MCSettingListItem_Choice.h"
#include "MCSettingListItem_StepperChoice.generated.h"

class UCommonTextBlock;

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCSettingListItem_StepperChoice : public UMCSettingListItem_Choice
{
	GENERATED_BODY()

protected:
	virtual void UpdateOptionSelection(const FMCSettingChoiceOption* InSelectedOption, int32 InSelectedOptionIndex) override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> ValueText;
};
