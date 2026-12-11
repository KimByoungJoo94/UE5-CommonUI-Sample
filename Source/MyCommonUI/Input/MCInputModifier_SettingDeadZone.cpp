#include "Input/MCInputModifier_SettingDeadZone.h"
#include "Settings/MCGameUserSettings.h"

FInputActionValue UMCInputModifier_SettingDeadZone::ModifyRaw_Implementation(const UEnhancedPlayerInput* PlayerInput, FInputActionValue CurrentValue, float DeltaTime)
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

	const FMCGamepadSettingData& GamepadSettings = UserSettings->GetGamepadSettings();
	float LowerThreshold = (StickType == EMCDeadZoneStick::LeftStick)
		? GamepadSettings.LeftStickDeadZone
		: GamepadSettings.RightStickDeadZone;

	LowerThreshold = FMath::Clamp(LowerThreshold, 0.0f, 1.0f);
	const float ClampedUpperThreshold = FMath::Clamp(UpperThreshold, LowerThreshold + KINDA_SMALL_NUMBER, 1.0f);

	auto DeadZoneLambda = [LowerThreshold, ClampedUpperThreshold](const float InAxisVal) -> float
	{
		return FMath::Min(1.0f, (FMath::Max(0.0f, FMath::Abs(InAxisVal) - LowerThreshold) / (ClampedUpperThreshold - LowerThreshold))) * FMath::Sign(InAxisVal);
	};

	auto UnscaledDeadZoneLambda = [LowerThreshold, ClampedUpperThreshold](const float InAxisVal) -> float
	{
		const float AbsValue = FMath::Abs(InAxisVal);
		return (AbsValue < LowerThreshold) ? 0.0f : FMath::Min(AbsValue, ClampedUpperThreshold) * FMath::Sign(InAxisVal);
	};

	FVector NewValue = CurrentValue.Get<FVector>();
	switch (DeadZoneType)
	{
	case EDeadZoneType::Axial:
		NewValue.X = DeadZoneLambda(NewValue.X);
		NewValue.Y = DeadZoneLambda(NewValue.Y);
		NewValue.Z = DeadZoneLambda(NewValue.Z);
		break;

	case EDeadZoneType::Radial:
		if (ValueType == EInputActionValueType::Axis3D)
		{
			NewValue = NewValue.GetSafeNormal() * DeadZoneLambda(NewValue.Size());
		}
		else if (ValueType == EInputActionValueType::Axis2D)
		{
			NewValue = NewValue.GetSafeNormal2D() * DeadZoneLambda(NewValue.Size2D());
		}
		else
		{
			NewValue.X = DeadZoneLambda(NewValue.X);
		}
		break;

	case EDeadZoneType::UnscaledRadial:
		if (ValueType == EInputActionValueType::Axis3D)
		{
			NewValue = NewValue.GetSafeNormal() * UnscaledDeadZoneLambda(NewValue.Size());
		}
		else if (ValueType == EInputActionValueType::Axis2D)
		{
			NewValue = NewValue.GetSafeNormal2D() * UnscaledDeadZoneLambda(NewValue.Size2D());
		}
		else
		{
			NewValue.X = UnscaledDeadZoneLambda(NewValue.X);
		}
		break;
	}

	return FInputActionValue(ValueType, NewValue);
}

FLinearColor UMCInputModifier_SettingDeadZone::GetVisualizationColor_Implementation(FInputActionValue SampleValue, FInputActionValue FinalValue) const
{
	if (FinalValue.GetValueType() == EInputActionValueType::Boolean || FinalValue.GetValueType() == EInputActionValueType::Axis1D)
	{
		return FLinearColor(FinalValue.Get<float>() == 0.0f ? 1.0f : 0.0f, 0.0f, 0.0f);
	}

	const FVector2D Value2D = FinalValue.Get<FVector2D>();
	return FLinearColor((Value2D.X == 0.0f ? 0.5f : 0.0f) + (Value2D.Y == 0.0f ? 0.5f : 0.0f), 0.0f, 0.0f);
}
