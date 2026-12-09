#include "UI/Menu/MCPauseMenuWidget.h"
#include "CommonButtonBase.h"
#include "CommonInputModeTypes.h"
#include "CommonInputSettings.h"
#include "Engine/EngineBaseTypes.h"
#include "ICommonInputModule.h"
#include "Input/CommonUIInputTypes.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UI/MCRootLayout.h"

UMCPauseMenuWidget::UMCPauseMenuWidget(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer)
{
	bIsBackHandler = true;
	bAutoRestoreFocus = true;
}

TOptional<FUIInputConfig> UMCPauseMenuWidget::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

void UMCPauseMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	ResumeButton->OnClicked().AddUObject(this, &ThisClass::OnResumeButtonClicked);
	SettingsButton->OnClicked().AddUObject(this, &ThisClass::OnSettingsButtonClicked);
	ReturnToTitleButton->OnClicked().AddUObject(this, &ThisClass::OnReturnToTitleButtonClicked);
	QuitGameButton->OnClicked().AddUObject(this, &ThisClass::OnQuitGameButtonClicked);

	const FDataTableRowHandle ConfirmAction = ICommonInputModule::GetSettings().GetDefaultClickAction();
	if (ConfirmAction.IsNull() == false)
	{
		// Slate handles confirmation on the focused button. This binding exposes its prompt to the action bar.
		FBindUIActionArgs ConfirmActionArgs(ConfirmAction, true, FSimpleDelegate::CreateLambda([] {}));
		ConfirmActionArgs.bConsumeInput = false;
		RegisterUIActionBinding(ConfirmActionArgs);
	}
}

UWidget* UMCPauseMenuWidget::NativeGetDesiredFocusTarget() const
{
	return ResumeButton;
}

void UMCPauseMenuWidget::OnResumeButtonClicked()
{
	DeactivateWidget();
}

void UMCPauseMenuWidget::OnSettingsButtonClicked()
{
	if (UMCRootLayout* RootLayout = UMCRootLayout::Get(this))
	{
		RootLayout->OpenSettingsScreen();
	}
}

void UMCPauseMenuWidget::OnReturnToTitleButtonClicked()
{
}

void UMCPauseMenuWidget::OnQuitGameButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
