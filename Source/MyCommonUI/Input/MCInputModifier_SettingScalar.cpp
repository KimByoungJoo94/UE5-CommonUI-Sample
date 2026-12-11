#include "Input/MCInputModifier_SettingScalar.h"
#include "Settings/MCGameUserSettings.h"

FInputActionValue UMCInputModifier_SettingScalar::ModifyRaw_Implementation(const UEnhancedPlayerInput* PlayerInput, FInputActionValue CurrentValue, float DeltaTime)
{
	const EInputActionValueType ValueType = CurrentValue.GetValueType();
	if (ValueType == EInputActionValueType::Boolean)
	{
		return CurrentValue;
	}

	const UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get();
	if (UserSettings == nullptr)
	{
		return CurrentValue;
	}

	float ScalarX = 1.0f;
	float ScalarY = 1.0f;

	if (SensitivityType == EMCLookSensitivityType::Mouse)
	{
		const FMCKeyboardMouseSettingData& KeyboardMouseSettings = UserSettings->GetKeyboardMouseSettings();
		ScalarX = KeyboardMouseSettings.HorizontalMouseSensitivity;
		ScalarY = KeyboardMouseSettings.VerticalMouseSensitivity;
	}
	else
	{
		const FMCGamepadSettingData& GamepadSettings = UserSettings->GetGamepadSettings();
		ScalarX = GamepadSettings.HorizontalLookSensitivity;
		ScalarY = GamepadSettings.VerticalLookSensitivity;

		if (GamepadSettings.bInvertHorizontalLook)
		{
			ScalarX = -ScalarX;
		}

		if (GamepadSettings.bInvertVerticalLook)
		{
			ScalarY = -ScalarY;
		}
	}

	if (ValueType == EInputActionValueType::Axis1D)
	{
		return FInputActionValue(CurrentValue.Get<float>() * ScalarX);
	}

	if (ValueType == EInputActionValueType::Axis2D)
	{
		const FVector2D Value2D = CurrentValue.Get<FVector2D>();
		return FInputActionValue(FVector2D(Value2D.X * ScalarX, Value2D.Y * ScalarY));
	}

	const FVector Value3D = CurrentValue.Get<FVector>();
	return FInputActionValue(FVector(Value3D.X * ScalarX, Value3D.Y * ScalarY, Value3D.Z));
}
