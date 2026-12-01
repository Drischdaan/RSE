// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Memory/Memory.hpp"

#include "mimalloc.h"

void* FMemory::Allocate(const size64 Size, const size64 Alignment)
{
	return mi_malloc_aligned(Size, Alignment);
}

void* FMemory::Reallocate(void* OriginalPointer, const size64 Size, const size64 Alignment)
{
	return mi_realloc_aligned(OriginalPointer, Size, Alignment);
}

void* FMemory::TryExpand(void* Pointer, const size64 Size)
{
	return mi_expand(Pointer, Size);
}

void FMemory::Free(void* Pointer)
{
	mi_free(Pointer);
}
