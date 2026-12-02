#pragma once

#include "CommonActivatableWidget.h"
#include "InputCoreTypes.h"
#include "MCPressAnyKeyModal.generated.h"

class FMCKeyInputPreProcessor;
class UCommonBoundActionBar;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnMCKeySelected, FKey);
DECLARE_MULTICAST_DELEGATE(FOnMCKeySelectionCanceled);

// 키보드·마우스 키 바인딩 변경 시 다음 입력 키 하나를 가로채서 전달하는 모달 팝업 위젯
UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCPressAnyKeyModal : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UMCPressAnyKeyModal(const FObjectInitializer& InObjectInitializer);

	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

public:
	FOnMCKeySelected OnKeySelected;
	FOnMCKeySelectionCanceled OnKeySelectionCanceled;

protected:
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

private:
	void HandleKeySelected(FKey InKey);
	void HandleKeySelectionCanceled();
	void UnregisterInputProcessor();
	void Dismiss(TFunction<void()> InPostDismissCallback);

private:	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonBoundActionBar> ActionBar;

private:
	bool bKeyProcessed = false;
	bool bDismissing = false;

	TSharedPtr<FMCKeyInputPreProcessor> InputProcessor;
};
