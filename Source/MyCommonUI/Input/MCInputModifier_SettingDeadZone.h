#pragma once

#include "InputModifiers.h"
#include "MCInputModifier_SettingDeadZone.generated.h"

UENUM()
enum class EMCDeadZoneStick : uint8
{
	LeftStick,
	RightStick
};

// UMCGameUserSettings 의 스틱 데드존 Getter 를 직접 호출해 입력 데드존을 적용하는 모디파이어
UCLASS(NotBlueprintable, meta = (DisplayName = "MC Stick Dead Zone"))
class MYCOMMONUI_API UMCInputModifier_SettingDeadZone : public UInputModifier
{
	GENERATED_BODY()

public:
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "MyCommonUI")
	EMCDeadZoneStick StickType = EMCDeadZoneStick::LeftStick;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "MyCommonUI")
	EDeadZoneType DeadZoneType = EDeadZoneType::Radial;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "MyCommonUI", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float UpperThreshold = 1.0f;

protected:
	virtual FInputActionValue ModifyRaw_Implementation(const UEnhancedPlayerInput* PlayerInput, FInputActionValue CurrentValue, float DeltaTime) override;
	virtual FLinearColor GetVisualizationColor_Implementation(FInputActionValue SampleValue, FInputActionValue FinalValue) const override;
};
