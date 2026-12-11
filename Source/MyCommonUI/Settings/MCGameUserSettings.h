#pragma once

#include "GameFramework/GameUserSettings.h"
#include "GameplayTagContainer.h"
#include "Settings/MCGamepadSettingData.h"
#include "Settings/MCKeyboardMouseSettingData.h"
#include "Templates/Function.h"
#include "MCGameUserSettings.generated.h"

// 사용자 게임 설정 통합 관리 클래스 (엔진 기본 설정 직결 + 도메인별 커스텀 설정 구조체 및 GameplayTag 핸들러 제공)
UCLASS(Config = GameUserSettings, ConfigDoNotCheckDefaults)
class MYCOMMONUI_API UMCGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

private:
	struct FFloatSettingHandler
	{
		TFunction<bool(float& /*OutValue*/)> Getter;
		TFunction<bool(float /*InValue*/, bool& /*bOutChanged*/)> Setter;
	};

	struct FChoiceSettingHandler
	{
		TFunction<bool(FGameplayTag& /*OutOptionTag*/)> Getter;
		TFunction<bool(FGameplayTag /*InOptionTag*/, bool& /*bOutChanged*/)> Setter;
	};

public:
	UMCGameUserSettings();
	virtual void SetToDefaults() override;
	virtual void ApplyNonResolutionSettings() override;

	static UMCGameUserSettings* Get();

	const FMCKeyboardMouseSettingData& GetKeyboardMouseSettings() const { return KeyboardMouseSettings; }
	const FMCGamepadSettingData& GetGamepadSettings() const { return GamepadSettings; }

	bool HasFloatSetting(FGameplayTag InSettingTag) const;
	bool HasChoiceSetting(FGameplayTag InSettingTag) const;

	bool TryGetFloatSetting(FGameplayTag InSettingTag, float& OutValue) const;
	bool TrySetFloatSetting(FGameplayTag InSettingTag, float InValue);

	bool TryGetChoiceSetting(FGameplayTag InSettingTag, FGameplayTag& OutOptionTag) const;
	bool TrySetChoiceSetting(FGameplayTag InSettingTag, FGameplayTag InOptionTag);

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnSettingChanged, FGameplayTag /*InSettingTag*/);

public:
	FOnSettingChanged OnSettingChanged;

private:
	void EnsureSettingHandlersRegistered() const;
	void RegisterSettingHandlers();
	void RegisterFloatMemberSetting(FGameplayTag InSettingTag, float& InOutMember, TFunction<void()> InOnApplied = nullptr);
	void RegisterBoolChoiceSetting(FGameplayTag InSettingTag, bool& InOutMember, TFunction<void()> InOnApplied = nullptr);

	bool TryGetDisplayWindowMode(FGameplayTag& OutOptionTag) const;
	bool TrySetDisplayWindowMode(FGameplayTag InOptionTag, bool& bOutChanged);
	bool TryGetDisplayResolution(FGameplayTag& OutOptionTag) const;
	bool TrySetDisplayResolution(FGameplayTag InOptionTag, bool& bOutChanged);
	bool TryGetDisplayFrameRateLimit(FGameplayTag& OutOptionTag) const;
	bool TrySetDisplayFrameRateLimit(FGameplayTag InOptionTag, bool& bOutChanged);
	bool TryGetDisplayVSync(FGameplayTag& OutOptionTag) const;
	bool TrySetDisplayVSync(FGameplayTag InOptionTag, bool& bOutChanged);

	void ApplyGamepadVibrationIntensity();
	void ApplyGamepadStickLayout();
	void ApplyGamepadButtonIconStyle();

private:
	mutable bool bSettingHandlersRegistered = false;
	TMap<FGameplayTag, FFloatSettingHandler> FloatSettingHandlerMap;
	TMap<FGameplayTag, FChoiceSettingHandler> ChoiceSettingHandlerMap;

	UPROPERTY(Config)
	FMCKeyboardMouseSettingData KeyboardMouseSettings;

	UPROPERTY(Config)
	FMCGamepadSettingData GamepadSettings;
};
