#pragma once

#include "NativeGameplayTags.h"

namespace MCGameplayTags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(PopupResultOk);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(PopupResultCancel);

	// 디스플레이 설정 ID
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingDisplayWindowMode);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingDisplayResolution);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingDisplayFrameRateLimit);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingDisplayVSync);

	// 그래픽 설정 ID
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGraphicPreset);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGraphicRenderScale);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGraphicShadowQuality);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGraphicTextureQuality);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGraphicAntiAliasingQuality);

	// 키보드·마우스 설정 ID
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingKeyboardMouseHorizontalSensitivity);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingKeyboardMouseVerticalSensitivity);

	// 게임패드 설정 ID
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadHorizontalLookSensitivity);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadVerticalLookSensitivity);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadLeftStickDeadZone);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadRightStickDeadZone);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadVibrationIntensity);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadLookResponseExponent);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadInvertVerticalLook);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadInvertHorizontalLook);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadStickLayout);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingGamepadButtonIconStyle);

	// 공용 선택지 옵션
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionCommonOff);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionCommonOn);

	// 그래픽 품질 선택지 옵션
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionQualityLow);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionQualityMedium);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionQualityHigh);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionQualityEpic);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionQualityCustom);

	// 창 모드 선택지 옵션
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionWindowModeWindowed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionWindowModeWindowedFullscreen);

	// 화면 해상도 선택지 옵션
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionResolution1280x720);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionResolution1600x900);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionResolution1920x1080);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionResolution2560x1440);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionResolution3840x2160);

	// 프레임 제한 선택지 옵션
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionFrameRate30);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionFrameRate60);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionFrameRate120);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionFrameRate144);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionFrameRateUnlimited);

	// 게임패드 스틱 레이아웃 선택지 옵션
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionStickLayoutDefault);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionStickLayoutSwapped);

	// 게임패드 버튼 아이콘 스타일 선택지 옵션
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionIconStyleXbox);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionIconStylePlayStation);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SettingOptionIconStyleNintendo);
}
