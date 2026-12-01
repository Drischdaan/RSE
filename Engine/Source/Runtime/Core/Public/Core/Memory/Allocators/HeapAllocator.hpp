// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreCompilerTraits.hpp"
#include "Core/CorePlatform.hpp"
#include "Core/Memory/Allocator.hpp"
#include "Core/Memory/Memory.hpp"

class FHeapAllocator
{
public:
	NODISCARD void* Allocate(const size64 Size, const size64 Alignment = RSE_PLATFORM_DEFAULT_ALIGNMENT)
	{
		return FMemory::Allocate(Size, Alignment);
	}

	void Free(void* Pointer)
	{
		FMemory::Free(Pointer);
	}

	NODISCARD bool8 TryGrow(void* Pointer, const size64 Size)
	{
		return FMemory::TryExpand(Pointer, Size) != nullptr;
	}

public:
	NODISCARD bool8 operator==(const FHeapAllocator&) const
	{
		return true;
	}
};

static_assert(CAllocatorHandle<FHeapAllocator>);
