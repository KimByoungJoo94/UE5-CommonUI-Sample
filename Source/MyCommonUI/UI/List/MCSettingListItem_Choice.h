#pragma once

#include "UI/List/MCSettingListItem.h"
#include "MCSettingListItem_Choice.generated.h"

struct FMCSettingChoiceOption;
struct FMCSettingChoiceParam;

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCSettingListItem_Choice : public UMCSettingListItem
{
	GENERATED_BODY()

public:
	UMCSettingListItem_Choice();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual FNavigationReply NativeOnNavigation(const FGeometry& MyGeometry, const FNavigationEvent& InNavigationEvent, const FNavigationReply& InDefaultReply) override;
	virtual void UpdateSettingItem() override;
	virtual void RebuildOptions(const FMCSettingChoiceParam* InChoiceParam) {}
	virtual void UpdateOptionSelection(const FMCSettingChoiceOption* InSelectedOption, int32 InSelectedOptionIndex) {}

	bool StepOption(int32 InDirection);
	void SelectOption(int32 InOptionIndex);

private:
	const FMCSettingChoiceParam* GetChoiceParam() const;
	void ApplyOptionSelection(const FMCSettingChoiceParam& InChoiceParam, int32 InOptionIndex);
	void RefreshSelection(const FMCSettingChoiceParam* InChoiceParam);
	void OnUserSettingChanged(FGameplayTag InSettingTag);

private:
	int32 SelectedOptionIndex = INDEX_NONE;
};
