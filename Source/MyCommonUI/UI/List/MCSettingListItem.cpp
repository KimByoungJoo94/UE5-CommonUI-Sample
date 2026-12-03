#include "UI/List/MCSettingListItem.h"
#include "CommonTextBlock.h"
#include "Components/ListView.h"
#include "Data/DataTable/MCSettingTableRowData.h"
#include "Engine/GameInstance.h"
#include "Subsystem/MCGameDataSubsystem.h"
#include "UI/List/MCSettingListItemData.h"

void UMCSettingListItem::NativeOnListItemObjectSet(UObject* InListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(InListItemObject);

	SettingTableRowName = NAME_None;
	if (const UMCSettingListItemData* SettingListItemData = Cast<UMCSettingListItemData>(InListItemObject))
	{
		SettingTableRowName = SettingListItemData->RowHandle.RowName;
	}

	UpdateNameText();
	UpdateSettingItem();
}

void UMCSettingListItem::NativeOnEntryReleased()
{
	IUserObjectListEntry::NativeOnEntryReleased();

	SettingTableRowName = NAME_None;
}

void UMCSettingListItem::NativeOnHovered()
{
	Super::NativeOnHovered();

	// 마우스를 올린 행도 리스트 선택 항목으로 맞춰 설명 문구(DescText)와 포커스 상태를 일치시킴
	if (UListView* OwningListView = Cast<UListView>(GetOwningListView()))
	{
		if (UObject* ListItem = GetListItem())
		{
			OwningListView->SetSelectedItem(ListItem);
		}
	}
}

const FMCSettingTableRowData* UMCSettingListItem::GetSettingTableRowData() const
{
	if (SettingTableRowName.IsNone())
	{
		return nullptr;
	}

	const UMCGameDataSubsystem* GameDataSubsystem = UGameInstance::GetSubsystem<UMCGameDataSubsystem>(GetGameInstance());
	return GameDataSubsystem ? GameDataSubsystem->GetDataRow<FMCSettingTableRowData>(SettingTableRowName) : nullptr;
}

void UMCSettingListItem::UpdateNameText()
{
	if (SettingNameText == nullptr)
	{
		return;
	}

	const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData();
	SettingNameText->SetText(SettingTableRowData ? SettingTableRowData->DisplayName : FText::GetEmpty());
}
