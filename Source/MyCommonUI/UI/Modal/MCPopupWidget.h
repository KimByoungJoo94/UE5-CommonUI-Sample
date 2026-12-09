#pragma once

#include "GameplayTagContainer.h"
#include "UI/Modal/MCModalWidget.h"
#include "MCPopupWidget.generated.h"

class UCommonTextBlock;
class UHorizontalBox;
class UMCHoldProgressButton;

DECLARE_DELEGATE_OneParam(FOnPopupResult, FGameplayTag /*InPopupResultTag*/);

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCPopupWidget : public UMCModalWidget
{
	GENERATED_BODY()

public:
	UMCPopupWidget(const FObjectInitializer& InObjectInitializer);

	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
	bool InitializePopup(FName InPopupRowName, FOnPopupResult InOnPopupResult);

protected:
	virtual void NativeOnInitialized() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

private:
	void HandlePopupResult(FGameplayTag InPopupResultTag);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> QuestionTextBlock;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> ButtonContainer;

	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TSubclassOf<UMCHoldProgressButton> PopupButtonClass;

	UPROPERTY(Transient)
	TObjectPtr<UMCHoldProgressButton> DefaultFocusButton;

	FOnPopupResult OnPopupResult;
};
