#include "Settings/MCGameUserSettings.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Helper/MCGameplayTags.h"
#include "Helper/MCHelper.h"
#include "Math/UnrealMathUtility.h"
#include "MyCommonUIPlayerController.h"
#include "Scalability.h"
#include "Widgets/SWindow.h"

namespace
{
	struct FResolutionPresetEntry
	{
		FGameplayTag OptionTag;
		FIntPoint Resolution = FIntPoint::ZeroValue;
	};

	struct FFrameRatePresetEntry
	{
		FGameplayTag OptionTag;
		float FrameRateLimit = 0.0f;
	};

	struct FQualityPresetEntry
	{
		FGameplayTag OptionTag;
		int32 QualityLevel = 0;
	};

	TArray<FResolutionPresetEntry, TInlineAllocator<8>> GetResolutionPresets()
	{
		return {
			{ MCGameplayTags::SettingOptionResolution1280x720, FIntPoint(1280, 720) },
			{ MCGameplayTags::SettingOptionResolution1600x900, FIntPoint(1600, 900) },
			{ MCGameplayTags::SettingOptionResolution1920x1080, FIntPoint(1920, 1080) },
			{ MCGameplayTags::SettingOptionResolution2560x1440, FIntPoint(2560, 1440) },
			{ MCGameplayTags::SettingOptionResolution3840x2160, FIntPoint(3840, 2160) },
		};
	}

	TArray<FFrameRatePresetEntry, TInlineAllocator<8>> GetFrameRatePresets()
	{
		return {
			{ MCGameplayTags::SettingOptionFrameRate30, 30.0f },
			{ MCGameplayTags::SettingOptionFrameRate60, 60.0f },
			{ MCGameplayTags::SettingOptionFrameRate120, 120.0f },
			{ MCGameplayTags::SettingOptionFrameRate144, 144.0f },
			{ MCGameplayTags::SettingOptionFrameRateUnlimited, 0.0f },
		};
	}

	TArray<FQualityPresetEntry, TInlineAllocator<4>> GetQualityPresets()
	{
		return {
			{ MCGameplayTags::SettingOptionQualityLow, 0 },
			{ MCGameplayTags::SettingOptionQualityMedium, 1 },
			{ MCGameplayTags::SettingOptionQualityHigh, 2 },
			{ MCGameplayTags::SettingOptionQualityEpic, 3 },
		};
	}

	bool TryConvertQualityLevelToTag(int32 InQualityLevel, FGameplayTag& OutOptionTag)
	{
		for (const FQualityPresetEntry& Entry : GetQualityPresets())
		{
			if (Entry.QualityLevel == InQualityLevel)
			{
				OutOptionTag = Entry.OptionTag;
				return true;
			}
		}

		return false;
	}

	bool TryConvertTagToQualityLevel(FGameplayTag InOptionTag, int32& OutQualityLevel)
	{
		for (const FQualityPresetEntry& Entry : GetQualityPresets())
		{
			if (InOptionTag.MatchesTagExact(Entry.OptionTag))
			{
				OutQualityLevel = Entry.QualityLevel;
				return true;
			}
		}

		return false;
	}
}

UMCGameUserSettings::UMCGameUserSettings()
{
	SetToDefaults();
}

void UMCGameUserSettings::SetToDefaults()
{
	Super::SetToDefaults();

	KeyboardMouseSettings = FMCKeyboardMouseSettingData{};
	GamepadSettings = FMCGamepadSettingData{};
	GraphicSettings = FMCGraphicSettingData{};

	SetFullscreenMode(EWindowMode::Windowed);
	SetScreenResolution(FIntPoint(1920, 1080));
	ConfirmVideoMode();
	SetFrameRateLimit(60.0f);
	SetVSyncEnabled(false);

	SetOverallScalabilityLevel(3);
	SetResolutionScaleValueEx(FMath::RoundToFloat(ScalabilityQuality.ResolutionQuality));
}

void UMCGameUserSettings::ApplyNonResolutionSettings()
{
	Super::ApplyNonResolutionSettings();

	ApplyGamepadVibrationIntensity();
	ApplyGamepadStickLayout();
	ApplyGamepadButtonIconStyle();
}

UMCGameUserSettings* UMCGameUserSettings::Get()
{
	return GEngine ? Cast<UMCGameUserSettings>(GEngine->GetGameUserSettings()) : nullptr;
}

bool UMCGameUserSettings::HasFloatSetting(FGameplayTag InSettingTag) const
{
	if (InSettingTag.IsValid() == false)
	{
		return false;
	}

	EnsureSettingHandlersRegistered();
	return FloatSettingHandlerMap.Contains(InSettingTag);
}

bool UMCGameUserSettings::HasChoiceSetting(FGameplayTag InSettingTag) const
{
	if (InSettingTag.IsValid() == false)
	{
		return false;
	}

	EnsureSettingHandlersRegistered();
	return ChoiceSettingHandlerMap.Contains(InSettingTag);
}

bool UMCGameUserSettings::TryGetFloatSetting(FGameplayTag InSettingTag, float& OutValue) const
{
	if (InSettingTag.IsValid() == false)
	{
		return false;
	}

	EnsureSettingHandlersRegistered();
	const FFloatSettingHandler* Handler = FloatSettingHandlerMap.Find(InSettingTag);
	return Handler && Handler->Getter ? Handler->Getter(OutValue) : false;
}

bool UMCGameUserSettings::TrySetFloatSetting(FGameplayTag InSettingTag, float InValue)
{
	if (InSettingTag.IsValid() == false || FMath::IsFinite(InValue) == false)
	{
		return false;
	}

	EnsureSettingHandlersRegistered();
	const FFloatSettingHandler* Handler = FloatSettingHandlerMap.Find(InSettingTag);
	if (Handler == nullptr || !Handler->Setter)
	{
		return false;
	}

	bool bChanged = false;
	if (Handler->Setter(InValue, bChanged) == false)
	{
		return false;
	}

	if (bChanged)
	{
		SaveSettings();
		OnSettingChanged.Broadcast(InSettingTag);
		if (Handler->OnChanged)
		{
			Handler->OnChanged();
		}
	}

	return true;
}

bool UMCGameUserSettings::TryGetChoiceSetting(FGameplayTag InSettingTag, FGameplayTag& OutOptionTag) const
{
	if (InSettingTag.IsValid() == false)
	{
		return false;
	}

	EnsureSettingHandlersRegistered();
	const FChoiceSettingHandler* Handler = ChoiceSettingHandlerMap.Find(InSettingTag);
	return Handler && Handler->Getter ? Handler->Getter(OutOptionTag) : false;
}

bool UMCGameUserSettings::TrySetChoiceSetting(FGameplayTag InSettingTag, FGameplayTag InOptionTag)
{
	if (InSettingTag.IsValid() == false || InOptionTag.IsValid() == false)
	{
		return false;
	}

	EnsureSettingHandlersRegistered();
	const FChoiceSettingHandler* Handler = ChoiceSettingHandlerMap.Find(InSettingTag);
	if (Handler == nullptr || !Handler->Setter)
	{
		return false;
	}

	bool bChanged = false;
	if (Handler->Setter(InOptionTag, bChanged) == false)
	{
		return false;
	}

	if (bChanged)
	{
		SaveSettings();
		OnSettingChanged.Broadcast(InSettingTag);
		if (Handler->OnChanged)
		{
			Handler->OnChanged();
		}
	}

	return true;
}

void UMCGameUserSettings::EnsureSettingHandlersRegistered() const
{
	if (bSettingHandlersRegistered == false)
	{
		const_cast<UMCGameUserSettings*>(this)->RegisterSettingHandlers();
	}
}

void UMCGameUserSettings::RegisterSettingHandlers()
{
	bSettingHandlersRegistered = true;
	FloatSettingHandlerMap.Reset();
	ChoiceSettingHandlerMap.Reset();

	// 키보드·마우스 슬라이더 설정
	RegisterFloatMemberSetting(MCGameplayTags::SettingKeyboardMouseHorizontalSensitivity, KeyboardMouseSettings.HorizontalMouseSensitivity);
	RegisterFloatMemberSetting(MCGameplayTags::SettingKeyboardMouseVerticalSensitivity, KeyboardMouseSettings.VerticalMouseSensitivity);

	// 게임패드 슬라이더 설정
	RegisterFloatMemberSetting(MCGameplayTags::SettingGamepadHorizontalLookSensitivity, GamepadSettings.HorizontalLookSensitivity);
	RegisterFloatMemberSetting(MCGameplayTags::SettingGamepadVerticalLookSensitivity, GamepadSettings.VerticalLookSensitivity);
	RegisterFloatMemberSetting(MCGameplayTags::SettingGamepadLeftStickDeadZone, GamepadSettings.LeftStickDeadZone);
	RegisterFloatMemberSetting(MCGameplayTags::SettingGamepadRightStickDeadZone, GamepadSettings.RightStickDeadZone);
	RegisterFloatMemberSetting(MCGameplayTags::SettingGamepadVibrationIntensity, GamepadSettings.VibrationIntensity,
		[this]() { ApplyGamepadVibrationIntensity(); });
	RegisterFloatMemberSetting(MCGameplayTags::SettingGamepadLookResponseExponent, GamepadSettings.LookResponseExponent);

	// 게임패드 선택형 설정
	RegisterBoolChoiceSetting(MCGameplayTags::SettingGamepadInvertVerticalLook, GamepadSettings.bInvertVerticalLook);
	RegisterBoolChoiceSetting(MCGameplayTags::SettingGamepadInvertHorizontalLook, GamepadSettings.bInvertHorizontalLook);

	ChoiceSettingHandlerMap.Add(MCGameplayTags::SettingGamepadStickLayout, FChoiceSettingHandler{
		[this](FGameplayTag& OutOptionTag)
		{
			OutOptionTag = (GamepadSettings.StickLayout == EMCGamepadStickLayout::Swapped)
				? MCGameplayTags::SettingOptionStickLayoutSwapped
				: MCGameplayTags::SettingOptionStickLayoutDefault;
			return true;
		},
		[this](FGameplayTag InOptionTag, bool& bOutChanged)
		{
			EMCGamepadStickLayout TargetLayout = EMCGamepadStickLayout::Default;
			if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionStickLayoutDefault))
			{
				TargetLayout = EMCGamepadStickLayout::Default;
			}
			else if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionStickLayoutSwapped))
			{
				TargetLayout = EMCGamepadStickLayout::Swapped;
			}
			else
			{
				return false;
			}

			bOutChanged = (GamepadSettings.StickLayout != TargetLayout);
			if (bOutChanged)
			{
				GamepadSettings.StickLayout = TargetLayout;
				ApplyGamepadStickLayout();
			}
			return true;
		}
	});

	ChoiceSettingHandlerMap.Add(MCGameplayTags::SettingGamepadButtonIconStyle, FChoiceSettingHandler{
		[this](FGameplayTag& OutOptionTag)
		{
			switch (GamepadSettings.ButtonIconStyle)
			{
			case EMCGamepadButtonIconStyle::PlayStation:
				OutOptionTag = MCGameplayTags::SettingOptionIconStylePlayStation;
				return true;
			case EMCGamepadButtonIconStyle::Nintendo:
				OutOptionTag = MCGameplayTags::SettingOptionIconStyleNintendo;
				return true;
			case EMCGamepadButtonIconStyle::Xbox:
			default:
				OutOptionTag = MCGameplayTags::SettingOptionIconStyleXbox;
				return true;
			}
		},
		[this](FGameplayTag InOptionTag, bool& bOutChanged)
		{
			EMCGamepadButtonIconStyle TargetStyle = EMCGamepadButtonIconStyle::Xbox;
			if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionIconStyleXbox))
			{
				TargetStyle = EMCGamepadButtonIconStyle::Xbox;
			}
			else if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionIconStylePlayStation))
			{
				TargetStyle = EMCGamepadButtonIconStyle::PlayStation;
			}
			else if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionIconStyleNintendo))
			{
				TargetStyle = EMCGamepadButtonIconStyle::Nintendo;
			}
			else
			{
				return false;
			}

			bOutChanged = (GamepadSettings.ButtonIconStyle != TargetStyle);
			if (bOutChanged)
			{
				GamepadSettings.ButtonIconStyle = TargetStyle;
				ApplyGamepadButtonIconStyle();
			}
			return true;
		}
	});

	// 디스플레이 선택형 설정 (엔진 UGameUserSettings 내장 기능 직결)
	ChoiceSettingHandlerMap.Add(MCGameplayTags::SettingDisplayWindowMode, FChoiceSettingHandler{
		[this](FGameplayTag& OutOptionTag) { return TryGetDisplayWindowMode(OutOptionTag); },
		[this](FGameplayTag InOptionTag, bool& bOutChanged) { return TrySetDisplayWindowMode(InOptionTag, bOutChanged); }
	});

	ChoiceSettingHandlerMap.Add(MCGameplayTags::SettingDisplayResolution, FChoiceSettingHandler{
		[this](FGameplayTag& OutOptionTag) { return TryGetDisplayResolution(OutOptionTag); },
		[this](FGameplayTag InOptionTag, bool& bOutChanged) { return TrySetDisplayResolution(InOptionTag, bOutChanged); }
	});

	ChoiceSettingHandlerMap.Add(MCGameplayTags::SettingDisplayFrameRateLimit, FChoiceSettingHandler{
		[this](FGameplayTag& OutOptionTag) { return TryGetDisplayFrameRateLimit(OutOptionTag); },
		[this](FGameplayTag InOptionTag, bool& bOutChanged) { return TrySetDisplayFrameRateLimit(InOptionTag, bOutChanged); }
	});

	ChoiceSettingHandlerMap.Add(MCGameplayTags::SettingDisplayVSync, FChoiceSettingHandler{
		[this](FGameplayTag& OutOptionTag) { return TryGetDisplayVSync(OutOptionTag); },
		[this](FGameplayTag InOptionTag, bool& bOutChanged) { return TrySetDisplayVSync(InOptionTag, bOutChanged); }
	});

	// 그래픽 설정 (프리셋 ↔ 세부 품질 양방향 연동)
	ChoiceSettingHandlerMap.Add(MCGameplayTags::SettingGraphicPreset, FChoiceSettingHandler{
		[this](FGameplayTag& OutOptionTag) { return TryGetGraphicPreset(OutOptionTag); },
		[this](FGameplayTag InOptionTag, bool& bOutChanged) { return TrySetGraphicPreset(InOptionTag, bOutChanged); },
		[this]() { BroadcastGraphicSubSettingsChanged(); }
	});

	FloatSettingHandlerMap.Add(MCGameplayTags::SettingGraphicRenderScale, FFloatSettingHandler{
		[this](float& OutValue) { return TryGetGraphicRenderScale(OutValue); },
		[this](float InValue, bool& bOutChanged) { return TrySetGraphicRenderScale(InValue, bOutChanged); },
		[this]() { OnSettingChanged.Broadcast(MCGameplayTags::SettingGraphicPreset); }
	});

	RegisterScalabilityQualitySetting(MCGameplayTags::SettingGraphicShadowQuality,
		&UGameUserSettings::GetShadowQuality, &UGameUserSettings::SetShadowQuality);
	RegisterScalabilityQualitySetting(MCGameplayTags::SettingGraphicTextureQuality,
		&UGameUserSettings::GetTextureQuality, &UGameUserSettings::SetTextureQuality);
	RegisterScalabilityQualitySetting(MCGameplayTags::SettingGraphicAntiAliasingQuality,
		&UGameUserSettings::GetAntiAliasingQuality, &UGameUserSettings::SetAntiAliasingQuality);
}

void UMCGameUserSettings::RegisterFloatMemberSetting(FGameplayTag InSettingTag, float& InOutMember, TFunction<void()> InOnApplied)
{
	FloatSettingHandlerMap.Add(InSettingTag, FFloatSettingHandler{
		[&InOutMember](float& OutValue)
		{
			OutValue = InOutMember;
			return true;
		},
		[&InOutMember, OnApplied = MoveTemp(InOnApplied)](float InValue, bool& bOutChanged)
		{
			bOutChanged = (FMath::IsNearlyEqual(InOutMember, InValue) == false);
			if (bOutChanged)
			{
				InOutMember = InValue;
				if (OnApplied)
				{
					OnApplied();
				}
			}
			return true;
		}
	});
}

void UMCGameUserSettings::RegisterBoolChoiceSetting(FGameplayTag InSettingTag, bool& InOutMember, TFunction<void()> InOnApplied)
{
	ChoiceSettingHandlerMap.Add(InSettingTag, FChoiceSettingHandler{
		[&InOutMember](FGameplayTag& OutOptionTag)
		{
			OutOptionTag = InOutMember ? MCGameplayTags::SettingOptionCommonOn : MCGameplayTags::SettingOptionCommonOff;
			return true;
		},
		[&InOutMember, OnApplied = MoveTemp(InOnApplied)](FGameplayTag InOptionTag, bool& bOutChanged)
		{
			bool bTargetValue = false;
			if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionCommonOff))
			{
				bTargetValue = false;
			}
			else if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionCommonOn))
			{
				bTargetValue = true;
			}
			else
			{
				return false;
			}

			bOutChanged = (InOutMember != bTargetValue);
			if (bOutChanged)
			{
				InOutMember = bTargetValue;
				if (OnApplied)
				{
					OnApplied();
				}
			}
			return true;
		}
	});
}

void UMCGameUserSettings::RegisterScalabilityQualitySetting(FGameplayTag InSettingTag, FQualityGetterFunc InGetter, FQualitySetterFunc InSetter)
{
	ChoiceSettingHandlerMap.Add(InSettingTag, FChoiceSettingHandler{
		[this, InGetter](FGameplayTag& OutOptionTag)
		{
			return TryConvertQualityLevelToTag((this->*InGetter)(), OutOptionTag);
		},
		[this, InGetter, InSetter](FGameplayTag InOptionTag, bool& bOutChanged)
		{
			int32 TargetQuality = 0;
			if (TryConvertTagToQualityLevel(InOptionTag, TargetQuality) == false)
			{
				return false;
			}

			bOutChanged = ((this->*InGetter)() != TargetQuality) || GraphicSettings.bUseCustomPreset;
			if (bOutChanged)
			{
				GraphicSettings.bUseCustomPreset = false;
				(this->*InSetter)(TargetQuality);
				Super::ApplyNonResolutionSettings();
			}
			return true;
		},
		[this]()
		{
			OnSettingChanged.Broadcast(MCGameplayTags::SettingGraphicPreset);
		}
	});
}

bool UMCGameUserSettings::TryGetDisplayWindowMode(FGameplayTag& OutOptionTag) const
{
	EWindowMode::Type WindowMode = GetFullscreenMode();
	if (const TSharedPtr<SWindow> GameWindow = FMCHelper::GetDisplayGameWindow())
	{
		WindowMode = GameWindow->GetWindowMode();
	}

	OutOptionTag = (WindowMode == EWindowMode::Windowed)
		? MCGameplayTags::SettingOptionWindowModeWindowed
		: MCGameplayTags::SettingOptionWindowModeWindowedFullscreen;
	return true;
}

bool UMCGameUserSettings::TrySetDisplayWindowMode(FGameplayTag InOptionTag, bool& bOutChanged)
{
	EWindowMode::Type TargetWindowMode = EWindowMode::Windowed;
	if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionWindowModeWindowed))
	{
		TargetWindowMode = EWindowMode::Windowed;
	}
	else if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionWindowModeWindowedFullscreen))
	{
		TargetWindowMode = EWindowMode::WindowedFullscreen;
	}
	else
	{
		return false;
	}

	const TSharedPtr<SWindow> GameWindow = FMCHelper::GetDisplayGameWindow();
	if (GameWindow.IsValid() == false)
	{
		return false;
	}

	bOutChanged = (GetFullscreenMode() != TargetWindowMode) || (GameWindow->GetWindowMode() != TargetWindowMode);
	if (bOutChanged)
	{
		SetFullscreenMode(TargetWindowMode);
		if (TargetWindowMode == EWindowMode::Windowed)
		{
			const FIntPoint SavedResolution = GetScreenResolution();
			if (SavedResolution.X > 0 && SavedResolution.Y > 0)
			{
				SetScreenResolution(SavedResolution);
			}
		}

		ApplyResolutionSettings(false);
		ConfirmVideoMode();
	}

	return true;
}

bool UMCGameUserSettings::TryGetDisplayResolution(FGameplayTag& OutOptionTag) const
{
	const FIntPoint CurrentResolution = GetScreenResolution();
	for (const FResolutionPresetEntry& Entry : GetResolutionPresets())
	{
		if (Entry.Resolution == CurrentResolution)
		{
			OutOptionTag = Entry.OptionTag;
			return true;
		}
	}

	return false;
}

bool UMCGameUserSettings::TrySetDisplayResolution(FGameplayTag InOptionTag, bool& bOutChanged)
{
	FIntPoint TargetResolution = FIntPoint::ZeroValue;
	for (const FResolutionPresetEntry& Entry : GetResolutionPresets())
	{
		if (InOptionTag.MatchesTagExact(Entry.OptionTag))
		{
			TargetResolution = Entry.Resolution;
			break;
		}
	}

	if (TargetResolution.X <= 0 || TargetResolution.Y <= 0)
	{
		return false;
	}

	bool bWindowSizeMismatch = false;
	const TSharedPtr<SWindow> GameWindow = FMCHelper::GetDisplayGameWindow();
	if (GameWindow.IsValid() && GameWindow->GetWindowMode() == EWindowMode::Windowed)
	{
		const FVector2f WindowSize = GameWindow->GetClientRectInScreen().GetSize2f();
		bWindowSizeMismatch = FMath::RoundToInt(WindowSize.X) != TargetResolution.X
			|| FMath::RoundToInt(WindowSize.Y) != TargetResolution.Y;
	}

	bOutChanged = (GetScreenResolution() != TargetResolution) || bWindowSizeMismatch;
	if (bOutChanged)
	{
		SetScreenResolution(TargetResolution);
		if (GameWindow.IsValid() && GameWindow->GetWindowMode() == EWindowMode::Windowed)
		{
			SetFullscreenMode(EWindowMode::Windowed);
			ApplyResolutionSettings(false);
			ConfirmVideoMode();
		}
	}

	return true;
}

bool UMCGameUserSettings::TryGetDisplayFrameRateLimit(FGameplayTag& OutOptionTag) const
{
	const float CurrentLimit = GetFrameRateLimit();
	for (const FFrameRatePresetEntry& Entry : GetFrameRatePresets())
	{
		if (FMath::IsNearlyEqual(CurrentLimit, Entry.FrameRateLimit))
		{
			OutOptionTag = Entry.OptionTag;
			return true;
		}
	}

	return false;
}

bool UMCGameUserSettings::TrySetDisplayFrameRateLimit(FGameplayTag InOptionTag, bool& bOutChanged)
{
	bool bFoundPreset = false;
	float TargetLimit = 0.0f;
	for (const FFrameRatePresetEntry& Entry : GetFrameRatePresets())
	{
		if (InOptionTag.MatchesTagExact(Entry.OptionTag))
		{
			TargetLimit = Entry.FrameRateLimit;
			bFoundPreset = true;
			break;
		}
	}

	if (bFoundPreset == false)
	{
		return false;
	}

	bOutChanged = (FMath::IsNearlyEqual(GetFrameRateLimit(), TargetLimit) == false);
	if (bOutChanged)
	{
		SetFrameRateLimit(TargetLimit);
		Super::ApplyNonResolutionSettings();
	}

	return true;
}

bool UMCGameUserSettings::TryGetDisplayVSync(FGameplayTag& OutOptionTag) const
{
	OutOptionTag = IsVSyncEnabled() ? MCGameplayTags::SettingOptionCommonOn : MCGameplayTags::SettingOptionCommonOff;
	return true;
}

bool UMCGameUserSettings::TrySetDisplayVSync(FGameplayTag InOptionTag, bool& bOutChanged)
{
	bool bTargetEnabled = false;
	if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionCommonOff))
	{
		bTargetEnabled = false;
	}
	else if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionCommonOn))
	{
		bTargetEnabled = true;
	}
	else
	{
		return false;
	}

	bOutChanged = (IsVSyncEnabled() != bTargetEnabled);
	if (bOutChanged)
	{
		SetVSyncEnabled(bTargetEnabled);
		Super::ApplyNonResolutionSettings();
	}

	return true;
}

float UMCGameUserSettings::GetCurrentRenderScale() const
{
	return ScalabilityQuality.ResolutionQuality > 0.0f ? ScalabilityQuality.ResolutionQuality : 100.0f;
}

bool UMCGameUserSettings::TryGetGraphicPreset(FGameplayTag& OutOptionTag) const
{
	if (GraphicSettings.bUseCustomPreset)
	{
		OutOptionTag = MCGameplayTags::SettingOptionQualityCustom;
		return true;
	}

	const int32 OverallLevel = GetOverallScalabilityLevel();
	if (OverallLevel == INDEX_NONE)
	{
		OutOptionTag = MCGameplayTags::SettingOptionQualityCustom;
		return true;
	}

	Scalability::FQualityLevels ExpectedLevels;
	ExpectedLevels.SetFromSingleQualityLevel(OverallLevel);
	if (FMath::RoundToInt(GetCurrentRenderScale()) != FMath::RoundToInt(ExpectedLevels.ResolutionQuality))
	{
		OutOptionTag = MCGameplayTags::SettingOptionQualityCustom;
		return true;
	}

	if (TryConvertQualityLevelToTag(OverallLevel, OutOptionTag) == false)
	{
		OutOptionTag = MCGameplayTags::SettingOptionQualityCustom;
	}

	return true;
}

bool UMCGameUserSettings::TrySetGraphicPreset(FGameplayTag InOptionTag, bool& bOutChanged)
{
	if (InOptionTag.MatchesTagExact(MCGameplayTags::SettingOptionQualityCustom))
	{
		bOutChanged = (GraphicSettings.bUseCustomPreset == false);
		GraphicSettings.bUseCustomPreset = true;
		return true;
	}

	int32 TargetLevel = 0;
	if (TryConvertTagToQualityLevel(InOptionTag, TargetLevel) == false)
	{
		return false;
	}

	FGameplayTag CurrentPresetTag;
	TryGetGraphicPreset(CurrentPresetTag);
	bOutChanged = (CurrentPresetTag.MatchesTagExact(InOptionTag) == false) || (GetOverallScalabilityLevel() != TargetLevel);
	if (bOutChanged)
	{
		GraphicSettings.bUseCustomPreset = false;
		SetOverallScalabilityLevel(TargetLevel);
		SetResolutionScaleValueEx(FMath::RoundToFloat(ScalabilityQuality.ResolutionQuality));
		Super::ApplyNonResolutionSettings();
	}

	return true;
}

bool UMCGameUserSettings::TryGetGraphicRenderScale(float& OutValue) const
{
	OutValue = FMath::RoundToFloat(GetCurrentRenderScale());
	return true;
}

bool UMCGameUserSettings::TrySetGraphicRenderScale(float InValue, bool& bOutChanged)
{
	const float TargetScale = FMath::RoundToFloat(InValue);
	bOutChanged = (FMath::IsNearlyEqual(FMath::RoundToFloat(GetCurrentRenderScale()), TargetScale) == false)
		|| GraphicSettings.bUseCustomPreset;
	if (bOutChanged)
	{
		GraphicSettings.bUseCustomPreset = false;
		SetResolutionScaleValueEx(TargetScale);
		Super::ApplyNonResolutionSettings();
	}

	return true;
}

void UMCGameUserSettings::BroadcastGraphicSubSettingsChanged()
{
	OnSettingChanged.Broadcast(MCGameplayTags::SettingGraphicRenderScale);
	OnSettingChanged.Broadcast(MCGameplayTags::SettingGraphicShadowQuality);
	OnSettingChanged.Broadcast(MCGameplayTags::SettingGraphicTextureQuality);
	OnSettingChanged.Broadcast(MCGameplayTags::SettingGraphicAntiAliasingQuality);
}

void UMCGameUserSettings::ApplyGamepadVibrationIntensity()
{
	if (GEngine == nullptr)
	{
		return;
	}

	const float ClampedScale = FMath::Clamp(GamepadSettings.VibrationIntensity, 0.0f, 1.0f);
	for (const FWorldContext& WorldContext : GEngine->GetWorldContexts())
	{
		const UWorld* World = WorldContext.World();
		if (World == nullptr || World->IsGameWorld() == false)
		{
			continue;
		}

		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			if (APlayerController* PlayerController = It->Get())
			{
				if (PlayerController->IsLocalController())
				{
					PlayerController->ForceFeedbackScale = ClampedScale;
				}
			}
		}
	}
}

void UMCGameUserSettings::ApplyGamepadStickLayout()
{
	if (GEngine == nullptr)
	{
		return;
	}

	for (const FWorldContext& WorldContext : GEngine->GetWorldContexts())
	{
		const UWorld* World = WorldContext.World();
		if (World == nullptr || World->IsGameWorld() == false)
		{
			continue;
		}

		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			if (AMyCommonUIPlayerController* PlayerController = Cast<AMyCommonUIPlayerController>(It->Get()))
			{
				PlayerController->ApplyGamepadStickLayout();
			}
		}
	}
}

void UMCGameUserSettings::ApplyGamepadButtonIconStyle()
{
	if (GEngine == nullptr)
	{
		return;
	}

	for (const FWorldContext& WorldContext : GEngine->GetWorldContexts())
	{
		const UWorld* World = WorldContext.World();
		if (World == nullptr || World->IsGameWorld() == false)
		{
			continue;
		}

		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			if (AMyCommonUIPlayerController* PlayerController = Cast<AMyCommonUIPlayerController>(It->Get()))
			{
				PlayerController->ApplyGamepadButtonIconStyle(GamepadSettings.ButtonIconStyle);
			}
		}
	}
}
