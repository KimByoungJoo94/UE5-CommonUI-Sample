#pragma once

#include "MCKeyboardMouseSettingData.generated.h"

USTRUCT()
struct MYCOMMONUI_API FMCKeyboardMouseSettingData
{
	GENERATED_BODY()

	UPROPERTY()
	float HorizontalMouseSensitivity = 1.0f;

	UPROPERTY()
	float VerticalMouseSensitivity = 1.0f;
};
