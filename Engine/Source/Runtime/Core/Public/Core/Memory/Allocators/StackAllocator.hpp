// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/Assertion/Check.hpp"
#include "Core/CoreCompilerTraits.hpp"
#include "Core/CoreMacros.hpp"
#include "Core/CorePlatform.hpp"
#include "Core/CoreTypes.hpp"
#include "Core/Memory/Allocator.hpp"
#include "Core/Memory/MemoryBlock.hpp"
#include "Core/Memory/MemoryBlocks/HeapMemoryBlock.hpp"
#include "Core/Memory/MemoryBlocks/VirtualMemoryBlock.hpp"

#include <concepts>
#include <limits>
#include <utility>

struct FStackMarker
{
	size64 Offset = 0;
};

template <CMemoryBlock TMemoryBlock = FHeapMemoryBlock>
class TStackAllocator
{
public:
	TStackAllocator() = default;

	template <typename... TArguments>
		requires std::constructible_from<TMemoryBlock, TArguments...>
	explicit TStackAllocator(TArguments&&... Arguments)
		: MemoryBlock(std::forward<TArguments>(Arguments)...)
	{
	}

	TStackAllocator(TStackAllocator&& Other) noexcept
		: MemoryBlock(std::move(Other.MemoryBlock))
		, Offset(std::exchange(Other.Offset, 0))
		, LastAllocation(std::exchange(Other.LastAllocation, nullptr))
		, LastAllocationStart(std::exchange(Other.LastAllocationStart, 0))
	{
	}

	TStackAllocator& operator=(TStackAllocator&& Other) noexcept
	{
		if (this != &Other)
		{
			MemoryBlock = std::move(Other.MemoryBlock);
			Offset = std::exchange(Other.Offset, 0);
			LastAllocation = std::exchange(Other.LastAllocation, nullptr);
			LastAllocationStart = std::exchange(Other.LastAllocationStart, 0);
		}
		return *this;
	}

	~TStackAllocator() = default;

	RSE_CLASS_DELETE_COPY(TStackAllocator)

public:
	NODISCARD void* Allocate(const size64 Size, const size64 Alignment = RSE_PLATFORM_DEFAULT_ALIGNMENT)
	{
		RSE_CHECKF(FMemory::IsValidAlignment(Alignment), "Alignment {} is not a power of two", Alignment);
		byte8* Data = MemoryBlock.GetData();
		const uintptr Address = reinterpret_cast<uintptr>(Data) + Offset;
		const uintptr AlignedAddress = (Address + Alignment - 1) & ~(Alignment - 1);
		const size64 AlignedOffset = Offset + (AlignedAddress - Address);

		if (Size > std::numeric_limits<size64>::max() - AlignedOffset)
		{
			return nullptr;
		}

		const size64 NewOffset = AlignedOffset + Size;
		if (!MemoryBlock.TryGrow(NewOffset))
		{
			return nullptr;
		}

		LastAllocationStart = Offset;
		Offset = NewOffset;
		LastAllocation = Data + AlignedOffset;
		return LastAllocation;
	}

	void Free(const void* Pointer)
	{
		if (Pointer == nullptr || Pointer != LastAllocation)
		{
			return;
		}

		Offset = LastAllocationStart;
		LastAllocation = nullptr;
	}

	NODISCARD bool8 TryGrow(const void* Pointer, const size64 Size)
	{
		if (Pointer == nullptr || Pointer != LastAllocation)
		{
			return false;
		}

		const size64 AllocationOffset = static_cast<size64>(LastAllocation - MemoryBlock.GetData());
		if (Size > std::numeric_limits<size64>::max() - AllocationOffset)
		{
			return false;
		}

		const size64 NewOffset = AllocationOffset + Size;
		if (NewOffset > Offset && !MemoryBlock.TryGrow(NewOffset))
		{
			return false;
		}

		Offset = NewOffset;
		return true;
	}

	NODISCARD FStackMarker GetMarker() const
	{
		return FStackMarker{ Offset };
	}

	void FreeToMarker(const FStackMarker Marker)
	{
		if (Marker.Offset > Offset)
		{
			return;
		}

		Offset = Marker.Offset;
		LastAllocation = nullptr;
	}

	void Reset()
	{
		Offset = 0;
		LastAllocation = nullptr;
	}

public:
	NODISCARD size64 GetUsedSize() const
	{
		return Offset;
	}

	NODISCARD size64 GetCapacity() const
	{
		return MemoryBlock.GetCapacity();
	}

	NODISCARD const TMemoryBlock& GetMemoryBlock() const
	{
		return MemoryBlock;
	}

private:
	TMemoryBlock MemoryBlock;
	size64 Offset = 0;
	byte8* LastAllocation = nullptr;
	size64 LastAllocationStart = 0;
};

template <typename TAllocator>
class TScopedStackMarker
{
public:
	explicit TScopedStackMarker(TAllocator& InAllocator)
		: Allocator(InAllocator)
		, Marker(InAllocator.GetMarker())
	{
	}

	~TScopedStackMarker()
	{
		Allocator.FreeToMarker(Marker);
	}

	RSE_CLASS_DELETE_COPY_MOVE(TScopedStackMarker)

private:
	TAllocator& Allocator;
	FStackMarker Marker;
};

using FStackAllocator = TStackAllocator<>;
using FVirtualStackAllocator = TStackAllocator<FVirtualMemoryBlock>;

static_assert(CAllocator<TStackAllocator<>>);
