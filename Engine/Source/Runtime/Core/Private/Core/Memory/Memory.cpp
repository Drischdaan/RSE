// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Memory/Memory.hpp"

#include "Core/Platform/PlatformMisc.hpp"
#include "mimalloc.h"

#include <print>

namespace
{
	NORETURN NOINLINE void OnOutOfMemory(const size64 Size, const size64 Alignment)
	{
		std::println(stderr, "Out of memory: failed to allocate {} bytes with alignment {}", Size, Alignment);
		(void)std::fflush(stderr);
		if (FPlatformMisc::IsDebuggerAttached())
		{
			DEBUGBREAK();
		}
		FAssertion::Abort();
	}
}

void* FMemory::Allocate(const size64 Size, const size64 Alignment)
{
	void* Pointer = TryAllocate(Size, Alignment);
	if (Pointer == nullptr) [[unlikely]]
	{
		OnOutOfMemory(Size, Alignment);
	}
	return Pointer;
}

void* FMemory::TryAllocate(const size64 Size, const size64 Alignment)
{
	RSE_CHECKF(IsValidAlignment(Alignment), "Alignment {} is not a power of two", Alignment);
	return mi_malloc_aligned(Size, Alignment);
}

void* FMemory::Reallocate(void* OriginalPointer, const size64 Size, const size64 Alignment)
{
	RSE_CHECKF(IsValidAlignment(Alignment), "Alignment {} is not a power of two", Alignment);
	void* Pointer = mi_realloc_aligned(OriginalPointer, Size, Alignment);
	if (Pointer == nullptr) [[unlikely]]
	{
		OnOutOfMemory(Size, Alignment);
	}
	return Pointer;
}

void* FMemory::TryExpand(void* Pointer, const size64 Size)
{
	return mi_expand(Pointer, Size);
}

void FMemory::Free(void* Pointer)
{
	mi_free(Pointer);
}
