#include "UI/Parts/MCHoldProgressButton.h"
#include "CommonInputBaseTypes.h"
#include "CommonTextBlock.h"
#include "Components/ProgressBar.h"

UMCHoldProgressButton::UMCHoldProgressButton(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer)
{
	HoldData = UCommonUIHoldData::StaticClass();
}

void UMCHoldProgressButton::SetLabelText(const FText& InLabelText)
{
	LabelTextBlock->SetText(InLabelText);
}

void UMCHoldProgressButton::NativeOnActionProgress(float InHeldPercent)
{
	Super::NativeOnActionProgress(InHeldPercent);
	SetHoldProgress(InHeldPercent);
}

void UMCHoldProgressButton::NativeOnReleased()
{
	Super::NativeOnReleased();

	if (HoldRollbackTime <= UE_SMALL_NUMBER)
	{
		SetHoldProgress(0.0f);
	}
}

void UMCHoldProgressButton::NativeOnClicked()
{
	SetHoldProgress(0.0f);
	Super::NativeOnClicked();
}

void UMCHoldProgressButton::SetHoldProgress(float InHeldPercent)
{
	if (HoldProgressBar)
	{
		HoldProgressBar->SetPercent(InHeldPercent);
		HoldProgressBar->SetVisibility(InHeldPercent > 0.0f ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
}
