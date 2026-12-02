#include "UI/Modal/MCPressAnyKeyModal.h"
#include "CommonInputModeTypes.h"
#include "Containers/Ticker.h"
#include "Engine/EngineBaseTypes.h"
#include "Framework/Application/IInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "Input/CommonBoundActionBar.h"
#include "Templates/UnrealTemplate.h"
#include "Widgets/SWidget.h"

namespace
{
	bool IsGamepadStickKey(const FKey& InKey)
	{
		return InKey == EKeys::Gamepad_LeftX
			|| InKey == EKeys::Gamepad_LeftY
			|| InKey == EKeys::Gamepad_RightX
			|| InKey == EKeys::Gamepad_RightY
			|| InKey == EKeys::Gamepad_LeftStick_Up
			|| InKey == EKeys::Gamepad_LeftStick_Down
			|| InKey == EKeys::Gamepad_LeftStick_Left
			|| InKey == EKeys::Gamepad_LeftStick_Right
			|| InKey == EKeys::Gamepad_RightStick_Up
			|| InKey == EKeys::Gamepad_RightStick_Down
			|| InKey == EKeys::Gamepad_RightStick_Left
			|| InKey == EKeys::Gamepad_RightStick_Right;
	}
}

// 모달이 열려 있는 동안 Slate 에서 키·마우스 입력을 가로채는 전처리기
class FMCKeyInputPreProcessor : public IInputProcessor
{
public:
	explicit FMCKeyInputPreProcessor(UWidget* InPassthroughWidget)
		: PassthroughWidget(InPassthroughWidget)
	{
	}

	virtual void Tick(const float InDeltaTime, FSlateApplication& InSlateApp, TSharedRef<ICursor> InCursor) override {}

	virtual bool HandleKeyDownEvent(FSlateApplication& InSlateApp, const FKeyEvent& InKeyEvent) override
	{
		PressedKeySet.Add(InKeyEvent.GetKey());
		return true;
	}

	virtual bool HandleKeyUpEvent(FSlateApplication& InSlateApp, const FKeyEvent& InKeyEvent) override
	{
		// 모달이 열린 뒤 눌린 키만 인정 (모달을 열 때 누르고 있던 키가 떼어지며 바로 등록되는 현상 방지)
		if (PressedKeySet.Remove(InKeyEvent.GetKey()) > 0)
		{
			HandleKey(InKeyEvent.GetKey());
		}
		return true;
	}

	virtual bool HandleMouseButtonDownEvent(FSlateApplication& InSlateApp, const FPointerEvent& InMouseEvent) override
	{
		if (IsMouseOverPassthroughWidget(InMouseEvent))
		{
			bPassingThroughMouseClick = true;
			return false;
		}

		bPassingThroughMouseClick = false;
		PressedKeySet.Add(InMouseEvent.GetEffectingButton());
		return true;
	}

	virtual bool HandleMouseButtonDoubleClickEvent(FSlateApplication& InSlateApp, const FPointerEvent& InMouseEvent) override
	{
		if (IsMouseOverPassthroughWidget(InMouseEvent))
		{
			bPassingThroughMouseClick = true;
			return false;
		}

		bPassingThroughMouseClick = false;
		PressedKeySet.Add(InMouseEvent.GetEffectingButton());
		return true;
	}

	virtual bool HandleMouseButtonUpEvent(FSlateApplication& InSlateApp, const FPointerEvent& InMouseEvent) override
	{
		if (bPassingThroughMouseClick)
		{
			bPassingThroughMouseClick = false;
			return false;
		}

		if (PressedKeySet.Remove(InMouseEvent.GetEffectingButton()) > 0)
		{
			HandleKey(InMouseEvent.GetEffectingButton());
		}
		return true;
	}

	virtual bool HandleMouseWheelOrGestureEvent(FSlateApplication& InSlateApp, const FPointerEvent& InWheelEvent, const FPointerEvent* InGestureEvent) override
	{
		if (InWheelEvent.GetWheelDelta() != 0.f)
		{
			const FKey WheelKey = InWheelEvent.GetWheelDelta() < 0.f ? EKeys::MouseScrollDown : EKeys::MouseScrollUp;
			HandleKey(WheelKey);
		}
		return true;
	}

	virtual bool HandleAnalogInputEvent(FSlateApplication& InSlateApp, const FAnalogInputEvent& InAnalogInputEvent) override
	{
		return true;
	}

public:
	FOnMCKeySelected OnKeySelected;
	FOnMCKeySelectionCanceled OnKeySelectionCanceled;

private:
	bool IsMouseOverPassthroughWidget(const FPointerEvent& InMouseEvent) const
	{
		const UWidget* Widget = PassthroughWidget.Get();
		if (Widget == nullptr)
		{
			return false;
		}

		const TSharedPtr<SWidget> CachedWidget = Widget->GetCachedWidget();
		return CachedWidget.IsValid()
			&& CachedWidget->GetVisibility().IsVisible()
			&& CachedWidget->GetTickSpaceGeometry().IsUnderLocation(InMouseEvent.GetScreenSpacePosition());
	}

	void HandleKey(const FKey& InKey)
	{
		if (InKey == EKeys::LeftCommand || InKey == EKeys::RightCommand || IsGamepadStickKey(InKey))
		{
			return;
		}

		// ESC 또는 게임패드 버튼(B 등) 입력 시 키 변경 없이 모달 취소 종료
		if (InKey == EKeys::Escape || InKey.IsTouch() || InKey.IsGamepadKey())
		{
			OnKeySelectionCanceled.Broadcast();
			return;
		}

		OnKeySelected.Broadcast(InKey);
	}

private:
	TWeakObjectPtr<UWidget> PassthroughWidget;

	TSet<FKey> PressedKeySet;
	bool bPassingThroughMouseClick = false;
};

UMCPressAnyKeyModal::UMCPressAnyKeyModal(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer)
{
	bIsModal = true;
	bIsBackHandler = true;
	bIsBackActionDisplayedInActionBar = true;
	SetIsFocusable(true);
}

TOptional<FUIInputConfig> UMCPressAnyKeyModal::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

void UMCPressAnyKeyModal::NativeOnActivated()
{
	Super::NativeOnActivated();

	bKeyProcessed = false;

	UnregisterInputProcessor();

	InputProcessor = MakeShared<FMCKeyInputPreProcessor>(ActionBar);
	InputProcessor->OnKeySelected.AddUObject(this, &ThisClass::HandleKeySelected);
	InputProcessor->OnKeySelectionCanceled.AddUObject(this, &ThisClass::HandleKeySelectionCanceled);

	// CommonInput(PreGame) 뒤에 등록해 입력 장치 전환(ESC <-> 패드 B 아이콘)은 정상 반영하고 AnalogCursor(Game, 2)보다는 먼저 가로챔
	if (FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().RegisterInputPreProcessor(InputProcessor, FInputPreprocessorRegistrationKey{ EInputPreProcessorType::Game, 0 });
	}
}

void UMCPressAnyKeyModal::NativeOnDeactivated()
{
	UnregisterInputProcessor();

	if (bDismissing == false)
	{
		OnKeySelected.Clear();
		OnKeySelectionCanceled.Clear();
	}

	Super::NativeOnDeactivated();
}

bool UMCPressAnyKeyModal::NativeOnHandleBackAction()
{
	HandleKeySelectionCanceled();
	return true;
}

UWidget* UMCPressAnyKeyModal::NativeGetDesiredFocusTarget() const
{
	return const_cast<UMCPressAnyKeyModal*>(this);
}

void UMCPressAnyKeyModal::HandleKeySelected(FKey InKey)
{
	if (bKeyProcessed)
	{
		return;
	}

	bKeyProcessed = true;
	Dismiss([this, InKey]()
	{
		OnKeySelected.Broadcast(InKey);
	});
}

void UMCPressAnyKeyModal::HandleKeySelectionCanceled()
{
	if (bKeyProcessed)
	{
		return;
	}

	bKeyProcessed = true;
	Dismiss([this]()
	{
		OnKeySelectionCanceled.Broadcast();
	});
}

void UMCPressAnyKeyModal::UnregisterInputProcessor()
{
	if (InputProcessor.IsValid())
	{
		if (FSlateApplication::IsInitialized())
		{
			FSlateApplication::Get().UnregisterInputPreProcessor(InputProcessor);
		}
		InputProcessor.Reset();
	}
}

void UMCPressAnyKeyModal::Dismiss(TFunction<void()> InPostDismissCallback)
{
	// 현재 프레임의 키 입력 소비가 완전히 끝난 뒤 다음 틱에 모달을 닫아 하위 화면으로 입력이 새는 것을 방지
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateWeakLambda(this, [this, PostDismissCallback = MoveTemp(InPostDismissCallback)](float InDeltaTime)
	{
		const TGuardValue<bool> GuardDismissing(bDismissing, true);
		UnregisterInputProcessor();
		DeactivateWidget();
		PostDismissCallback();
		OnKeySelected.Clear();
		OnKeySelectionCanceled.Clear();
		return false;
	}));
}
