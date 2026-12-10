#pragma once

#include "CommonActivatableWidget.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "UI/Modal/MCPopupWidget.h"
#include "MCRootLayout.generated.h"

class UMCPauseMenuWidget;
class UMCTitleMenuWidget;

// 플레이어 화면 최상위 레이아웃 (화면 탐색과 팝업 스택 관리)
UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCRootLayout : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	void PushSettingsScreen();
	void PushPauseMenu();
	void PushTitleMenu();
	UMCPopupWidget* PushPopup(FName InPopupRowName, FOnPopupResult InOnPopupResult);

	template <typename WidgetT = UCommonActivatableWidget>
	WidgetT* PushModalWidget(TSubclassOf<UCommonActivatableWidget> InModalWidgetClass)
	{
		return ModalStack ? ModalStack->AddWidget<WidgetT>(InModalWidgetClass) : nullptr;
	}

	template <typename WidgetT = UCommonActivatableWidget>
	WidgetT* PushModalWidget(TSubclassOf<UCommonActivatableWidget> InModalWidgetClass, TFunctionRef<void(WidgetT&)> InInitFunc)
	{
		return ModalStack ? ModalStack->AddWidget<WidgetT>(InModalWidgetClass, InInitFunc) : nullptr;
	}

protected:
	virtual void NativeOnInitialized() override;

private:
	void OnDisplayedModalWidgetChanged(UCommonActivatableWidget* InDisplayedModalWidget);
	bool ShouldBlockWidgetStackPush() const;

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UUserWidget> WBP_PlayerHUD;

	// 메뉴와 화면의 탐색 스택 (일시정지 메뉴, 설정 화면 등)
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetStack> WidgetStack;

	// 화면 위에 겹쳐 뜨는 팝업용 모달 스택 (키 입력 대기, 확인 창 등)
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetStack> ModalStack;

private:
	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TSubclassOf<UMCTitleMenuWidget> TitleMenuClass;

	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TSubclassOf<UMCPauseMenuWidget> PauseMenuClass;

	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TSubclassOf<UCommonActivatableWidget> SettingsScreenClass;

	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TSubclassOf<UCommonActivatableWidget> CharacterScreenClass;

	TOptional<bool> WidgetStackEnabledBeforeModal;
};
