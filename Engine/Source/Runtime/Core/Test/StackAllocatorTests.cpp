// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Memory/Allocators/StackAllocator.hpp"
#include "Core/Memory/MemoryBlocks/VirtualMemoryBlock.hpp"

#include <gtest/gtest.h>

#include <utility>

static uintptr ToAddress(const void* Pointer)
{
	return reinterpret_cast<uintptr>(Pointer);
}

TEST(StackAllocator, AllocatesWithAlignment)
{
	TStackAllocator<> Allocator(1024);

	const void* First = Allocator.Allocate(1, 1);
	const void* Second = Allocator.Allocate(8, 64);
	ASSERT_NE(First, nullptr);
	ASSERT_NE(Second, nullptr);
	EXPECT_EQ(ToAddress(Second) % 64, 0u);
	EXPECT_GT(ToAddress(Second), ToAddress(First));
}

TEST(StackAllocator, FreesBackToMarker)
{
	TStackAllocator<> Allocator(1024);
	EXPECT_NE(Allocator.Allocate(32, 16), nullptr);

	const FStackMarker Marker = Allocator.GetMarker();
	const void* Temporary = Allocator.Allocate(64, 16);
	EXPECT_NE(Allocator.Allocate(64, 16), nullptr);
	EXPECT_EQ(Allocator.GetUsedSize(), 160u);

	Allocator.FreeToMarker(Marker);
	EXPECT_EQ(Allocator.GetUsedSize(), 32u);
	EXPECT_EQ(Allocator.Allocate(64, 16), Temporary);
}

TEST(StackAllocator, NestedMarkers)
{
	TStackAllocator<> Allocator(1024);

	const FStackMarker Outer = Allocator.GetMarker();
	EXPECT_NE(Allocator.Allocate(32, 16), nullptr);

	const FStackMarker Inner = Allocator.GetMarker();
	EXPECT_NE(Allocator.Allocate(32, 16), nullptr);
	EXPECT_EQ(Allocator.GetUsedSize(), 64u);

	Allocator.FreeToMarker(Inner);
	EXPECT_EQ(Allocator.GetUsedSize(), 32u);

	Allocator.FreeToMarker(Outer);
	EXPECT_EQ(Allocator.GetUsedSize(), 0u);
}

TEST(StackAllocator, IgnoresMarkerFreedInWrongOrder)
{
	TStackAllocator<> Allocator(1024);

	const FStackMarker Outer = Allocator.GetMarker();
	EXPECT_NE(Allocator.Allocate(32, 16), nullptr);
	const FStackMarker Inner = Allocator.GetMarker();

	Allocator.FreeToMarker(Outer);
	Allocator.FreeToMarker(Inner);
	EXPECT_EQ(Allocator.GetUsedSize(), 0u);
}

TEST(StackAllocator, ScopedMarkerFreesOnScopeExit)
{
	TStackAllocator<> Allocator(1024);
	EXPECT_NE(Allocator.Allocate(32, 16), nullptr);

	{
		const TScopedStackMarker Scope(Allocator);
		EXPECT_NE(Allocator.Allocate(64, 16), nullptr);
		{
			const TScopedStackMarker InnerScope(Allocator);
			EXPECT_NE(Allocator.Allocate(64, 16), nullptr);
			EXPECT_EQ(Allocator.GetUsedSize(), 160u);
		}
		EXPECT_EQ(Allocator.GetUsedSize(), 96u);
	}
	EXPECT_EQ(Allocator.GetUsedSize(), 32u);
}

TEST(StackAllocator, FreePopsOnlyTheTopAllocation)
{
	TStackAllocator<> Allocator(1024);

	const void* First = Allocator.Allocate(32, 16);
	const void* Second = Allocator.Allocate(32, 16);

	Allocator.Free(First);
	EXPECT_EQ(Allocator.GetUsedSize(), 64u);

	Allocator.Free(Second);
	EXPECT_EQ(Allocator.GetUsedSize(), 32u);

	Allocator.Free(Second);
	EXPECT_EQ(Allocator.GetUsedSize(), 32u);
}

TEST(StackAllocator, GrowsOnlyTheLastAllocation)
{
	TStackAllocator<> Allocator(256);

	const void* First = Allocator.Allocate(16, 16);
	EXPECT_TRUE(Allocator.TryGrow(First, 32));
	EXPECT_EQ(Allocator.GetUsedSize(), 32u);

	const void* Second = Allocator.Allocate(16, 1);
	EXPECT_FALSE(Allocator.TryGrow(First, 64));
	EXPECT_TRUE(Allocator.TryGrow(Second, 32));
	EXPECT_EQ(Allocator.GetUsedSize(), 64u);
}

TEST(StackAllocator, MovesOwnership)
{
	TStackAllocator<> Source(256);
	EXPECT_NE(Source.Allocate(32, 16), nullptr);
	const FStackMarker Marker = Source.GetMarker();
	EXPECT_NE(Source.Allocate(32, 16), nullptr);

	TStackAllocator<> Moved(std::move(Source));
	EXPECT_EQ(Source.GetUsedSize(), 0u);
	EXPECT_EQ(Source.Allocate(1, 1), nullptr);
	EXPECT_EQ(Moved.GetUsedSize(), 64u);

	Moved.FreeToMarker(Marker);
	EXPECT_EQ(Moved.GetUsedSize(), 32u);
}

TEST(StackAllocator, WorksOnVirtualMemoryBlock)
{
	const size64 PageSize = FVirtualMemoryBlock::GetPageSize();
	TStackAllocator<FVirtualMemoryBlock> Allocator(1024 * 1024);

	{
		const TScopedStackMarker Scope(Allocator);
		auto* Data = static_cast<byte8*>(Allocator.Allocate(PageSize * 2, 16));
		ASSERT_NE(Data, nullptr);
		Data[PageSize * 2 - 1] = 42;
	}
	EXPECT_EQ(Allocator.GetUsedSize(), 0u);
	EXPECT_GE(Allocator.GetCapacity(), PageSize * 2);
}
