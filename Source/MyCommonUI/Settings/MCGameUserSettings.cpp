#include "Settings/MCGameUserSettings.h"
#include "Containers/ContainerAllocationPolicies.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Math/UnrealMathUtility.h"
#include "MyCommonUIPlayerController.h"
#include "UObject/UnrealType.h"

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
}

void UMCGameUserSettings::ApplyNonResolutionSettings()
{
	Super::ApplyNonResolutionSettings();

	for (const TPair<FName, FCachedFloatSetting>& Pair : CachedFloatSettingMap)
	{
		if (Pair.Value.InnerSetFunc)
		{
			(this->*(Pair.Value.InnerSetFunc))();
		}
	}

	for (const TPair<FName, FCachedIntSetting>& Pair : CachedIntSettingMap)
	{
		if (Pair.Value.InnerSetFunc)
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
	return true;
}

bool UMCGameUserSettings::TrySetIntSetting(FName InPropertyName, int32 InValue)
{
	const FCachedIntSetting* CachedSetting = FindCachedIntSetting(InPropertyName);
	if (CachedSetting == nullptr || CachedSetting->Property == nullptr)
	{
		return false;
	}

	const int32 CurrentValue = CachedSetting->Property->GetPropertyValue_InContainer(this);
	if (CurrentValue != InValue)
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
