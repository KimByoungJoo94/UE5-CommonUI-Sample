#pragma once

#include "UI/Panel/MCPanelWidget.h"
#include "Data/DataTable/MCSettingTableRowData.h"
#include "MCSettingPanel.generated.h"

class UCommonListView;
class UCommonTextBlock;
class UMCSettingListItem;
class UMCSettingListItemData;

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCSettingPanel : public UMCPanelWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;	
	virtual void NativeDestruct() override;
	virtual void NativeOnActivated() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	void UpdateSettingList();
	
	void OnSettingListItemSelectionChanged(UObject* InListItemObject);
	TSubclassOf<UUserWidget> OnSettingListGetEntryClassForItem(UObject* InListItemObject) const;

private:
	void OnResetSelectedSettingAction();
	void OnResetTabSettingsAction();
	void ResetSettingItem(const UMCSettingListItemData* InItemData, bool& bOutInputSettingsChanged);
	void SaveInputSettingsIfChanged(bool bInInputSettingsChanged) const;
	void RestoreSelectedEntryFocus();
	void OnSettingListEntryGenerated(UUserWidget& InEntryWidget);
	
private:
	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	EMCSettingTabType SettingType = EMCSettingTabType::None;

	UPROPERTY(EditDefaultsOnly, Category = "MyCommonUI")
	TMap<EMCSettingEntryType, TSubclassOf<UMCSettingListItem>> EntryWidgetMap;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonListView> SettingList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> DescText;

private:
	FDelegateHandle OnSettingListItemSelectionChangedHandle;
	FDelegateHandle OnSettingListEntryGeneratedHandle;
	FDelegateHandle OnSettingListGetEntryClassForItemHandle;
	FUIActionBindingHandle ResetSelectedSettingActionHandle;
	FUIActionBindingHandle ResetTabSettingsActionHandle;
};
