#include "UI/Menu/MCPauseMenuWidget.h"
#include "CommonButtonBase.h"
#include "CommonInputModeTypes.h"
#include "CommonInputSettings.h"
#include "Engine/EngineBaseTypes.h"
#include "ICommonInputModule.h"
#include "Input/CommonUIInputTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Helper/MCGameplayTags.h"
#include "Helper/MCHelper.h"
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

	const auto BindMouseHoverFocus = [](UCommonButtonBase& InButton)
	{
		InButton.OnHovered().AddStatic(&FMCHelper::FocusWidgetOnMouseHover, static_cast<UUserWidget*>(&InButton));
	};
	BindMouseHoverFocus(*ResumeButton);
	BindMouseHoverFocus(*SettingsButton);
	BindMouseHoverFocus(*ReturnToTitleButton);
	BindMouseHoverFocus(*QuitGameButton);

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
	if (UMCRootLayout* RootLayout = FMCHelper::GetRootLayout(this))
	{
		RootLayout->PushSettingsScreen();
	}
}

void UMCPauseMenuWidget::OnReturnToTitleButtonClicked()
{
	FMCHelper::ShowPopup(this, TEXT("ConfirmReturnToTitle"), FOnPopupResult::CreateUObject(this, &ThisClass::OnReturnToTitlePopupResult));
}

void UMCPauseMenuWidget::OnReturnToTitlePopupResult(FGameplayTag InPopupResultTag)
{
	if (InPopupResultTag.MatchesTagExact(MCGameplayTags::PopupResultOk))
	{
		UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/MyCommonUI/Level/LV_Title")));
	}
}

void UMCPauseMenuWidget::OnQuitGameButtonClicked()
{	
	FMCHelper::ShowPopup(this, TEXT("ConfirmQuitGame"), FOnPopupResult::CreateUObject(this, &ThisClass::OnQuitGamePopupResult));
}

void UMCPauseMenuWidget::OnQuitGamePopupResult(FGameplayTag InPopupResultTag)
{
	if (InPopupResultTag.MatchesTagExact(MCGameplayTags::PopupResultOk))
	{
		UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
	}
}
