#include "UI/Modal/MCModalWidget.h"

void UMCModalWidget::NativeOnInitialized()
{
	if (bBlocksWidgetStackInput)
	{
		bIsModal = true;
	}

	Super::NativeOnInitialized();
}
