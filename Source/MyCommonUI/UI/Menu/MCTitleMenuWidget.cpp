#include "UI/Menu/MCTitleMenuWidget.h"
#include "CommonButtonBase.h"
#include "CommonInputModeTypes.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "TimerManager.h"

TOptional<FUIInputConfig> UMCTitleMenuWidget::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

void UMCTitleMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	StartGameButton->OnClicked().AddUObject(this, &ThisClass::OnStartGameButtonClicked);
	QuitGameButton->OnClicked().AddUObject(this, &ThisClass::OnQuitGameButtonClicked);

	StartGameButton->SetIsInteractionEnabled(false);
	QuitGameButton->SetIsInteractionEnabled(false);
}

void UMCTitleMenuWidget::NativeOnActivated()
{
	Super::NativeOnActivated();

	if (bInitialInputLockStarted == false)
	{
		if (UWorld* World = GetWorld())
		{
			bInitialInputLockStarted = true;
			FTimerHandle InitialInputLockTimerHandle;
			World->GetTimerManager().SetTimer(InitialInputLockTimerHandle, this, &ThisClass::OnInitialInputLockExpired, 1.f, false);
		}
	}
}

UWidget* UMCTitleMenuWidget::NativeGetDesiredFocusTarget() const
{
	return StartGameButton->IsInteractionEnabled() ? StartGameButton.Get() : nullptr;
}

void UMCTitleMenuWidget::OnInitialInputLockExpired()
{
	StartGameButton->SetIsInteractionEnabled(true);
	QuitGameButton->SetIsInteractionEnabled(true);

	if (IsActivated())
	{
		RequestRefreshFocus();
	}
}

void UMCTitleMenuWidget::OnStartGameButtonClicked()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/MyCommonUI/Level/LV_Test")));
}

void UMCTitleMenuWidget::OnQuitGameButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
