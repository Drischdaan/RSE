// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Memory/MemoryBlocks/HeapMemoryBlock.hpp"

#include <gtest/gtest.h>

#include <utility>

TEST(HeapMemoryBlock, DefaultIsEmpty)
{
	const FHeapMemoryBlock Block;
	EXPECT_FALSE(Block.IsValid());
	EXPECT_EQ(Block.GetData(), nullptr);
	EXPECT_EQ(Block.GetCapacity(), 0u);
}

TEST(HeapMemoryBlock, AllocatesWithAlignment)
{
	const FHeapMemoryBlock Block(1000, 256);
	ASSERT_TRUE(Block.IsValid());
	EXPECT_EQ(Block.GetCapacity(), 1000u);
	EXPECT_EQ(reinterpret_cast<uintptr>(Block.GetData()) % 256, 0u);
}

TEST(HeapMemoryBlock, ZeroCapacityIsEmpty)
{
	const FHeapMemoryBlock Block(0);
	EXPECT_FALSE(Block.IsValid());
}

TEST(HeapMemoryBlock, GrowsOnlyInPlace)
{
	FHeapMemoryBlock Block(64);
	const byte8* Data = Block.GetData();
	EXPECT_TRUE(Block.TryGrow(32));
	EXPECT_EQ(Block.GetCapacity(), 64u);

	if (Block.TryGrow(128))
	{
		EXPECT_EQ(Block.GetCapacity(), 128u);
	}
	else
	{
		EXPECT_EQ(Block.GetCapacity(), 64u);
	}
	EXPECT_EQ(Block.GetData(), Data);
	EXPECT_FALSE(Block.TryGrow(1024 * 1024 * 1024));
	EXPECT_EQ(Block.GetData(), Data);
}

TEST(HeapMemoryBlock, ShrinkNeverMoves)
{
	const FHeapMemoryBlock Block(64);
	EXPECT_TRUE(Block.TryShrink(64));
	EXPECT_FALSE(Block.TryShrink(16));
	EXPECT_EQ(Block.GetCapacity(), 64u);
}

TEST(HeapMemoryBlock, MovesOwnership)
{
	FHeapMemoryBlock Source(64);
	const byte8* Data = Source.GetData();

	FHeapMemoryBlock Moved(std::move(Source));
	EXPECT_FALSE(Source.IsValid());
	EXPECT_EQ(Moved.GetData(), Data);
	EXPECT_EQ(Moved.GetCapacity(), 64u);

	FHeapMemoryBlock Assigned(32);
	Assigned = std::move(Moved);
	EXPECT_FALSE(Moved.IsValid());
	EXPECT_EQ(Assigned.GetData(), Data);
	EXPECT_EQ(Assigned.GetCapacity(), 64u);
}
