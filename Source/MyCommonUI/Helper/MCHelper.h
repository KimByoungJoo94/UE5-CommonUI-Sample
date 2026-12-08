#pragma once

#include "Math/IntPoint.h"
#include "Templates/SharedPointer.h"

class SWindow;

class FMCHelper
{
public:
	static TSharedPtr<SWindow> GetDisplayGameWindow();
	static FIntPoint DecodeDisplayResolution(int32 InValue);
};
