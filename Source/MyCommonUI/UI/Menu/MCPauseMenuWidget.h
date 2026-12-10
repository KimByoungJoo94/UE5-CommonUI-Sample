#pragma once

#include "UI/Menu/MCMenuWidget.h"
#include "MCPauseMenuWidget.generated.h"

class UCommonButtonBase;
struct FGameplayTag;

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCPauseMenuWidget : public UMCMenuWidget
{
	GENERATED_BODY()

public:
	UMCPauseMenuWidget(const FObjectInitializer& InObjectInitializer);

	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

protected:
	virtual void NativeOnInitialized() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

private:
	void OnResumeButtonClicked();
	void OnSettingsButtonClicked();
	void OnReturnToTitleButtonClicked();
	void OnQuitGameButtonClicked();
	void OnReturnToTitlePopupResult(FGameplayTag InPopupResultTag);
	void OnQuitGamePopupResult(FGameplayTag InPopupResultTag);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> ResumeButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> SettingsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> ReturnToTitleButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> QuitGameButton;
};
