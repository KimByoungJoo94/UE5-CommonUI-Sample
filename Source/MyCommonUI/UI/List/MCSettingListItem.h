#pragma once

#include "Blueprint/IUserObjectListEntry.h"
#include "CommonButtonBase.h"
#include "GameplayTagContainer.h"
#include "MCSettingListItem.generated.h"

class UCommonTextBlock;
struct FMCSettingTableRowData;

// 설정 목록 항목의 공통 베이스 위젯 (행 자체가 버튼 포커스를 가지며 세부 조작은 파생 클래스에서 담당)
UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCSettingListItem : public UCommonButtonBase, public IUserObjectListEntry
{
	GENERATED_BODY()

protected:
	virtual void NativeOnListItemObjectSet(UObject* InListItemObject) override;
	virtual void NativeOnEntryReleased() override;
	virtual void NativeOnHovered() override;
	virtual void NativeOnClicked() override;

	// 항목 데이터가 연결된 뒤 파생 클래스별 UI 갱신
	virtual void UpdateSettingItem() {}

	const FMCSettingTableRowData* GetSettingTableRowData() const;
	FGameplayTag GetSettingTag() const;
	void SelectAndFocusSettingItem();

private:
	void UpdateNameText();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> SettingNameText;

	FName SettingTableRowName;
};
