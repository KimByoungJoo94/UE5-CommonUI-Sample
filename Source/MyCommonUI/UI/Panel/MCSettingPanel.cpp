#include "UI/Panel/MCSettingPanel.h"
#include "CommonListView.h"
#include "CommonTextBlock.h"
#include "Config/MCGameConfig.h"
#include "Data/DataAsset/MCSettingEntryWidgetDataAsset.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "GameplayTagContainer.h"
#include "Input/CommonUIInputTypes.h"
#include "MyCommonUI.h"
#include "Settings/MCGameUserSettings.h"
#include "Subsystem/MCGameDataSubsystem.h"
#include "UI/List/MCSettingListItem.h"
#include "UI/List/MCSettingListItemData.h"
#include "UserSettings/EnhancedInputUserSettings.h"

void UMCSettingPanel::NativeConstruct()
{
	Super::NativeConstruct();

	if (SettingList)
	{
		SettingList->OnGetEntryClassForItem().BindUObject(this, &ThisClass::OnSettingListGetEntryClassForItem);
		OnSettingListItemSelectionChangedHandle = SettingList->OnItemSelectionChanged().AddUObject(this, &ThisClass::OnSettingListItemSelectionChanged);
		OnSettingListEntryGeneratedHandle = SettingList->OnEntryWidgetGenerated().AddUObject(this, &ThisClass::OnSettingListEntryGenerated);
	}

	const UMCGameConfig* GameConfig = GetDefault<UMCGameConfig>();
	if (GameConfig->ResetSelectedSettingAction.IsNull() == false)
	{
		ResetSelectedSettingActionHandle = RegisterUIActionBinding(
			FBindUIActionArgs(GameConfig->ResetSelectedSettingAction, true, FSimpleDelegate::CreateUObject(this, &ThisClass::OnResetSelectedSettingAction)));
	}

	if (GameConfig->ResetTabSettingsAction.IsNull() == false)
	{
		ResetTabSettingsActionHandle = RegisterUIActionBinding(
			FBindUIActionArgs(GameConfig->ResetTabSettingsAction, true, FSimpleDelegate::CreateUObject(this, &ThisClass::OnResetTabSettingsAction)));
	}
}

void UMCSettingPanel::NativeDestruct()
{
	ResetSelectedSettingActionHandle.Unregister();
	ResetTabSettingsActionHandle.Unregister();

	if (SettingList)
	{
		SettingList->OnGetEntryClassForItem().Unbind();
		SettingList->OnItemSelectionChanged().Remove(OnSettingListItemSelectionChangedHandle);
		SettingList->OnEntryWidgetGenerated().Remove(OnSettingListEntryGeneratedHandle);
	}

	Super::NativeDestruct();
}

void UMCSettingPanel::NativeOnActivated()
{
	Super::NativeOnActivated();

	UpdateSettingList();
}

UWidget* UMCSettingPanel::NativeGetDesiredFocusTarget() const
{
	if (SettingList)
	{
		if (UObject* SelectedItem = SettingList->GetSelectedItem())
		{
			if (UUserWidget* EntryWidget = SettingList->GetEntryWidgetFromItem(SelectedItem))
			{
				return EntryWidget;
			}
		}

		return SettingList;
	}

	return Super::NativeGetDesiredFocusTarget();
}

void UMCSettingPanel::UpdateSettingList()
{
	if (SettingList == nullptr || SettingType == EMCSettingTabType::None)
	{
		return;
	}

	SettingList->ClearListItems();

	if (UGameInstance* GameInstance = GetGameInstance())
	{	
		if (UMCGameDataSubsystem* GameDataSubsystem = GameInstance->GetSubsystem<UMCGameDataSubsystem>())
		{
			if (const UDataTable* SettingDataTable = GameDataSubsystem->GetDataTable<FMCSettingTableRowData>())
			{				
				TArray<TPair<FName, int32>> RowOrderArray;
				
				SettingDataTable->ForeachRow<FMCSettingTableRowData>(TEXT("UMCSettingPanel::NativeOnActivated"),
					[this, &RowOrderArray](const FName& InRowName, const FMCSettingTableRowData& InRowData)
					{
						if (InRowData.TabType != SettingType)
						{
							return;
						}

						RowOrderArray.Emplace(InRowName, InRowData.DisplayOrder);
					});

				RowOrderArray.Sort([](const TPair<FName, int32>& InLeft, const TPair<FName, int32>& InRight)
					{	
						return InLeft.Value < InRight.Value;
					});

				TArray<UMCSettingListItemData*> ListItemArray;
				ListItemArray.Reserve(RowOrderArray.Num());

				for (const TPair<FName, int32>& RowOrder : RowOrderArray)
				{
					UMCSettingListItemData* ItemData = NewObject<UMCSettingListItemData>(this);
					ItemData->RowHandle.DataTable = SettingDataTable;
					ItemData->RowHandle.RowName = RowOrder.Key;
					ListItemArray.Add(ItemData);
				}

				SettingList->SetListItems(ListItemArray);
				SettingList->SetSelectedIndex(0);
			}
		}
	}
}

TSubclassOf<UUserWidget> UMCSettingPanel::OnSettingListGetEntryClassForItem(UObject* InListItemObject) const
{
	if (const UMCSettingListItemData* SettingListItemData = Cast<UMCSettingListItemData>(InListItemObject))
	{
		if (const FMCSettingTableRowData* SettingTableRowData = SettingListItemData->RowHandle.GetRow<FMCSettingTableRowData>(TEXT("UMCSettingPanel::GetEntryClassForItem")))
		{
			if (const UMCGameDataSubsystem* GameDataSubsystem = UGameInstance::GetSubsystem<UMCGameDataSubsystem>(GetGameInstance()))
			{
				if (const UMCSettingEntryWidgetDataAsset* SettingEntryWidgetDataAsset = GameDataSubsystem->GetDataAsset<UMCSettingEntryWidgetDataAsset>())
				{
					return SettingEntryWidgetDataAsset->GetEntryWidgetClass(SettingTableRowData->EntryType);
				}
			}
		}
	}

	return nullptr;
}

void UMCSettingPanel::OnSettingListItemSelectionChanged(UObject* InListItemObject)
{
	if (DescText == nullptr)
	{
		return;
	}

	if (const UMCSettingListItemData* SettingListItemData = Cast<UMCSettingListItemData>(InListItemObject))
	{
		if (const FMCSettingTableRowData* SettingTableRowData = SettingListItemData->RowHandle.GetRow<FMCSettingTableRowData>(TEXT("UMCSettingPanel::OnSettingListItemSelectionChanged")))
		{
			DescText->SetText(SettingTableRowData->Description);
		}
	}
}

void UMCSettingPanel::OnResetSelectedSettingAction()
{
	if (SettingList == nullptr)
	{
		return;
	}

	bool bInputSettingsChanged = false;
	if (const UMCSettingListItemData* SelectedItemData = SettingList->GetSelectedItem<UMCSettingListItemData>())
	{
		ResetSettingItem(SelectedItemData, bInputSettingsChanged);
	}

	SaveInputSettingsIfChanged(bInputSettingsChanged);
	RestoreSelectedEntryFocus();
}

void UMCSettingPanel::OnResetTabSettingsAction()
{
	if (SettingList == nullptr)
	{
		return;
	}

	bool bInputSettingsChanged = false;
	for (UObject* ListItemObject : SettingList->GetListItems())
	{
		if (const UMCSettingListItemData* ItemData = Cast<UMCSettingListItemData>(ListItemObject))
		{
			ResetSettingItem(ItemData, bInputSettingsChanged);
		}
	}

	SaveInputSettingsIfChanged(bInputSettingsChanged);
	RestoreSelectedEntryFocus();
}

void UMCSettingPanel::ResetSettingItem(const UMCSettingListItemData* InItemData, bool& bOutInputSettingsChanged)
{
	if (InItemData == nullptr)
	{
		return;
	}

	const FName RowName = InItemData->RowHandle.RowName;
	const FMCSettingTableRowData* RowData = InItemData->RowHandle.GetRow<FMCSettingTableRowData>(TEXT("UMCSettingPanel::ResetSettingItem"));
	if (RowName.IsNone() || RowData == nullptr)
	{
		return;
	}

	switch (RowData->EntryType)
	{
	case EMCSettingEntryType::KeyBinding:
	{
		if (RowData->InputMappingName.IsNone())
		{
			return;
		}

		const UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetOwningLocalPlayer());
		UEnhancedInputUserSettings* InputUserSettings = InputSubsystem ? InputSubsystem->GetUserSettings() : nullptr;
		if (InputUserSettings == nullptr)
		{
			return;
		}

		const FPlayerKeyMapping* KeyMapping = InputUserSettings->FindCurrentMappingForSlot(RowData->InputMappingName, EPlayerMappableKeySlot::First);
		if (KeyMapping == nullptr || KeyMapping->IsCustomized() == false)
		{
			return;
		}

		FMapPlayerKeyArgs Args;
		Args.MappingName = RowData->InputMappingName;
		Args.Slot = EPlayerMappableKeySlot::First;
		Args.bCreateMatchingSlotIfNeeded = false;

		FGameplayTagContainer FailureReason;
		InputUserSettings->ResetAllPlayerKeysInRow(Args, FailureReason);
		if (FailureReason.IsEmpty() == false)
		{
			UE_LOG(LogMyCommonUI, Warning, TEXT("키 초기화 실패 [%s]: %s"), *Args.MappingName.ToString(), *FailureReason.ToString());
			return;
		}

		bOutInputSettingsChanged = true;
		break;
	}
	case EMCSettingEntryType::Slider:
	{
		if (RowData->SettingTag.IsValid())
		{
			if (UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
			{
				UserSettings->TrySetFloatSetting(RowData->SettingTag, RowData->SliderParam.DefaultValue);
			}
		}
		break;
	}
	case EMCSettingEntryType::StepperChoice:
	case EMCSettingEntryType::SegmentedChoice:
	{
		if (RowData->SettingTag.IsValid() && RowData->ChoiceParam.OptionArray.IsValidIndex(RowData->ChoiceParam.DefaultOptionIndex))
		{
			if (UMCGameUserSettings* UserSettings = UMCGameUserSettings::Get())
			{
				const FGameplayTag DefaultOptionTag = RowData->ChoiceParam.OptionArray[RowData->ChoiceParam.DefaultOptionIndex].OptionTag;
				UserSettings->TrySetChoiceSetting(RowData->SettingTag, DefaultOptionTag);
			}
		}
		break;
	}
	default:
		break;
	}
}

void UMCSettingPanel::SaveInputSettingsIfChanged(bool bInInputSettingsChanged) const
{
	if (bInInputSettingsChanged == false)
	{
		return;
	}

	const UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetOwningLocalPlayer());
	if (UEnhancedInputUserSettings* InputUserSettings = InputSubsystem ? InputSubsystem->GetUserSettings() : nullptr)
	{
		InputUserSettings->AsyncSaveSettings();
	}
}

void UMCSettingPanel::RestoreSelectedEntryFocus()
{
	APlayerController* OwningPlayer = GetOwningPlayer();
	if (SettingList == nullptr || OwningPlayer == nullptr)
	{
		return;
	}

	if (UWidget* FocusTarget = GetDesiredFocusTarget())
	{
		FocusTarget->SetUserFocus(OwningPlayer);
	}
}

void UMCSettingPanel::OnSettingListEntryGenerated(UUserWidget& InEntryWidget)
{
	APlayerController* OwningPlayer = GetOwningPlayer();
	if (IsActivated() == false || SettingList == nullptr || OwningPlayer == nullptr || SettingList->HasUserFocus(OwningPlayer) == false)
	{
		return;
	}

	if (GetDesiredFocusTarget() == &InEntryWidget)
	{
		InEntryWidget.SetUserFocus(OwningPlayer);
	}
}
