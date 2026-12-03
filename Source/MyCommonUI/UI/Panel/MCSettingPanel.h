#pragma once

#include "UI/Panel/MCPanelWidget.h"
#include "Data/DataTable/MCSettingTableRowData.h"
#include "MCSettingPanel.generated.h"

class UCommonListView;
class UCommonTextBlock;
class UMCSettingListItem;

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
	FDelegateHandle OnSettingListGetEntryClassForItemHandle;
};
