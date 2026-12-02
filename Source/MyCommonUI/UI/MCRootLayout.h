#pragma once

#include "CommonActivatableWidget.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "MCRootLayout.generated.h"

// 플레이어 화면 최상위 레이아웃 (전체 메뉴 스택과 팝업용 모달 스택 관리)
UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCRootLayout : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	static UMCRootLayout* Get(const UObject* InWorldContextObject);

	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	void OpenSettingsScreen();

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
	// 전체 화면 메뉴 스택 (설정 화면 등)
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetStack> ScreenStack;

	// 화면 위에 겹쳐 뜨는 팝업용 모달 스택 (키 입력 대기, 확인 창 등)
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetStack> ModalStack;

private:
	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TSubclassOf<UCommonActivatableWidget> SettingsScreenClass;

	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TSubclassOf<UCommonActivatableWidget> CharacterScreenClass;
};
