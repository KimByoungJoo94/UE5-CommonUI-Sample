#include "Data/DataAsset/MCSettingEntryWidgetDataAsset.h"
#include "Data/DataTable/MCSettingTableRowData.h"

TSubclassOf<UMCSettingListItem> UMCSettingEntryWidgetDataAsset::GetEntryWidgetClass(const EMCSettingEntryType InEntryType) const
{
    const TSubclassOf<UMCSettingListItem>* FoundClass = EntryWidgetMap.Find(InEntryType);

    return FoundClass ? *FoundClass : nullptr;
}