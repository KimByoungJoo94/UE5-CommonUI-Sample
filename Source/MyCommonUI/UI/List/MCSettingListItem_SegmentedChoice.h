#pragma once

#include "Components/Button.h"
#include "UI/List/MCSettingListItem_Choice.h"
#include "MCSettingListItem_SegmentedChoice.generated.h"

class UCommonTextStyle;
class UHorizontalBox;

UCLASS(NotBlueprintable)
class UMCSettingChoiceOptionButton : public UButton
{
	GENERATED_BODY()

public:
	UMCSettingChoiceOptionButton();
	void SetClickHandler(FSimpleDelegate InClickHandler);

private:
	UFUNCTION()
	void HandleClicked();

private:
	FSimpleDelegate ClickHandler;
};

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCSettingListItem_SegmentedChoice : public UMCSettingListItem_Choice
{
	GENERATED_BODY()

protected:
	virtual void RebuildOptions(const FMCSettingChoiceParam* InChoiceParam) override;
	virtual void UpdateOptionSelection(const FMCSettingChoiceOption* InSelectedOption, int32 InSelectedOptionIndex) override;

private:
	void OnOptionButtonClicked(int32 InOptionIndex);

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
