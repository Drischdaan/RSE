// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreCompilerTraits.hpp"
#include "Core/CoreMacros.hpp"
#include "Core/Memory/MemoryBlock.hpp"

class CORE_API FVirtualMemoryBlock
{
public:
	FVirtualMemoryBlock() = default;
	explicit FVirtualMemoryBlock(size64 InReserveSize, size64 InInitialCapacity = 0);
	~FVirtualMemoryBlock();

	FVirtualMemoryBlock(FVirtualMemoryBlock&& Other) noexcept;
	FVirtualMemoryBlock& operator=(FVirtualMemoryBlock&& Other) noexcept;

	RSE_CLASS_DELETE_COPY(FVirtualMemoryBlock)

public:
	NODISCARD byte8* GetData() const
	{
		return Data;
	}

	NODISCARD size64 GetCapacity() const
	{
		return CommittedSize;
	}

	NODISCARD size64 GetReservedSize() const
	{
		return ReservedSize;
	}

	NODISCARD bool8 IsValid() const
	{
		return Data != nullptr;
	}

	NODISCARD bool8 TryGrow(const size64 RequiredCapacity)
	{
		if (RequiredCapacity <= CommittedSize)
		{
			return true;
		}
		return Commit(RequiredCapacity);
	}

	NODISCARD bool8 TryShrink(size64 RequiredCapacity);

public:
	NODISCARD static size64 GetPageSize();

private:
	NODISCARD bool8 Commit(size64 RequiredCapacity);
	void Release();

private:
	byte8* Data = nullptr;
	size64 ReservedSize = 0;
	size64 CommittedSize = 0;
};

static_assert(CMemoryBlock<FVirtualMemoryBlock>);
