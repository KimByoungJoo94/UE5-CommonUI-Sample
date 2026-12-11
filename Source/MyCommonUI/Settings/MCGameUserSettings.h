#pragma once

#include "GameFramework/GameUserSettings.h"
#include "MCGameUserSettings.generated.h"

class FFloatProperty;
class FIntProperty;

// C++ 직접 접근용 읽기 전용 Getter 생성 매크로
#define MC_SETTING_GETTER(PropertyType, PropertyName) \
public: \
	PropertyType Get##PropertyName() const { return PropertyName; } \
private:

// Getter 생성 + InnerSet<PropertyName>() 선언 및 후처리 자동 바인딩 (.cpp 미구현 시 빌드 에러 발생)
#define MC_SETTING_GETTER_HOOK(PropertyType, PropertyName) \
	MC_SETTING_GETTER(PropertyType, PropertyName) \
	void InnerSet##PropertyName(); \
	static inline const bool bInnerSetRegistered_##PropertyName = RegisterInnerSet(TEXT(#PropertyName), &UMCGameUserSettings::InnerSet##PropertyName);

// 사용자 게임 설정 통합 관리 클래스 (GameUserSettings.ini 자동 저장·로드 및 프로퍼티 O(1) 캐싱 접근 제공)
UCLASS(Config = GameUserSettings, ConfigDoNotCheckDefaults)
class MYCOMMONUI_API UMCGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

private:
	using FInnerSetFunc = void(UMCGameUserSettings::*)();

	struct FCachedFloatSetting
	{
		const FFloatProperty* Property = nullptr;
		FInnerSetFunc InnerSetFunc = nullptr;
	};

	struct FCachedIntSetting
	{
		const FIntProperty* Property = nullptr;
		FInnerSetFunc InnerSetFunc = nullptr;
	};

public:
	UMCGameUserSettings();
	virtual void PostInitProperties() override;
	virtual void SetToDefaults() override;
	virtual void ApplyNonResolutionSettings() override;

	static UMCGameUserSettings* Get();
	static bool HasFloatSettingProperty(FName InPropertyName);
	static bool HasIntSettingProperty(FName InPropertyName);

	bool TryGetFloatSetting(FName InPropertyName, float& OutValue) const;
	bool TrySetFloatSetting(FName InPropertyName, float InValue);
	bool TryGetIntSetting(FName InPropertyName, int32& OutValue) const;
	bool TrySetIntSetting(FName InPropertyName, int32 InValue);

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnSettingChanged, FName /*InPropertyName*/);

public:
	FOnSettingChanged OnSettingChanged;

private:
	static bool RegisterInnerSet(const TCHAR* InPropertyName, FInnerSetFunc InFunc);
	static FInnerSetFunc FindInnerSet(FName InPropertyName);

	void CacheSettings();
	const FCachedFloatSetting* FindCachedFloatSetting(FName InPropertyName) const;
	const FCachedIntSetting* FindCachedIntSetting(FName InPropertyName) const;

private:
	TMap<FName, FCachedFloatSetting> CachedFloatSettingMap;
	TMap<FName, FCachedIntSetting> CachedIntSettingMap;

	UPROPERTY(Config)
	float KeyboardMouse_HorizontalMouseSensitivity = 1.0f;
	MC_SETTING_GETTER(float, KeyboardMouse_HorizontalMouseSensitivity)

	UPROPERTY(Config)
	float KeyboardMouse_VerticalMouseSensitivity = 1.0f;
	MC_SETTING_GETTER(float, KeyboardMouse_VerticalMouseSensitivity)

	UPROPERTY(Config)
	float Gamepad_HorizontalLookSensitivity = 1.0f;
	MC_SETTING_GETTER(float, Gamepad_HorizontalLookSensitivity)

	UPROPERTY(Config)
	float Gamepad_VerticalLookSensitivity = 1.0f;
	MC_SETTING_GETTER(float, Gamepad_VerticalLookSensitivity)

	UPROPERTY(Config)
	float Gamepad_LeftStickDeadZone = 0.2f;
	MC_SETTING_GETTER(float, Gamepad_LeftStickDeadZone)

	UPROPERTY(Config)
	float Gamepad_RightStickDeadZone = 0.2f;
	MC_SETTING_GETTER(float, Gamepad_RightStickDeadZone)

	UPROPERTY(Config)
	float Gamepad_VibrationIntensity = 1.0f;
	MC_SETTING_GETTER_HOOK(float, Gamepad_VibrationIntensity)

	UPROPERTY(Config)
	float Gamepad_LookResponseExponent = 1.0f;
	MC_SETTING_GETTER(float, Gamepad_LookResponseExponent)

	UPROPERTY(Config)
	int32 Gamepad_InvertVerticalLook = 0;
	MC_SETTING_GETTER(int32, Gamepad_InvertVerticalLook)

	UPROPERTY(Config)
	int32 Gamepad_InvertHorizontalLook = 0;
	MC_SETTING_GETTER(int32, Gamepad_InvertHorizontalLook)

	UPROPERTY(Config)
	int32 Gamepad_StickLayout = 0;
	MC_SETTING_GETTER_HOOK(int32, Gamepad_StickLayout)

	UPROPERTY(Config)
	int32 Gamepad_ButtonIconStyle = 0;
	MC_SETTING_GETTER_HOOK(int32, Gamepad_ButtonIconStyle)

	UPROPERTY(Config)
	int32 Display_WindowMode = EWindowMode::Windowed;
	MC_SETTING_GETTER_HOOK(int32, Display_WindowMode)

	UPROPERTY(Config)
	int32 Display_Resolution = (1920 << 16) | 1080;
	MC_SETTING_GETTER_HOOK(int32, Display_Resolution)

	UPROPERTY(Config)
	int32 Display_FrameRateLimit = 60;
	MC_SETTING_GETTER_HOOK(int32, Display_FrameRateLimit)

	UPROPERTY(Config)
	int32 Display_VSync = 0;
	MC_SETTING_GETTER_HOOK(int32, Display_VSync)

	UPROPERTY(Config)
	int32 Graphic_Preset = 3;
	MC_SETTING_GETTER_HOOK(int32, Graphic_Preset)

	UPROPERTY(Config)
	float Graphic_RenderScale = 100.0f;
	MC_SETTING_GETTER_HOOK(float, Graphic_RenderScale)

	UPROPERTY(Config)
	int32 Graphic_ShadowQuality = 3;
	MC_SETTING_GETTER_HOOK(int32, Graphic_ShadowQuality)

	UPROPERTY(Config)
	int32 Graphic_TextureQuality = 3;
	MC_SETTING_GETTER_HOOK(int32, Graphic_TextureQuality)

	UPROPERTY(Config)
	int32 Graphic_AntiAliasingQuality = 3;
	MC_SETTING_GETTER_HOOK(int32, Graphic_AntiAliasingQuality)
};
