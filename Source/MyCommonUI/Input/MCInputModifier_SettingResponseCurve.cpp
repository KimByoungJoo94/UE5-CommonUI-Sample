#include "Input/MCInputModifier_SettingResponseCurve.h"
#include "Settings/MCGameUserSettings.h"

FInputActionValue UMCInputModifier_SettingResponseCurve::ModifyRaw_Implementation(const UEnhancedPlayerInput* PlayerInput, FInputActionValue CurrentValue, float DeltaTime)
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

	const float Exponent = FMath::Max(KINDA_SMALL_NUMBER, UserSettings->GetGamepadSettings().LookResponseExponent);
	if (FMath::IsNearlyEqual(Exponent, 1.0f))
	{
		return CurrentValue;
	}

	if (ValueType == EInputActionValueType::Axis1D)
	{
		const float Value1D = CurrentValue.Get<float>();
		return FInputActionValue(FMath::Sign(Value1D) * FMath::Pow(FMath::Abs(Value1D), Exponent));
	}

	if (ValueType == EInputActionValueType::Axis2D)
	{
		// 대각선 방향 각도가 왜곡되지 않도록 벡터 크기(반지름)에 거듭제곱을 적용
		const FVector2D Value2D = CurrentValue.Get<FVector2D>();
		const float Size = Value2D.Size();
		if (Size <= KINDA_SMALL_NUMBER)
		{
			return FInputActionValue(FVector2D::ZeroVector);
		}

		return FInputActionValue(Value2D.GetSafeNormal() * FMath::Pow(Size, Exponent));
	}

	const FVector Value3D = CurrentValue.Get<FVector>();
	const float Size = Value3D.Size();
	if (Size <= KINDA_SMALL_NUMBER)
	{
		return FInputActionValue(FVector::ZeroVector);
	}

	return FInputActionValue(Value3D.GetSafeNormal() * FMath::Pow(Size, Exponent));
}
