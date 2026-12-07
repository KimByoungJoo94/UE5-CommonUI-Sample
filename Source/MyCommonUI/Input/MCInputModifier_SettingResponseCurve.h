#pragma once

#include "InputModifiers.h"
#include "MCInputModifier_SettingResponseCurve.generated.h"

// UMCGameUserSettings 의 시점 반응 곡선 지수를 읽어 스틱 기울기 크기에 거듭제곱 곡선을 적용하는 모디파이어
UCLASS(NotBlueprintable, meta = (DisplayName = "MC Look Response Curve"))
class MYCOMMONUI_API UMCInputModifier_SettingResponseCurve : public UInputModifier
{
	GENERATED_BODY()

protected:
	virtual FInputActionValue ModifyRaw_Implementation(const UEnhancedPlayerInput* PlayerInput, FInputActionValue CurrentValue, float DeltaTime) override;
};
