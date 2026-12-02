// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Platform/PlatformMisc.hpp"

#include <Windows.h>

bool8 FPlatformMisc::IsDebuggerAttached()
{
	return IsDebuggerPresent();
}
