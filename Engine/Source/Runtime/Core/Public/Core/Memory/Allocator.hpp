// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreTypes.hpp"

#include <concepts>

template <typename TAllocator>
concept CAllocator = requires(TAllocator& Allocator, size64 Size, size64 Alignment, void* Pointer) {
	{ Allocator.Allocate(Size, Alignment) } -> std::same_as<void*>;
	{ Allocator.Free(Pointer) } -> std::same_as<void>;
	{ Allocator.TryGrow(Pointer, Size) } -> std::same_as<bool8>;
};

template <typename TAllocator>
concept CAllocatorHandle = CAllocator<TAllocator> && std::copyable<TAllocator> && std::equality_comparable<TAllocator>;
