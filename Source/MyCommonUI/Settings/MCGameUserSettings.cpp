#include "Settings/MCGameUserSettings.h"
#include "Containers/ContainerAllocationPolicies.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Helper/MCHelper.h"
#include "Math/UnrealMathUtility.h"
#include "MyCommonUIPlayerController.h"
#include "UObject/UnrealType.h"
#include "Widgets/SWindow.h"

namespace
{
	using FInnerSetPair = TPair<const TCHAR*, void(UMCGameUserSettings::*)()>;

	TArray<FInnerSetPair, TInlineAllocator<32>>& GetRegisteredInnerSetArray()
	{
		static TArray<FInnerSetPair, TInlineAllocator<32>> RegisteredArray;
		return RegisteredArray;
	}
}

UMCGameUserSettings::UMCGameUserSettings()
{
	SetToDefaults();
}

void UMCGameUserSettings::PostInitProperties()
{
	Super::PostInitProperties();

	CacheSettings();
}

void UMCGameUserSettings::SetToDefaults()
{
	Super::SetToDefaults();

	KeyboardMouse_HorizontalMouseSensitivity = 1.0f;
	KeyboardMouse_VerticalMouseSensitivity = 1.0f;
	Gamepad_HorizontalLookSensitivity = 1.0f;
	Gamepad_VerticalLookSensitivity = 1.0f;
	Gamepad_LeftStickDeadZone = 0.2f;
	Gamepad_RightStickDeadZone = 0.2f;
	Gamepad_VibrationIntensity = 1.0f;
	Gamepad_LookResponseExponent = 1.0f;
	Gamepad_InvertVerticalLook = 0;
	Gamepad_InvertHorizontalLook = 0;
	Gamepad_StickLayout = 0;
	Gamepad_ButtonIconStyle = 0;
	Display_WindowMode = EWindowMode::Windowed;
	Display_Resolution = (1920 << 16) | 1080;
	Display_FrameRateLimit = 60;
	Display_VSync = 0;
	Graphic_Preset = 3;
	Graphic_RenderScale = 100.0f;
	Graphic_ShadowQuality = 3;
	Graphic_TextureQuality = 3;
	Graphic_AntiAliasingQuality = 3;

	SetFullscreenMode(EWindowMode::Windowed);
	SetScreenResolution(FMCHelper::DecodeDisplayResolution(Display_Resolution));
	ConfirmVideoMode();
}

void UMCGameUserSettings::ApplyNonResolutionSettings()
{
	SetFrameRateLimit(static_cast<float>(Display_FrameRateLimit));
	SetVSyncEnabled(Display_VSync != 0);
	SetOverallScalabilityLevel(Graphic_Preset);
	SetResolutionScaleValueEx(Graphic_RenderScale);
	SetShadowQuality(Graphic_ShadowQuality);
	SetTextureQuality(Graphic_TextureQuality);
	SetAntiAliasingQuality(Graphic_AntiAliasingQuality);
	Super::ApplyNonResolutionSettings();

	for (const TPair<FName, FCachedFloatSetting>& Pair : CachedFloatSettingMap)
	{
		if (Pair.Value.InnerSetFunc && Pair.Value.InnerSetFunc != &ThisClass::InnerSetGraphic_RenderScale)
		{
			(this->*(Pair.Value.InnerSetFunc))();
		}
	}

	for (const TPair<FName, FCachedIntSetting>& Pair : CachedIntSettingMap)
	{
		if (Pair.Value.InnerSetFunc
			&& Pair.Value.InnerSetFunc != &ThisClass::InnerSetDisplay_WindowMode
			&& Pair.Value.InnerSetFunc != &ThisClass::InnerSetDisplay_Resolution
			&& Pair.Value.InnerSetFunc != &ThisClass::InnerSetDisplay_FrameRateLimit
			&& Pair.Value.InnerSetFunc != &ThisClass::InnerSetDisplay_VSync
			&& Pair.Value.InnerSetFunc != &ThisClass::InnerSetGraphic_Preset
			&& Pair.Value.InnerSetFunc != &ThisClass::InnerSetGraphic_ShadowQuality
			&& Pair.Value.InnerSetFunc != &ThisClass::InnerSetGraphic_TextureQuality
			&& Pair.Value.InnerSetFunc != &ThisClass::InnerSetGraphic_AntiAliasingQuality)
		{
			(this->*(Pair.Value.InnerSetFunc))();
		}
	}
}

UMCGameUserSettings* UMCGameUserSettings::Get()
{
	return GEngine ? Cast<UMCGameUserSettings>(GEngine->GetGameUserSettings()) : nullptr;
}

bool UMCGameUserSettings::HasFloatSettingProperty(FName InPropertyName)
{
	const UMCGameUserSettings* DefaultSettings = GetDefault<UMCGameUserSettings>();
	return DefaultSettings && DefaultSettings->FindCachedFloatSetting(InPropertyName) != nullptr;
}

bool UMCGameUserSettings::HasIntSettingProperty(FName InPropertyName)
{
	const UMCGameUserSettings* DefaultSettings = GetDefault<UMCGameUserSettings>();
	return DefaultSettings && DefaultSettings->FindCachedIntSetting(InPropertyName) != nullptr;
}

bool UMCGameUserSettings::TryGetFloatSetting(FName InPropertyName, float& OutValue) const
{
	const FCachedFloatSetting* CachedSetting = FindCachedFloatSetting(InPropertyName);
	if (CachedSetting == nullptr || CachedSetting->Property == nullptr)
	{
		return false;
	}

	OutValue = CachedSetting->Property->GetPropertyValue_InContainer(this);
	return true;
}

bool UMCGameUserSettings::TrySetFloatSetting(FName InPropertyName, float InValue)
{
	const FCachedFloatSetting* CachedSetting = FindCachedFloatSetting(InPropertyName);
	if (CachedSetting == nullptr || CachedSetting->Property == nullptr)
	{
		return false;
	}

	const float CurrentValue = CachedSetting->Property->GetPropertyValue_InContainer(this);
	if (FMath::IsNearlyEqual(CurrentValue, InValue) == false)
	{
		CachedSetting->Property->SetPropertyValue_InContainer(this, InValue);

		if (CachedSetting->InnerSetFunc)
		{
			(this->*(CachedSetting->InnerSetFunc))();
		}

		SaveSettings();
		OnSettingChanged.Broadcast(InPropertyName);
	}

	return true;
}

bool UMCGameUserSettings::TryGetIntSetting(FName InPropertyName, int32& OutValue) const
{
	const FCachedIntSetting* CachedSetting = FindCachedIntSetting(InPropertyName);
	if (CachedSetting == nullptr || CachedSetting->Property == nullptr)
	{
		return false;
	}

	OutValue = CachedSetting->Property->GetPropertyValue_InContainer(this);
	if (InPropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, Display_WindowMode))
	{
		if (const TSharedPtr<SWindow> GameWindow = FMCHelper::GetDisplayGameWindow())
		{
			OutValue = GameWindow->GetWindowMode() == EWindowMode::Windowed
				? EWindowMode::Windowed : EWindowMode::WindowedFullscreen;
		}
	}

	return true;
}

bool UMCGameUserSettings::TrySetIntSetting(FName InPropertyName, int32 InValue)
{
	const FCachedIntSetting* CachedSetting = FindCachedIntSetting(InPropertyName);
	if (CachedSetting == nullptr || CachedSetting->Property == nullptr)
	{
		return false;
	}

	const bool bIsWindowMode = InPropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, Display_WindowMode);
	bool bDisplayChanged = false;
	if (bIsWindowMode)
	{
		const TSharedPtr<SWindow> GameWindow = FMCHelper::GetDisplayGameWindow();
		if (GameWindow.IsValid() == false)
		{
			return false;
		}

		bDisplayChanged = GameWindow->GetWindowMode() != InValue;
	}

	if (bIsWindowMode && InValue != EWindowMode::Windowed && InValue != EWindowMode::WindowedFullscreen)
	{
		return false;
	}

	if (InPropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, Display_Resolution))
	{
		const FIntPoint Resolution = FMCHelper::DecodeDisplayResolution(InValue);
		if (Resolution.X <= 0 || Resolution.Y <= 0)
		{
			return false;
		}

		if (const TSharedPtr<SWindow> GameWindow = FMCHelper::GetDisplayGameWindow())
		{
			if (GameWindow->GetWindowMode() == EWindowMode::Windowed)
			{
				const FVector2f WindowSize = GameWindow->GetClientRectInScreen().GetSize2f();
				bDisplayChanged = FMath::RoundToInt(WindowSize.X) != Resolution.X
					|| FMath::RoundToInt(WindowSize.Y) != Resolution.Y;
			}
		}
	}

	const int32 CurrentValue = CachedSetting->Property->GetPropertyValue_InContainer(this);
	const bool bReapplyGraphicPreset = CachedSetting->InnerSetFunc == &ThisClass::InnerSetGraphic_Preset
		&& GetOverallScalabilityLevel() != InValue;
	if (CurrentValue != InValue || bDisplayChanged || bReapplyGraphicPreset)
	{
		CachedSetting->Property->SetPropertyValue_InContainer(this, InValue);

		if (CachedSetting->InnerSetFunc)
		{
			(this->*(CachedSetting->InnerSetFunc))();
		}

		SaveSettings();
		OnSettingChanged.Broadcast(InPropertyName);
	}

	return true;
}

bool UMCGameUserSettings::RegisterInnerSet(const TCHAR* InPropertyName, FInnerSetFunc InFunc)
{
	GetRegisteredInnerSetArray().Emplace(InPropertyName, InFunc);
	return true;
}

UMCGameUserSettings::FInnerSetFunc UMCGameUserSettings::FindInnerSet(FName InPropertyName)
{
	for (const FInnerSetPair& Pair : GetRegisteredInnerSetArray())
	{
		if (Pair.Key && InPropertyName == Pair.Key)
		{
			return Pair.Value;
		}
	}

	return nullptr;
}

void UMCGameUserSettings::CacheSettings()
{
	CachedFloatSettingMap.Reset();
	CachedIntSettingMap.Reset();

	for (TFieldIterator<FFloatProperty> It(GetClass(), EFieldIteratorFlags::ExcludeSuper); It; ++It)
	{
		const FFloatProperty* FloatProperty = *It;
		if (FloatProperty == nullptr || FloatProperty->HasAnyPropertyFlags(CPF_Config) == false)
		{
			continue;
		}

		const FName PropertyName = FloatProperty->GetFName();

		CachedFloatSettingMap.Add(PropertyName, FCachedFloatSetting{ FloatProperty, FindInnerSet(PropertyName) });
	}

	for (TFieldIterator<FIntProperty> It(GetClass(), EFieldIteratorFlags::ExcludeSuper); It; ++It)
	{
		const FIntProperty* IntProperty = *It;
		if (IntProperty == nullptr || IntProperty->HasAnyPropertyFlags(CPF_Config) == false)
		{
			continue;
		}

		const FName PropertyName = IntProperty->GetFName();
		CachedIntSettingMap.Add(PropertyName, FCachedIntSetting{ IntProperty, FindInnerSet(PropertyName) });
	}
}

const UMCGameUserSettings::FCachedFloatSetting* UMCGameUserSettings::FindCachedFloatSetting(FName InPropertyName) const
{
	if (InPropertyName.IsNone())
	{
		return nullptr;
	}

	return CachedFloatSettingMap.Find(InPropertyName);
}

const UMCGameUserSettings::FCachedIntSetting* UMCGameUserSettings::FindCachedIntSetting(FName InPropertyName) const
{
	if (InPropertyName.IsNone())
	{
		return nullptr;
	}

	return CachedIntSettingMap.Find(InPropertyName);
}

void UMCGameUserSettings::InnerSetGamepad_VibrationIntensity()
{
	if (GEngine == nullptr)
	{
		return;
	}

	const float ClampedScale = FMath::Clamp(Gamepad_VibrationIntensity, 0.0f, 1.0f);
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

void UMCGameUserSettings::InnerSetGamepad_StickLayout()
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

void UMCGameUserSettings::InnerSetGamepad_ButtonIconStyle()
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
				PlayerController->ApplyGamepadButtonIconStyle(Gamepad_ButtonIconStyle);
			}
		}
	}
}

void UMCGameUserSettings::InnerSetDisplay_WindowMode()
{
	SetFullscreenMode(static_cast<EWindowMode::Type>(Display_WindowMode));
	if (Display_WindowMode == EWindowMode::Windowed)
	{
		const FIntPoint Resolution = FMCHelper::DecodeDisplayResolution(Display_Resolution);
		if (Resolution.X > 0 && Resolution.Y > 0)
		{
			SetScreenResolution(Resolution);
		}
	}

	ApplyResolutionSettings(false);
	ConfirmVideoMode();
}

void UMCGameUserSettings::InnerSetDisplay_Resolution()
{
	const TSharedPtr<SWindow> GameWindow = FMCHelper::GetDisplayGameWindow();
	if (GameWindow.IsValid() == false || GameWindow->GetWindowMode() != EWindowMode::Windowed)
	{
		return;
	}

	SetFullscreenMode(EWindowMode::Windowed);
	const FIntPoint Resolution = FMCHelper::DecodeDisplayResolution(Display_Resolution);
	if (Resolution.X > 0 && Resolution.Y > 0)
	{
		SetScreenResolution(Resolution);
	}

	ApplyResolutionSettings(false);
	ConfirmVideoMode();
}

void UMCGameUserSettings::InnerSetDisplay_FrameRateLimit()
{
	SetFrameRateLimit(static_cast<float>(Display_FrameRateLimit));
	
	Super::ApplyNonResolutionSettings();
}

void UMCGameUserSettings::InnerSetDisplay_VSync()
{
	SetVSyncEnabled(Display_VSync != 0);
	
	Super::ApplyNonResolutionSettings();
}

void UMCGameUserSettings::InnerSetGraphic_Preset()
{
	SetOverallScalabilityLevel(Graphic_Preset);
	Graphic_RenderScale = ScalabilityQuality.ResolutionQuality;
	Graphic_ShadowQuality = GetShadowQuality();
	Graphic_TextureQuality = GetTextureQuality();
	Graphic_AntiAliasingQuality = GetAntiAliasingQuality();

	SetResolutionScaleValueEx(Graphic_RenderScale);
	Super::ApplyNonResolutionSettings();

	OnSettingChanged.Broadcast(GET_MEMBER_NAME_CHECKED(ThisClass, Graphic_RenderScale));
	OnSettingChanged.Broadcast(GET_MEMBER_NAME_CHECKED(ThisClass, Graphic_ShadowQuality));
	OnSettingChanged.Broadcast(GET_MEMBER_NAME_CHECKED(ThisClass, Graphic_TextureQuality));
	OnSettingChanged.Broadcast(GET_MEMBER_NAME_CHECKED(ThisClass, Graphic_AntiAliasingQuality));
}

void UMCGameUserSettings::InnerSetGraphic_RenderScale()
{
	SetResolutionScaleValueEx(Graphic_RenderScale);
	
	Super::ApplyNonResolutionSettings();
}

void UMCGameUserSettings::InnerSetGraphic_ShadowQuality()
{
	SetShadowQuality(Graphic_ShadowQuality);
	
	Super::ApplyNonResolutionSettings();
}

void UMCGameUserSettings::InnerSetGraphic_TextureQuality()
{
	SetTextureQuality(Graphic_TextureQuality);
	
	Super::ApplyNonResolutionSettings();
}

void UMCGameUserSettings::InnerSetGraphic_AntiAliasingQuality()
{
	SetAntiAliasingQuality(Graphic_AntiAliasingQuality);
	
	Super::ApplyNonResolutionSettings();
}
