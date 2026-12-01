// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Memory/AllocatorRef.hpp"
#include "Core/Memory/Allocators/HeapAllocator.hpp"
#include "Core/Memory/Allocators/LinearAllocator.hpp"
#include "Core/Memory/Allocators/StackAllocator.hpp"

#include <gtest/gtest.h>

static_assert(CAllocatorHandle<TAllocatorRef<FLinearAllocator>>);
static_assert(CAllocatorHandle<TAllocatorRef<FStackAllocator>>);
static_assert(sizeof(TAllocatorRef<FLinearAllocator>) == sizeof(void*));

TEST(AllocatorRef, TypedForwardsToAllocator)
{
	FLinearAllocator Linear(256);
	TAllocatorRef Ref(Linear);

	void* Pointer = Ref.Allocate(32, 16);
	ASSERT_NE(Pointer, nullptr);
	EXPECT_EQ(Linear.GetUsedSize(), 32u);
	EXPECT_TRUE(Ref.TryGrow(Pointer, 64));
	EXPECT_EQ(Linear.GetUsedSize(), 64u);
	EXPECT_EQ(&Ref.GetAllocator(), &Linear);
}

TEST(AllocatorRef, TypedCopiesShareTheAllocator)
{
	FLinearAllocator First(256);
	FLinearAllocator Second(256);
	const TAllocatorRef Ref(First);
	TAllocatorRef Copy = Ref;

	EXPECT_TRUE(Copy == Ref);
	EXPECT_NE(Copy.Allocate(32, 16), nullptr);
	EXPECT_EQ(First.GetUsedSize(), 32u);
	EXPECT_FALSE(TAllocatorRef(Second) == Ref);
}

TEST(AllocatorRef, TypedForwardsFree)
{
	FStackAllocator Stack(256);
	TAllocatorRef Ref(Stack);

	void* Pointer = Ref.Allocate(32, 16);
	EXPECT_EQ(Stack.GetUsedSize(), 32u);
	Ref.Free(Pointer);
	EXPECT_EQ(Stack.GetUsedSize(), 0u);
}

TEST(AllocatorRef, ErasedDefaultsToHeap)
{
	FAllocatorRef Ref;
	FHeapAllocator Heap;

	void* Pointer = Ref.Allocate(64, 64);
	ASSERT_NE(Pointer, nullptr);
	EXPECT_EQ(reinterpret_cast<uintptr>(Pointer) % 64, 0u);
	Ref.Free(Pointer);
	EXPECT_TRUE(Ref == FAllocatorRef(Heap));
}

TEST(AllocatorRef, ErasedForwardsToAllocator)
{
	FLinearAllocator Linear(256);
	FAllocatorRef Ref(Linear);

	void* Pointer = Ref.Allocate(32, 16);
	ASSERT_NE(Pointer, nullptr);
	EXPECT_EQ(Linear.GetUsedSize(), 32u);
	EXPECT_TRUE(Ref.TryGrow(Pointer, 64));
	EXPECT_EQ(Linear.GetUsedSize(), 64u);
}

TEST(AllocatorRef, ErasedComparesInstanceAndType)
{
	FLinearAllocator First(256);
	FLinearAllocator Second(256);
	FStackAllocator Stack(256);
	const FAllocatorRef Ref(First);

	EXPECT_TRUE(FAllocatorRef(First) == Ref);
	EXPECT_FALSE(FAllocatorRef(Second) == Ref);
	EXPECT_FALSE(FAllocatorRef(Stack) == Ref);
	EXPECT_FALSE(FAllocatorRef() == Ref);
}
