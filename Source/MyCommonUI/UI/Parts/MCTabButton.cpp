#include "UI/Parts/MCTabButton.h"

#include "CommonTextBlock.h"

void UMCTabButton::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (LabelText == nullptr)
	{
		return;
	}

	ApplyLabelTextStyle();

	if (TextRowName.IsNone())
	{
		if (ButtonLabel.IsEmpty() == false)
		{
			LabelText->SetText(ButtonLabel);
		}
	}
	else
	{
		// 데이터테이블 및 언어 설정으로 확장 예정
	}
}

void UMCTabButton::NativeOnCurrentTextStyleChanged()
{
	Super::NativeOnCurrentTextStyleChanged();
	
	ApplyLabelTextStyle();
}

void UMCTabButton::ApplyLabelTextStyle()
{
	if (LabelText == nullptr)
	{
		return;
	}

	if (const TSubclassOf<UCommonTextStyle> TextStyle = GetCurrentTextStyleClass())
	{
		LabelText->SetStyle(TextStyle);
	}
}
