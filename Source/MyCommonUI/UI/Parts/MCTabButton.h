#pragma once

#include "CommonButtonBase.h"
#include "MCTabButton.generated.h"

class UCommonTextBlock;

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCTabButton : public UCommonButtonBase
{
	GENERATED_BODY()

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeOnCurrentTextStyleChanged() override;

private:
	void ApplyLabelTextStyle();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> LabelText;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	FText ButtonLabel;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	FName TextRowName;
};
