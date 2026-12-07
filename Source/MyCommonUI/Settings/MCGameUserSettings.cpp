#include "Settings/MCGameUserSettings.h"
#include "Containers/ContainerAllocationPolicies.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Math/UnrealMathUtility.h"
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

	CacheFloatSettings();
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

bool UMCGameUserSettings::RegisterInnerSet(const TCHAR* InPropertyName, FInnerSetFunc InFunc)
{
	GetRegisteredInnerSetArray().Emplace(InPropertyName, InFunc);
	return true;
}

void UMCGameUserSettings::CacheFloatSettings()
{
	CachedFloatSettingMap.Reset();

	const TArray<FInnerSetPair, TInlineAllocator<32>>& RegisteredInnerSets = GetRegisteredInnerSetArray();

	for (TFieldIterator<FFloatProperty> It(GetClass(), EFieldIteratorFlags::ExcludeSuper); It; ++It)
	{
		const FFloatProperty* FloatProperty = *It;
		if (FloatProperty == nullptr || FloatProperty->HasAnyPropertyFlags(CPF_Config) == false)
		{
			continue;
		}

		const FName PropertyName = FloatProperty->GetFName();

		FCachedFloatSetting Entry;
		Entry.Property = FloatProperty;

		for (const FInnerSetPair& Pair : RegisteredInnerSets)
		{
			if (Pair.Key && PropertyName == Pair.Key)
			{
				Entry.InnerSetFunc = Pair.Value;
				break;
			}
		}

		CachedFloatSettingMap.Add(PropertyName, Entry);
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
