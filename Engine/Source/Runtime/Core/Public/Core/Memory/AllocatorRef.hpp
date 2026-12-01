// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreTypes.hpp"
#include "Core/Memory/Allocators/HeapAllocator.hpp"

#include <type_traits>

namespace RSE::Private
{
	struct FAllocatorTable
	{
		void* (*Allocate)(void* Object, size64 Size, size64 Alignment);
		void (*Free)(void* Object, void* Pointer);
		bool8 (*TryGrow)(void* Object, void* Pointer, size64 Size);
	};

	template <typename TAllocator>
	TAllocator& ResolveAllocator(void* Object)
	{
		if constexpr (std::is_empty_v<TAllocator>)
		{
			static TAllocator Instance;
			return Instance;
		}
		else
		{
			return *static_cast<TAllocator*>(Object);
		}
	}

	template <typename TAllocator>
	inline constexpr FAllocatorTable AllocatorTable = { [](void* Object, size64 Size, size64 Alignment) -> void*
		{
			return ResolveAllocator<TAllocator>(Object).Allocate(Size, Alignment);
		},
		[](void* Object, void* Pointer) -> void
		{
			ResolveAllocator<TAllocator>(Object).Free(Pointer);
		},
		[](void* Object, void* Pointer, size64 Size) -> bool8
		{
			return ResolveAllocator<TAllocator>(Object).TryGrow(Pointer, Size);
		} };
}

/**
 * Non-owning reference to an allocator of a known type
 */
template <CAllocator TAllocator>
class TAllocatorRef
{
public:
	explicit TAllocatorRef(TAllocator& InAllocator)
		: Allocator(&InAllocator)
	{
	}

	NODISCARD void* Allocate(const size64 Size, const size64 Alignment = RSE_PLATFORM_DEFAULT_ALIGNMENT)
	{
		return Allocator->Allocate(Size, Alignment);
	}

	void Free(void* Pointer)
	{
		Allocator->Free(Pointer);
	}

	NODISCARD bool8 TryGrow(void* Pointer, const size64 Size)
	{
		return Allocator->TryGrow(Pointer, Size);
	}

	NODISCARD TAllocator& GetAllocator() const
	{
		return *Allocator;
	}

public:
	NODISCARD bool8 operator==(const TAllocatorRef&) const = default;

private:
	TAllocator* Allocator;
};

static_assert(CAllocatorHandle<TAllocatorRef<FHeapAllocator>>);
static_assert(sizeof(TAllocatorRef<FHeapAllocator>) == 8);

/**
 * Non-owning, type-erased reference to an allocator
 */
class FAllocatorRef
{
public:
	FAllocatorRef() = default;

	template <CAllocator TAllocator>
		requires(!std::is_same_v<TAllocator, FAllocatorRef>)
	FAllocatorRef(TAllocator& InAllocator)
		: Object(std::is_empty_v<TAllocator> ? nullptr : static_cast<void*>(&InAllocator))
		, Table(&RSE::Private::AllocatorTable<TAllocator>)
	{
	}

	NODISCARD void* Allocate(const size64 Size, const size64 Alignment = RSE_PLATFORM_DEFAULT_ALIGNMENT)
	{
		return Table->Allocate(Object, Size, Alignment);
	}

	void Free(void* Pointer)
	{
		Table->Free(Object, Pointer);
	}

	NODISCARD bool8 TryGrow(void* Pointer, const size64 Size)
	{
		return Table->TryGrow(Object, Pointer, Size);
	}

public:
	NODISCARD bool8 operator==(const FAllocatorRef&) const = default;

private:
	void* Object = nullptr;
	const RSE::Private::FAllocatorTable* Table = &RSE::Private::AllocatorTable<FHeapAllocator>;
};

static_assert(CAllocatorHandle<FAllocatorRef>);
static_assert(sizeof(FAllocatorRef) == 16);
