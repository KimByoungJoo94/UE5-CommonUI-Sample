// Copyright Epic Games, Inc. All Rights Reserved.


#include "MyCommonUIPlayerController.h"
#include "CommonInputBaseTypes.h"
#include "CommonInputSubsystem.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "InputCoreTypes.h"
#include "Blueprint/UserWidget.h"
#include "Input/MCInputModifier_SettingDeadZone.h"
#include "MyCommonUI.h"
#include "Settings/MCGameUserSettings.h"
#include "UI/MCRootLayout.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "Widgets/Input/SVirtualJoystick.h"

void AMyCommonUIPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController() && ShouldUseTouchControls())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogMyCommonUI, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}

	/* MC 기본 템플릿과 구분 */
	InitializeRootLayout();
	/* ~MC */
}

void AMyCommonUIPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (SwappedStickMappingContext)
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			if (InputSubsystem->HasMappingContext(SwappedStickMappingContext))
			{
				InputSubsystem->RemoveMappingContext(SwappedStickMappingContext);
			}
		}
	}

	Super::EndPlay(EndPlayReason);
}

void AMyCommonUIPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}

		/* MC 기본 템플릿과 구분 */
		ApplyGamepadStickLayout();

		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
		{
			EnhancedInputComponent->BindAction(ControllerInputData.OpenSettingAction, ETriggerEvent::Started, this, &ThisClass::OnOpenPauseMenuActionStarted);
		}
		/* ~MC */
	}
}

bool AMyCommonUIPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

/* MC 기본 템플릿과 구분 */
void AMyCommonUIPlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();

	if (IsLocalController())
	{
		if (const UMCGameUserSettings* GameUserSettings = UMCGameUserSettings::Get())
		{
			const FMCGamepadSettingData& GamepadSettings = GameUserSettings->GetGamepadSettings();
			ForceFeedbackScale = FMath::Clamp(GamepadSettings.VibrationIntensity, 0.0f, 1.0f);
			ApplyGamepadButtonIconStyle(GamepadSettings.ButtonIconStyle);
		}
	}

	const UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (InputSubsystem == nullptr)
	{
		return;
	}

	if (UEnhancedInputUserSettings* UserSettings = InputSubsystem->GetUserSettings())
	{
		for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
		{
			if (CurrentContext != nullptr)
			{
				UserSettings->RegisterInputMappingContext(CurrentContext);
			}
		}
	}
}

void AMyCommonUIPlayerController::ApplyGamepadStickLayout()
{
	if (IsLocalPlayerController() == false)
	{
		return;
	}

	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	const UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get();
	if (InputSubsystem == nullptr || UserSettings == nullptr)
	{
		return;
	}

	const bool bSwapSticks = UserSettings->GetGamepadSettings().StickLayout == EMCGamepadStickLayout::Swapped;
	if (bSwapSticks && SwappedStickMappingContext == nullptr)
	{
		CreateSwappedStickMappingContext(*InputSubsystem);
	}

	if (SwappedStickMappingContext == nullptr)
	{
		return;
	}

	UInputMappingContext* PreviousContext = bSwapSticks ? DefaultStickMappingContext.Get() : SwappedStickMappingContext.Get();
	UInputMappingContext* DesiredContext = bSwapSticks ? SwappedStickMappingContext.Get() : DefaultStickMappingContext.Get();
	int32 Priority = 0;
	if (InputSubsystem->HasMappingContext(PreviousContext, Priority) == false)
	{
		return;
	}

	InputSubsystem->RemoveMappingContext(PreviousContext);
	if (InputSubsystem->HasMappingContext(DesiredContext) == false)
	{
		InputSubsystem->AddMappingContext(DesiredContext, Priority);
	}
}

void AMyCommonUIPlayerController::ApplyGamepadButtonIconStyle(EMCGamepadButtonIconStyle InIconStyle) const
{
	UCommonInputSubsystem* CommonInputSubsystem = ULocalPlayer::GetSubsystem<UCommonInputSubsystem>(GetLocalPlayer());
	const UCommonInputPlatformSettings* PlatformSettings = UCommonInputPlatformSettings::Get();
	if (CommonInputSubsystem == nullptr || PlatformSettings == nullptr || PlatformSettings->CanChangeGamepadType() == false)
	{
		return;
	}

	FName GamepadName = FCommonInputDefaults::GamepadGeneric;
	switch (InIconStyle)
	{
	case EMCGamepadButtonIconStyle::PlayStation:
		GamepadName = FName(TEXT("PlayStation"));
		break;
	case EMCGamepadButtonIconStyle::Nintendo:
		GamepadName = FName(TEXT("Nintendo"));
		break;
	case EMCGamepadButtonIconStyle::Xbox:
	default:
		break;
	}

	if (CommonInputSubsystem->GetCurrentGamepadName() != GamepadName)
	{
		CommonInputSubsystem->SetGamepadInputType(GamepadName);
	}
}

void AMyCommonUIPlayerController::CreateSwappedStickMappingContext(const UEnhancedInputLocalPlayerSubsystem& InInputSubsystem)
{
	for (UInputMappingContext* Context : DefaultMappingContexts)
	{
		if (Context == nullptr || InInputSubsystem.HasMappingContext(Context) == false)
		{
			continue;
		}

		const TArray<FEnhancedActionKeyMapping>& MappingArray = Context->GetMappings();
		const int32 LeftMappingIndex = MappingArray.IndexOfByPredicate([](const FEnhancedActionKeyMapping& Mapping)
		{
			return Mapping.Key == EKeys::Gamepad_Left2D;
		});
		const int32 RightMappingIndex = MappingArray.IndexOfByPredicate([](const FEnhancedActionKeyMapping& Mapping)
		{
			return Mapping.Key == EKeys::Gamepad_Right2D;
		});
		if (LeftMappingIndex == INDEX_NONE || RightMappingIndex == INDEX_NONE)
		{
			continue;
		}

		DefaultStickMappingContext = Context;
		SwappedStickMappingContext = DuplicateObject<UInputMappingContext>(Context, this);

		FEnhancedActionKeyMapping& LeftMapping = SwappedStickMappingContext->GetMapping(LeftMappingIndex);
		FEnhancedActionKeyMapping& RightMapping = SwappedStickMappingContext->GetMapping(RightMappingIndex);
		Swap(LeftMapping.Key, RightMapping.Key);

		for (UInputModifier* Modifier : LeftMapping.Modifiers)
		{
			if (UMCInputModifier_SettingDeadZone* DeadZone = Cast<UMCInputModifier_SettingDeadZone>(Modifier))
			{
				DeadZone->StickType = EMCDeadZoneStick::RightStick;
			}
		}
		for (UInputModifier* Modifier : RightMapping.Modifiers)
		{
			if (UMCInputModifier_SettingDeadZone* DeadZone = Cast<UMCInputModifier_SettingDeadZone>(Modifier))
			{
				DeadZone->StickType = EMCDeadZoneStick::LeftStick;
			}
		}
		return;
	}
}

void AMyCommonUIPlayerController::PushTitleMenu()
{
	if (IsLocalPlayerController() == false)
	{
		return;
	}

	bTitleMenuRequested = true;
	if (RootLayout)
	{
		RootLayout->PushTitleMenu();
	}
}

void AMyCommonUIPlayerController::InitializeRootLayout()
{
	if (IsLocalPlayerController() && RootLayoutClass.Get())
	{
		RootLayout = CreateWidget<UMCRootLayout>(this, RootLayoutClass);
		if (RootLayout)
		{
			RootLayout->AddToPlayerScreen();
			if (bTitleMenuRequested)
			{
				RootLayout->PushTitleMenu();
			}
		}
	}
}

void AMyCommonUIPlayerController::OnOpenPauseMenuActionStarted()
{
	if (RootLayout && bTitleMenuRequested == false)
	{
		RootLayout->PushPauseMenu();
	}
}

void AMyCommonUIPlayerController::TestVibration()
{
#if !UE_BUILD_SHIPPING
	PlayDynamicForceFeedback(1.0f, 1.0f, true, true, true, true);
#endif
}
/* ~MC */
