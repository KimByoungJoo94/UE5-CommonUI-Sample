#include "UI/List/MCSettingListItem_KeyBinding.h"
#include "CommonInputBaseTypes.h"
#include "CommonTextBlock.h"
#include "Components/Image.h"
#include "Data/DataTable/MCSettingTableRowData.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "GameplayTagContainer.h"
#include "Helper/MCHelper.h"
#include "MyCommonUI.h"
#include "UI/MCRootLayout.h"
#include "UI/Modal/MCPressAnyKeyModal.h"
#include "UserSettings/EnhancedInputUserSettings.h"

UMCSettingListItem_KeyBinding::UMCSettingListItem_KeyBinding()
{
	EmptyUserKeyText = NSLOCTEXT("MCSettingListItem", "OverwriteKey", "변경");
}

void UMCSettingListItem_KeyBinding::NativeConstruct()
{
	Super::NativeConstruct();

	BindInputSettingsDelegate();
}

void UMCSettingListItem_KeyBinding::NativeDestruct()
{
	UnbindInputSettingsDelegate();

	Super::NativeDestruct();
}

void UMCSettingListItem_KeyBinding::NativeOnClicked()
{
	Super::NativeOnClicked();

	const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData();
	if (SettingTableRowData == nullptr || SettingTableRowData->TabType != EMCSettingTabType::KeyboardMouse
		|| SettingTableRowData->EntryType != EMCSettingEntryType::KeyBinding || SettingTableRowData->InputMappingName.IsNone())
	{
		return;
	}

	if (PressAnyKeyModalClass == nullptr)
	{
		UE_LOG(LogMyCommonUI, Warning, TEXT("PressAnyKeyModalClass is not set on %s."), *GetName());
		return;
	}

	UMCRootLayout* RootLayout = FMCHelper::GetRootLayout(this);
	if (RootLayout == nullptr)
	{
		return;
	}

	if (UMCPressAnyKeyModal* ModalWidget = RootLayout->PushModalWidget<UMCPressAnyKeyModal>(PressAnyKeyModalClass))
	{
		ModalWidget->OnKeySelected.AddUObject(this, &ThisClass::OnModalKeySelected);
	}
}

void UMCSettingListItem_KeyBinding::UpdateSettingItem()
{
	UpdateKey();
}

void UMCSettingListItem_KeyBinding::BindInputSettingsDelegate()
{
	const UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetOwningLocalPlayer());
	if (UEnhancedInputUserSettings* UserSettings = InputSubsystem ? InputSubsystem->GetUserSettings() : nullptr)
	{
		UserSettings->OnSettingsChanged.RemoveDynamic(this, &ThisClass::OnEnhancedInputSettingsChanged);
		UserSettings->OnSettingsChanged.AddDynamic(this, &ThisClass::OnEnhancedInputSettingsChanged);
	}
}

void UMCSettingListItem_KeyBinding::UnbindInputSettingsDelegate()
{
	const UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetOwningLocalPlayer());
	if (UEnhancedInputUserSettings* UserSettings = InputSubsystem ? InputSubsystem->GetUserSettings() : nullptr)
	{
		UserSettings->OnSettingsChanged.RemoveDynamic(this, &ThisClass::OnEnhancedInputSettingsChanged);
	}
}

void UMCSettingListItem_KeyBinding::UpdateKey()
{
	const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData();

	const UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetOwningLocalPlayer());
	const UEnhancedInputUserSettings* UserSettings = InputSubsystem ? InputSubsystem->GetUserSettings() : nullptr;

	const FPlayerKeyMapping* KeyMapping = nullptr;
	if (SettingTableRowData && SettingTableRowData->EntryType == EMCSettingEntryType::KeyBinding
		&& SettingTableRowData->InputMappingName.IsNone() == false && UserSettings)
	{
		KeyMapping = UserSettings->FindCurrentMappingForSlot(SettingTableRowData->InputMappingName, EPlayerMappableKeySlot::First);
	}

	const FKey DefaultKey = KeyMapping ? KeyMapping->GetDefaultKey() : EKeys::Invalid;
	const FKey UserKey = KeyMapping && KeyMapping->IsCustomized() ? KeyMapping->GetCurrentKey() : EKeys::Invalid;

	UpdateKeySlot(DefaultKey, FText::GetEmpty(), DefaultKeyIcon, DefaultKeyText);
	UpdateKeySlot(UserKey, EmptyUserKeyText, UserKeyIcon, UserKeyText);
}

void UMCSettingListItem_KeyBinding::UpdateKeySlot(const FKey& InKey, const FText& InEmptyText, UImage* InKeyIcon, UCommonTextBlock* InKeyText) const
{
	if (InKeyIcon == nullptr || InKeyText == nullptr)
	{
		return;
	}

	if (InKey.IsValid() == false)
	{
		InKeyIcon->SetVisibility(ESlateVisibility::Collapsed);
		InKeyText->SetText(InEmptyText);
		InKeyText->SetVisibility(InEmptyText.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
		return;
	}

	FSlateBrush KeyBrush;
	if (TryGetKeyBrush(InKey, KeyBrush))
	{
		InKeyIcon->SetBrush(KeyBrush);
		InKeyIcon->SetVisibility(ESlateVisibility::HitTestInvisible);
		InKeyText->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		InKeyIcon->SetVisibility(ESlateVisibility::Collapsed);
		InKeyText->SetText(InKey.GetDisplayName());
		InKeyText->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}

bool UMCSettingListItem_KeyBinding::TryGetKeyBrush(const FKey& InKey, FSlateBrush& OutBrush) const
{
	if (InKey.IsValid() == false || InKey.IsGamepadKey())
	{
		return false;
	}

	const UCommonInputPlatformSettings* PlatformSettings = UCommonInputPlatformSettings::Get();
	if (PlatformSettings == nullptr)
	{
		return false;
	}

	return PlatformSettings->TryGetInputBrush(OutBrush, InKey, ECommonInputType::MouseAndKeyboard, NAME_None);
}

void UMCSettingListItem_KeyBinding::OnModalKeySelected(FKey InSelectedKey)
{
	if (InSelectedKey.IsValid() == false || InSelectedKey.IsGamepadKey())
	{
		return;
	}

	const FMCSettingTableRowData* SettingTableRowData = GetSettingTableRowData();
	if (SettingTableRowData == nullptr || SettingTableRowData->TabType != EMCSettingTabType::KeyboardMouse
		|| SettingTableRowData->EntryType != EMCSettingEntryType::KeyBinding || SettingTableRowData->InputMappingName.IsNone())
	{
		return;
	}

	const UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetOwningLocalPlayer());
	UEnhancedInputUserSettings* UserSettings = InputSubsystem ? InputSubsystem->GetUserSettings() : nullptr;
	if (UserSettings == nullptr)
	{
		return;
	}

	const FPlayerKeyMapping* KeyMapping = UserSettings->FindCurrentMappingForSlot(SettingTableRowData->InputMappingName, EPlayerMappableKeySlot::First);

	FMapPlayerKeyArgs Args;
	Args.MappingName = SettingTableRowData->InputMappingName;
	Args.Slot = EPlayerMappableKeySlot::First;
	Args.NewKey = InSelectedKey;
	Args.bCreateMatchingSlotIfNeeded = false;

	FGameplayTagContainer FailureReason;

	// 기본 키와 동일한 키를 입력하면 사용자 덮어쓰기를 해제해 초기 상태로 복원
	if (KeyMapping && InSelectedKey == KeyMapping->GetDefaultKey())
	{
		UserSettings->ResetAllPlayerKeysInRow(Args, FailureReason);
	}
	else
	{
		UserSettings->MapPlayerKey(Args, FailureReason);
	}

	if (FailureReason.IsEmpty() == false)
	{
		UE_LOG(LogMyCommonUI, Warning, TEXT("키 변경 실패 [%s]: %s"), *Args.MappingName.ToString(), *FailureReason.ToString());
		UpdateKey();
		return;
	}

	UpdateKey();
	UserSettings->AsyncSaveSettings();
}

void UMCSettingListItem_KeyBinding::OnEnhancedInputSettingsChanged(UEnhancedInputUserSettings* InSettings)
{
	UpdateKey();
}
