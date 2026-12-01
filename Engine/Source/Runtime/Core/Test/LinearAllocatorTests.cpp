// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Memory/Allocators/LinearAllocator.hpp"
#include "Core/Memory/MemoryBlocks/VirtualMemoryBlock.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <utility>

static uintptr ToAddress(const void* Pointer)
{
	return reinterpret_cast<uintptr>(Pointer);
}

TEST(LinearAllocator, AllocatesSequentiallyWithAlignment)
{
	TLinearAllocator<> Allocator(1024);

	const void* First = Allocator.Allocate(1, 1);
	const void* Second = Allocator.Allocate(8, 64);
	ASSERT_NE(First, nullptr);
	ASSERT_NE(Second, nullptr);
	EXPECT_EQ(ToAddress(Second) % 64, 0u);
	EXPECT_GT(ToAddress(Second), ToAddress(First));
	EXPECT_EQ(Allocator.GetUsedSize(), ToAddress(Second) + 8 - ToAddress(Allocator.GetMemoryBlock().GetData()));
}

TEST(LinearAllocator, ReturnsNullWhenOutOfMemory)
{
	TLinearAllocator<> Allocator(64);

	EXPECT_NE(Allocator.Allocate(48, 16), nullptr);
	EXPECT_EQ(Allocator.Allocate(1024 * 1024 * 1024, 16), nullptr);
	EXPECT_EQ(Allocator.GetUsedSize(), 48u);
	EXPECT_EQ(Allocator.Allocate(std::numeric_limits<size64>::max(), 1), nullptr);
	EXPECT_EQ(Allocator.GetUsedSize(), 48u);
}

TEST(LinearAllocator, EmptyAllocatorFails)
{
	TLinearAllocator<> Allocator;

	EXPECT_EQ(Allocator.Allocate(1, 1), nullptr);
}

TEST(LinearAllocator, ResetReusesMemory)
{
	TLinearAllocator<> Allocator(256);

	const void* First = Allocator.Allocate(32, 16);
	Allocator.Reset();
	EXPECT_EQ(Allocator.GetUsedSize(), 0u);

	const void* Second = Allocator.Allocate(32, 16);
	EXPECT_EQ(First, Second);
	EXPECT_EQ(Allocator.GetUsedSize(), 32u);
}

TEST(LinearAllocator, GrowsOnlyTheLastAllocation)
{
	TLinearAllocator<> Allocator(256);

	const void* First = Allocator.Allocate(16, 16);
	EXPECT_TRUE(Allocator.TryGrow(First, 32));
	EXPECT_EQ(Allocator.GetUsedSize(), 32u);

	const void* Second = Allocator.Allocate(16, 1);
	EXPECT_EQ(ToAddress(Second), ToAddress(First) + 32);
	EXPECT_FALSE(Allocator.TryGrow(First, 64));
	EXPECT_FALSE(Allocator.TryGrow(Second, 1024));
	EXPECT_FALSE(Allocator.TryGrow(nullptr, 8));
}

TEST(LinearAllocator, FreeKeepsMemoryUntilReset)
{
	TLinearAllocator<> Allocator(256);

	void* Pointer = Allocator.Allocate(32, 16);
	Allocator.Free(Pointer);
	EXPECT_EQ(Allocator.GetUsedSize(), 32u);
}

TEST(LinearAllocator, MovesOwnership)
{
	TLinearAllocator<> Source(256);
	const void* Pointer = Source.Allocate(32, 16);

	TLinearAllocator<> Moved(std::move(Source));
	EXPECT_EQ(Source.GetUsedSize(), 0u);
	EXPECT_EQ(Source.Allocate(1, 1), nullptr);
	EXPECT_EQ(Moved.GetUsedSize(), 32u);
	EXPECT_TRUE(Moved.TryGrow(Pointer, 64));

	TLinearAllocator<> Assigned(16);
	Assigned = std::move(Moved);
	EXPECT_EQ(Moved.GetUsedSize(), 0u);
	EXPECT_EQ(Assigned.GetUsedSize(), 64u);
}

TEST(LinearAllocator, GrowsVirtualMemoryBlockPastFirstPage)
{
	const size64 PageSize = FVirtualMemoryBlock::GetPageSize();
	TLinearAllocator<FVirtualMemoryBlock> Allocator(1024 * 1024);
	EXPECT_EQ(Allocator.GetCapacity(), 0u);

	auto* First = static_cast<byte8*>(Allocator.Allocate(PageSize / 2, 16));
	auto* Second = static_cast<byte8*>(Allocator.Allocate(PageSize * 3, 16));
	ASSERT_NE(First, nullptr);
	ASSERT_NE(Second, nullptr);
	Second[PageSize * 3 - 1] = 42;
	EXPECT_GE(Allocator.GetCapacity(), Allocator.GetUsedSize());
	EXPECT_EQ(Allocator.GetCapacity() % PageSize, 0u);
	EXPECT_EQ(Allocator.Allocate(1024 * 1024, 16), nullptr);
}
