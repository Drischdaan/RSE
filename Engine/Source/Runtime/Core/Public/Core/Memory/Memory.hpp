// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreCompilerTraits.hpp"
#include "Core/CorePlatform.hpp"
#include "Core/CoreTypes.hpp"

#include <cstring>
#include <new>
#include <type_traits>
#include <utility>

class CORE_API FMemory
{
public:
	NODISCARD static void* Allocate(size64 Size, size64 Alignment = RSE_PLATFORM_DEFAULT_ALIGNMENT);
	NODISCARD static void* Reallocate(
		void* OriginalPointer, size64 Size, size64 Alignment = RSE_PLATFORM_DEFAULT_ALIGNMENT);

	NODISCARD static void* TryExpand(void* Pointer, size64 Size);

	static void Free(void* Pointer);

	FORCEINLINE static void* Copy(const void* SourcePointer, void* DestinationPointer, const size64 Size)
	{
		return std::memcpy(DestinationPointer, SourcePointer, Size);
	}

	FORCEINLINE static void* Move(const void* SourcePointer, void* DestinationPointer, const size64 Size)
	{
		return std::memmove(DestinationPointer, SourcePointer, Size);
	}

	FORCEINLINE static void* Set(void* Pointer, const uint8 Value, const size64 Size)
	{
		return std::memset(Pointer, Value, Size);
	}

	FORCEINLINE static void* Zero(void* Pointer, const size64 Size)
	{
		return std::memset(Pointer, 0, Size);
	}

public:
	template <typename TObject, typename... TArguments>
		requires std::is_constructible_v<TObject, TArguments...>
	NODISCARD static TObject* NewObject(TArguments&&... Arguments)
	{
		void* Pointer = Allocate(sizeof(TObject), alignof(TObject));
		return ::new (static_cast<TObject*>(Pointer)) TObject(std::forward<TArguments>(Arguments)...);
	}

	template <typename TObject>
	static void DestroyObject(TObject* Object)
	{
		Object->~TObject();
		Free(static_cast<void*>(Object));
	}
};
