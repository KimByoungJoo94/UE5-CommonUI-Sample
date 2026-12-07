#pragma once

#include "UI/List/MCSettingListItem_Choice.h"
#include "MCSettingListItem_SegmentedChoice.generated.h"

class UCommonTextStyle;
class UHorizontalBox;

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCSettingListItem_SegmentedChoice : public UMCSettingListItem_Choice
{
	GENERATED_BODY()

protected:
	virtual void RebuildOptions(const FMCSettingChoiceParam* InChoiceParam) override;
	virtual void UpdateOptionSelection(const FMCSettingChoiceOption* InSelectedOption, int32 InSelectedOptionIndex) override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> OptionBox;

	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TSubclassOf<UCommonTextStyle> OptionTextStyle;

	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	FLinearColor SelectedOptionColor = FLinearColor(0.10f, 0.30f, 0.50f, 1.0f);

	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	FLinearColor UnselectedOptionColor = FLinearColor(0.06f, 0.09f, 0.14f, 1.0f);
};
