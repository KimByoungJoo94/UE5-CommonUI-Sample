#pragma once

#include "UI/Menu/MCMenuWidget.h"
#include "MCTitleMenuWidget.generated.h"

class UCommonButtonBase;

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCTitleMenuWidget : public UMCMenuWidget
{
	GENERATED_BODY()

public:
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

private:
	void OnInitialInputLockExpired();
	void OnStartGameButtonClicked();
	void OnQuitGameButtonClicked();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> StartGameButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> QuitGameButton;

	bool bInitialInputLockStarted = false;
};
