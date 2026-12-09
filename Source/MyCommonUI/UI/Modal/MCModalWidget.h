#pragma once

#include "CommonActivatableWidget.h"
#include "MCModalWidget.generated.h"

UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCModalWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	bool ShouldBlockWidgetStackInput() const { return bBlocksWidgetStackInput; }

protected:
	virtual void NativeOnInitialized() override;

protected:
	bool bBlocksWidgetStackInput = false;
};
