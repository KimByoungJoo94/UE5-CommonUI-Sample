#pragma once

#include "MCGamepadSettingData.generated.h"

UENUM()
enum class EMCGamepadStickLayout : uint8
{
	Default = 0,
	Swapped = 1,
};

UENUM()
enum class EMCGamepadButtonIconStyle : uint8
{
	Xbox = 0,
	PlayStation = 1,
	Nintendo = 2,
};

USTRUCT()
struct MYCOMMONUI_API FMCGamepadSettingData
{
	GENERATED_BODY()

	UPROPERTY()
	float HorizontalLookSensitivity = 1.0f;

	UPROPERTY()
	float VerticalLookSensitivity = 1.0f;

	UPROPERTY()
	float LeftStickDeadZone = 0.2f;

	UPROPERTY()
	float RightStickDeadZone = 0.2f;

	UPROPERTY()
	float VibrationIntensity = 1.0f;

	UPROPERTY()
	float LookResponseExponent = 1.0f;

	UPROPERTY()
	bool bInvertVerticalLook = false;

	UPROPERTY()
	bool bInvertHorizontalLook = false;

	UPROPERTY()
	EMCGamepadStickLayout StickLayout = EMCGamepadStickLayout::Default;

	UPROPERTY()
	EMCGamepadButtonIconStyle ButtonIconStyle = EMCGamepadButtonIconStyle::Xbox;
};
