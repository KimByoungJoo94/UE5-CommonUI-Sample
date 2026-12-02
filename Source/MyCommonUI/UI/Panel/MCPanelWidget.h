#pragma once

#include "CommonActivatableWidget.h"
#include "MCPanelWidget.generated.h"

// 탭 화면 내부에 배치되는 공통 패널 베이스 위젯
UCLASS(Abstract, Blueprintable)
class MYCOMMONUI_API UMCPanelWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UMCPanelWidget(const FObjectInitializer& InObjectInitializer);
};
