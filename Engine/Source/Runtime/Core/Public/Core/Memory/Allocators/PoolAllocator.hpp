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
#include <new>
#include <utility>

template <CMemoryBlock TMemoryBlock = FHeapMemoryBlock>
	requires std::constructible_from<TMemoryBlock, size64>
class TPoolAllocator
{
public:
	TPoolAllocator() = default;

	TPoolAllocator(const size64 InSlotSize, const size64 InSlotCount,
		const size64 InSlotAlignment = RSE_PLATFORM_DEFAULT_ALIGNMENT)
	{
		RSE_CHECKF(
			FMemory::IsValidAlignment(InSlotAlignment), "Slot alignment {} is not a power of two", InSlotAlignment);
		const size64 Alignment = InSlotAlignment < alignof(FFreeSlot) ? alignof(FFreeSlot) : InSlotAlignment;
		const size64 MinimumSize = InSlotSize < sizeof(FFreeSlot) ? sizeof(FFreeSlot) : InSlotSize;
		if (InSlotCount == 0 || MinimumSize > std::numeric_limits<size64>::max() - Alignment)
		{
			return;
		}

		const size64 AlignedSlotSize = (MinimumSize + Alignment - 1) & ~(Alignment - 1);
		if (AlignedSlotSize > (std::numeric_limits<size64>::max() - Alignment) / InSlotCount)
		{
			return;
		}

		MemoryBlock = TMemoryBlock(AlignedSlotSize * InSlotCount + Alignment - 1);
		byte8* Data = MemoryBlock.GetData();
		if (Data == nullptr)
		{
			return;
		}

		const uintptr Address = reinterpret_cast<uintptr>(Data);
		SlotsOffset = static_cast<size64>(((Address + Alignment - 1) & ~(Alignment - 1)) - Address);
		Slots = Data + SlotsOffset;
		SlotSize = AlignedSlotSize;
		SlotAlignment = Alignment;
		SlotCount = InSlotCount;
	}

	TPoolAllocator(TPoolAllocator&& Other) noexcept
		: MemoryBlock(std::move(Other.MemoryBlock))
		, Slots(std::exchange(Other.Slots, nullptr))
		, FreeList(std::exchange(Other.FreeList, nullptr))
		, SlotsOffset(std::exchange(Other.SlotsOffset, 0))
		, SlotSize(std::exchange(Other.SlotSize, 0))
		, SlotAlignment(std::exchange(Other.SlotAlignment, 0))
		, SlotCount(std::exchange(Other.SlotCount, 0))
		, UnusedSlotIndex(std::exchange(Other.UnusedSlotIndex, 0))
		, UsedCount(std::exchange(Other.UsedCount, 0))
	{
	}

	TPoolAllocator& operator=(TPoolAllocator&& Other) noexcept
	{
		if (this != &Other)
		{
			MemoryBlock = std::move(Other.MemoryBlock);
			Slots = std::exchange(Other.Slots, nullptr);
			FreeList = std::exchange(Other.FreeList, nullptr);
			SlotsOffset = std::exchange(Other.SlotsOffset, 0);
			SlotSize = std::exchange(Other.SlotSize, 0);
			SlotAlignment = std::exchange(Other.SlotAlignment, 0);
			SlotCount = std::exchange(Other.SlotCount, 0);
			UnusedSlotIndex = std::exchange(Other.UnusedSlotIndex, 0);
			UsedCount = std::exchange(Other.UsedCount, 0);
		}
		return *this;
	}

	~TPoolAllocator() = default;

	RSE_CLASS_DELETE_COPY(TPoolAllocator)

public:
	NODISCARD void* Allocate(const size64 Size, const size64 Alignment = RSE_PLATFORM_DEFAULT_ALIGNMENT)
	{
		RSE_CHECKF(FMemory::IsValidAlignment(Alignment), "Alignment {} is not a power of two", Alignment);
		if (Size > SlotSize || Alignment > SlotAlignment)
		{
			return nullptr;
		}

		if (FreeList != nullptr)
		{
			++UsedCount;
			return std::exchange(FreeList, FreeList->Next);
		}

		if (UnusedSlotIndex == SlotCount || !MemoryBlock.TryGrow(SlotsOffset + (UnusedSlotIndex + 1) * SlotSize))
		{
			return nullptr;
		}

		++UsedCount;
		return Slots + UnusedSlotIndex++ * SlotSize;
	}

	void Free(void* Pointer)
	{
		if (Pointer == nullptr)
		{
			return;
		}

		RSE_CHECKF(Owns(Pointer), "Pointer {} was not allocated by this pool", Pointer);
		RSE_CHECKF(UsedCount > 0, "Pool has no allocated slots to free");
		FreeList = ::new (Pointer) FFreeSlot{ FreeList };
		--UsedCount;
	}

	NODISCARD bool8 TryGrow(const void* Pointer, const size64 Size) const
	{
		RSE_CHECK_SLOW(Pointer == nullptr || Owns(Pointer));
		return Pointer != nullptr && Size <= SlotSize;
	}

	void Reset()
	{
		FreeList = nullptr;
		UnusedSlotIndex = 0;
		UsedCount = 0;
	}

public:
	NODISCARD bool8 Owns(const void* Pointer) const
	{
		const auto* Byte = static_cast<const byte8*>(Pointer);
		return Byte >= Slots && Byte < Slots + SlotCount * SlotSize
			&& static_cast<size64>(Byte - Slots) % SlotSize == 0;
	}

	NODISCARD size64 GetSlotSize() const
	{
		return SlotSize;
	}

	NODISCARD size64 GetSlotCount() const
	{
		return SlotCount;
	}

	NODISCARD size64 GetUsedCount() const
	{
		return UsedCount;
	}

	NODISCARD bool8 IsEmpty() const
	{
		return UsedCount == 0;
	}

	NODISCARD bool8 IsFull() const
	{
		return UsedCount == SlotCount;
	}

	NODISCARD const TMemoryBlock& GetMemoryBlock() const
	{
		return MemoryBlock;
	}

private:
	struct FFreeSlot
	{
		FFreeSlot* Next = nullptr;
	};

	TMemoryBlock MemoryBlock;
	byte8* Slots = nullptr;
	FFreeSlot* FreeList = nullptr;
	size64 SlotsOffset = 0;
	size64 SlotSize = 0;
	size64 SlotAlignment = 0;
	size64 SlotCount = 0;
	size64 UnusedSlotIndex = 0;
	size64 UsedCount = 0;
};

using FPoolAllocator = TPoolAllocator<>;
using FVirtualPoolAllocator = TPoolAllocator<FVirtualMemoryBlock>;

static_assert(CAllocator<TPoolAllocator<>>);
