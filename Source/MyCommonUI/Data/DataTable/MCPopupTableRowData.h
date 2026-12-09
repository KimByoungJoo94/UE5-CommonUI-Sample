#pragma once

#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "Templates/SubclassOf.h"
#include "MCPopupTableRowData.generated.h"

class UMCPopupWidget;

USTRUCT(BlueprintType)
struct MYCOMMONUI_API FMCPopupButtonData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "MyCommonUI", meta = (Categories = "Popup.Result"))
	FGameplayTag PopupResultTag;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	FText LabelText;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	bool bRequiresHold = false;
};

USTRUCT(BlueprintType)
struct MYCOMMONUI_API FMCPopupTableRowData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	TSubclassOf<UMCPopupWidget> PopupWidgetClass;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI", meta = (MultiLine = true))
	FText QuestionText;

	UPROPERTY(EditAnywhere, Category = "MyCommonUI")
	TArray<FMCPopupButtonData> ButtonDataArray;
};
