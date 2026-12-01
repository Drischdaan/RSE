// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Memory/Allocators/PoolAllocator.hpp"

#include <gtest/gtest.h>

#include <utility>

static uintptr ToAddress(const void* Pointer)
{
	return reinterpret_cast<uintptr>(Pointer);
}

TEST(PoolAllocator, RoundsSlotsToAlignment)
{
	const FPoolAllocator Pool(24, 4, 16);

	EXPECT_EQ(Pool.GetSlotSize(), 32u);
	EXPECT_EQ(Pool.GetSlotCount(), 4u);
	EXPECT_TRUE(Pool.IsEmpty());
}

TEST(PoolAllocator, SlotsHoldAtLeastAPointer)
{
	const FPoolAllocator Pool(1, 4, 1);

	EXPECT_EQ(Pool.GetSlotSize(), sizeof(void*));
}

TEST(PoolAllocator, AllocatesAlignedSlots)
{
	FPoolAllocator Pool(64, 8, 64);

	for (int32 Index = 0; Index < 8; ++Index)
	{
		const void* Slot = Pool.Allocate(64, 64);
		ASSERT_NE(Slot, nullptr);
		EXPECT_EQ(ToAddress(Slot) % 64, 0u);
		EXPECT_TRUE(Pool.Owns(Slot));
	}
}

TEST(PoolAllocator, ReturnsNullWhenFull)
{
	FPoolAllocator Pool(32, 2);

	EXPECT_NE(Pool.Allocate(32, 16), nullptr);
	EXPECT_NE(Pool.Allocate(32, 16), nullptr);
	EXPECT_TRUE(Pool.IsFull());
	EXPECT_EQ(Pool.Allocate(32, 16), nullptr);
	EXPECT_EQ(Pool.GetUsedCount(), 2u);
}

TEST(PoolAllocator, RejectsRequestsLargerThanASlot)
{
	FPoolAllocator Pool(32, 2, 16);

	EXPECT_EQ(Pool.Allocate(33, 16), nullptr);
	EXPECT_EQ(Pool.Allocate(16, 32), nullptr);
	EXPECT_TRUE(Pool.IsEmpty());
}

TEST(PoolAllocator, ReusesFreedSlotsLastInFirstOut)
{
	FPoolAllocator Pool(32, 4);

	void* First = Pool.Allocate(32, 16);
	void* Second = Pool.Allocate(32, 16);
	Pool.Free(First);
	Pool.Free(Second);
	EXPECT_TRUE(Pool.IsEmpty());

	EXPECT_EQ(Pool.Allocate(32, 16), Second);
	EXPECT_EQ(Pool.Allocate(32, 16), First);
	EXPECT_EQ(Pool.GetUsedCount(), 2u);
}

TEST(PoolAllocator, FillsAndEmptiesRepeatedly)
{
	FPoolAllocator Pool(16, 64);
	void* Slots[64] = {};

	for (int32 Round = 0; Round < 3; ++Round)
	{
		for (void*& Slot : Slots)
		{
			Slot = Pool.Allocate(16, 16);
			ASSERT_NE(Slot, nullptr);
		}
		EXPECT_TRUE(Pool.IsFull());

		for (void* Slot : Slots)
		{
			Pool.Free(Slot);
		}
		EXPECT_TRUE(Pool.IsEmpty());
	}
}

TEST(PoolAllocator, ResetMakesAllSlotsAvailable)
{
	FPoolAllocator Pool(32, 2);

	const void* First = Pool.Allocate(32, 16);
	EXPECT_NE(Pool.Allocate(32, 16), nullptr);

	Pool.Reset();
	EXPECT_TRUE(Pool.IsEmpty());
	EXPECT_EQ(Pool.Allocate(32, 16), First);
}

TEST(PoolAllocator, GrowsOnlyWithinASlot)
{
	FPoolAllocator Pool(32, 2);
	const void* Slot = Pool.Allocate(8, 16);

	EXPECT_TRUE(Pool.TryGrow(Slot, 32));
	EXPECT_FALSE(Pool.TryGrow(Slot, 33));
	EXPECT_FALSE(Pool.TryGrow(nullptr, 8));
}

TEST(PoolAllocator, OwnsOnlyItsSlots)
{
	FPoolAllocator Pool(32, 2);
	const void* Slot = Pool.Allocate(32, 16);
	const int32 Local = 0;

	EXPECT_TRUE(Pool.Owns(Slot));
	EXPECT_FALSE(Pool.Owns(static_cast<const byte8*>(Slot) + 1));
	EXPECT_FALSE(Pool.Owns(&Local));
	EXPECT_FALSE(Pool.Owns(nullptr));
}

TEST(PoolAllocator, InvalidConfigurationIsEmpty)
{
	FPoolAllocator Pool(32, 0);

	EXPECT_EQ(Pool.GetSlotCount(), 0u);
	EXPECT_EQ(Pool.Allocate(8, 8), nullptr);
}

TEST(PoolAllocator, MovesOwnership)
{
	FPoolAllocator Source(32, 2);
	void* Slot = Source.Allocate(32, 16);

	FPoolAllocator Moved(std::move(Source));
	EXPECT_EQ(Source.GetSlotCount(), 0u);
	EXPECT_EQ(Source.Allocate(8, 8), nullptr);
	EXPECT_TRUE(Moved.Owns(Slot));
	EXPECT_EQ(Moved.GetUsedCount(), 1u);

	Moved.Free(Slot);
	EXPECT_TRUE(Moved.IsEmpty());
}

TEST(PoolAllocator, CommitsVirtualPagesOnDemand)
{
	const size64 PageSize = FVirtualMemoryBlock::GetPageSize();
	FVirtualPoolAllocator Pool(PageSize, 64);
	EXPECT_EQ(Pool.GetMemoryBlock().GetCapacity(), 0u);

	auto* First = static_cast<byte8*>(Pool.Allocate(PageSize, 16));
	ASSERT_NE(First, nullptr);
	First[PageSize - 1] = 42;
	EXPECT_LE(Pool.GetMemoryBlock().GetCapacity(), PageSize * 2);

	EXPECT_NE(Pool.Allocate(PageSize, 16), nullptr);
	EXPECT_LE(Pool.GetMemoryBlock().GetCapacity(), PageSize * 3);
}
