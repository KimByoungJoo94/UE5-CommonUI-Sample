#pragma once

#include "CommonButtonBase.h"
#include "MCHoldProgressButton.generated.h"

class UCommonTextBlock;
class UProgressBar;

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCHoldProgressButton : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UMCHoldProgressButton(const FObjectInitializer& InObjectInitializer);

	void SetLabelText(const FText& InLabelText);

protected:
	virtual void NativeOnActionProgress(float InHeldPercent) override;
	virtual void NativeOnReleased() override;
	virtual void NativeOnClicked() override;

private:
	void SetHoldProgress(float InHeldPercent);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> LabelTextBlock;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HoldProgressBar;
};
