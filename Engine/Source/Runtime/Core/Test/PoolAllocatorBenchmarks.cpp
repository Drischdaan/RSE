// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Memory/Allocators/PoolAllocator.hpp"
#include "Core/Memory/Memory.hpp"

#include <benchmark/benchmark.h>

static constexpr size64 BenchmarkSlotSize = 64;
static constexpr size64 BenchmarkSlotCount = 1024;

static void BenchmarkPoolAllocateFree(benchmark::State& State)
{
	FPoolAllocator Pool(BenchmarkSlotSize, BenchmarkSlotCount);
	void* Pointers[BenchmarkSlotCount] = {};

	for (MAYBE_UNUSED auto Iteration : State)
	{
		for (void*& Pointer : Pointers)
		{
			Pointer = Pool.Allocate(BenchmarkSlotSize, RSE_PLATFORM_DEFAULT_ALIGNMENT);
		}
		benchmark::DoNotOptimize(Pointers);
		for (void* Pointer : Pointers)
		{
			Pool.Free(Pointer);
		}
	}
	State.SetItemsProcessed(static_cast<int64>(State.iterations() * BenchmarkSlotCount));
}

static void BenchmarkMemoryAllocateFree(benchmark::State& State)
{
	void* Pointers[BenchmarkSlotCount] = {};

	for (MAYBE_UNUSED auto Iteration : State)
	{
		for (void*& Pointer : Pointers)
		{
			Pointer = FMemory::Allocate(BenchmarkSlotSize, RSE_PLATFORM_DEFAULT_ALIGNMENT);
		}
		benchmark::DoNotOptimize(Pointers);
		for (void* Pointer : Pointers)
		{
			FMemory::Free(Pointer);
		}
	}
	State.SetItemsProcessed(static_cast<int64>(State.iterations() * BenchmarkSlotCount));
}

BENCHMARK(BenchmarkPoolAllocateFree);
BENCHMARK(BenchmarkMemoryAllocateFree);
