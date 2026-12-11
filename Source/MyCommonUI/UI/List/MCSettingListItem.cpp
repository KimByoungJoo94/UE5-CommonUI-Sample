#include "UI/List/MCSettingListItem.h"
#include "CommonInputSubsystem.h"
#include "CommonTextBlock.h"
#include "Components/ListView.h"
#include "Data/DataTable/MCSettingTableRowData.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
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

	const UCommonInputSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UCommonInputSubsystem>(GetOwningLocalPlayer());
	if (InputSubsystem && InputSubsystem->GetCurrentInputType() == ECommonInputType::MouseAndKeyboard
		&& InputSubsystem->GetIsGamepadSimulatedClick() == false)
	{
		SelectAndFocusSettingItem();
	}
}

void UMCSettingListItem::NativeOnClicked()
{
	SelectAndFocusSettingItem();
	Super::NativeOnClicked();
}

void UMCSettingListItem::SelectAndFocusSettingItem()
{
	UListView* OwningListView = Cast<UListView>(GetOwningListView());
	UObject* ListItem = GetListItem();
	if (OwningListView == nullptr || ListItem == nullptr)
	{
		return;
	}

	if (OwningListView->GetSelectedItem() != ListItem)
	{
		OwningListView->SetSelectedItem(ListItem);
	}

	if (APlayerController* OwningPlayer = GetOwningPlayer())
	{
		if (HasUserFocus(OwningPlayer) == false)
		{
			SetUserFocus(OwningPlayer);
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

FGameplayTag UMCSettingListItem::GetSettingTag() const
{
	const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData();
	return SettingTableRowData ? SettingTableRowData->SettingTag : FGameplayTag();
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
