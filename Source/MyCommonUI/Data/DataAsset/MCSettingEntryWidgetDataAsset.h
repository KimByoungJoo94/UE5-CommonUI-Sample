#pragma once

#include "Engine/DataAsset.h"
#include "MCSettingEntryWidgetDataAsset.generated.h"

enum class EMCSettingEntryType : uint8;

class UMCSettingListItem;

UCLASS()
class MYCOMMONUI_API UMCSettingEntryWidgetDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	TSubclassOf<UMCSettingListItem> GetEntryWidgetClass(const EMCSettingEntryType InEntryType) const;

private:
	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	TMap<EMCSettingEntryType, TSubclassOf<UMCSettingListItem>> EntryWidgetMap;
};
