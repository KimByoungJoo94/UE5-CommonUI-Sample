#pragma once

#include "UI/List/MCSettingListItem.h"
#include "InputCoreTypes.h"
#include "MCSettingListItem_KeyBinding.generated.h"

class UCommonTextBlock;
class UEnhancedInputUserSettings;
class UImage;
class UMCPressAnyKeyModal;
struct FSlateBrush;

// 키 바인딩 설정 항목 위젯 ([기본 키] + [덮어쓴 키] 2칸 표시, 클릭/확인 시 키 입력 모달 호출)
UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCSettingListItem_KeyBinding : public UMCSettingListItem
{
	GENERATED_BODY()

public:
	UMCSettingListItem_KeyBinding();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeOnClicked() override;
	virtual void UpdateSettingItem() override;

private:
	void BindInputSettingsDelegate();
	void UnbindInputSettingsDelegate();

	void UpdateKey();
	void UpdateKeySlot(const FKey& InKey, const FText& InEmptyText, UImage* InKeyIcon, UCommonTextBlock* InKeyText) const;
	bool TryGetKeyBrush(const FKey& InKey, FSlateBrush& OutBrush) const;

	void OnModalKeySelected(FKey InSelectedKey);

	UFUNCTION()
	void OnEnhancedInputSettingsChanged(UEnhancedInputUserSettings* InSettings);

private:	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> DefaultKeyText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> DefaultKeyIcon;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> UserKeyText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> UserKeyIcon;

	// 행 클릭(패드 A) 시 ModalStack 에 띄울 키 입력 대기 위젯 클래스
	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TSubclassOf<UMCPressAnyKeyModal> PressAnyKeyModalClass;

	// 덮어쓴 키가 없을 때 표시할 기본 문구
	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	FText EmptyUserKeyText;
};
