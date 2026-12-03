#pragma once

#include "InputModifiers.h"
#include "MCInputModifier_SettingScalar.generated.h"

UENUM()
enum class EMCLookSensitivityType : uint8
{
	Mouse,
	Gamepad
};

// UMCGameUserSettings 의 시점 감도 Getter 를 직접 호출해 입력 배율을 적용하는 모디파이어
UCLASS(NotBlueprintable, meta = (DisplayName = "MC Look Sensitivity Scalar"))
class MYCOMMONUI_API UMCInputModifier_SettingScalar : public UInputModifier
{
	GENERATED_BODY()

public:
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "MyCommonUI")
	EMCLookSensitivityType SensitivityType = EMCLookSensitivityType::Mouse;

protected:
	virtual FInputActionValue ModifyRaw_Implementation(const UEnhancedPlayerInput* PlayerInput, FInputActionValue CurrentValue, float DeltaTime) override;
};
