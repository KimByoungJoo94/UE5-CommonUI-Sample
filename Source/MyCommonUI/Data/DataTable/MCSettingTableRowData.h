#pragma once

#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "MCSettingTableRowData.generated.h"

UENUM()
enum class EMCSettingTabType : uint8
{
	None,
	Display,
	Graphic,
	KeyboardMouse UMETA(DisplayName = "Keyboard and Mouse"),
	Gamepad,
};

UENUM()
enum class EMCSettingEntryType : uint8
{
	KeyBinding,
	Slider,
	StepperChoice,
	SegmentedChoice
};

USTRUCT(BlueprintType)
struct MYCOMMONUI_API FMCSettingSliderParam
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	float MinValue = 0.0f;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	float MaxValue = 1.0f;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	float StepSize = 0.05f;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	float DefaultValue = 0.5f;
};

USTRUCT(BlueprintType)
struct MYCOMMONUI_API FMCSettingChoiceOption
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "MyCommonUI", meta = (Categories = "SettingOption"))
	FGameplayTag OptionTag;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	FText Label;
};

USTRUCT(BlueprintType)
struct MYCOMMONUI_API FMCSettingChoiceParam
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	TArray<FMCSettingChoiceOption> OptionArray;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI", meta = (ClampMin = "0"))
	int32 DefaultOptionIndex = 0;
};

USTRUCT(BlueprintType)
struct MYCOMMONUI_API FMCSettingTableRowData : public FTableRowBase
{
	GENERATED_BODY()

public:
#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
#endif

public:
	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	EMCSettingTabType TabType = EMCSettingTabType::None;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	EMCSettingEntryType EntryType = EMCSettingEntryType::KeyBinding;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	FText DisplayName;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI", meta = (MultiLine = true))
	FText Description;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	int32 DisplayOrder = 0;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI", meta = (EditCondition = "EntryType == EMCSettingEntryType::KeyBinding", EditConditionHides))
	FName InputMappingName = NAME_None;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI", meta = (Categories = "Setting", EditCondition = "EntryType != EMCSettingEntryType::KeyBinding", EditConditionHides))
	FGameplayTag SettingTag;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI", meta = (EditCondition = "EntryType == EMCSettingEntryType::Slider", EditConditionHides))
	FMCSettingSliderParam SliderParam;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI", meta = (EditCondition = "EntryType == EMCSettingEntryType::StepperChoice || EntryType == EMCSettingEntryType::SegmentedChoice", EditConditionHides))
	FMCSettingChoiceParam ChoiceParam;
};
