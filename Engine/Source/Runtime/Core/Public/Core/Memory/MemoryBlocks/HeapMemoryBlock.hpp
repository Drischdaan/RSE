// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreCompilerTraits.hpp"
#include "Core/CoreMacros.hpp"
#include "Core/CorePlatform.hpp"
#include "Core/Memory/Memory.hpp"
#include "Core/Memory/MemoryBlock.hpp"

#include <utility>

class FHeapMemoryBlock
{
public:
	FHeapMemoryBlock() = default;

	explicit FHeapMemoryBlock(const size64 InCapacity, const size64 InAlignment = RSE_PLATFORM_DEFAULT_ALIGNMENT)
		: Data(InCapacity > 0 ? static_cast<byte8*>(FMemory::TryAllocate(InCapacity, InAlignment)) : nullptr)
		, Capacity(Data != nullptr ? InCapacity : 0)
	{
	}

	~FHeapMemoryBlock()
	{
		Release();
	}

	FHeapMemoryBlock(FHeapMemoryBlock&& Other) noexcept
		: Data(std::exchange(Other.Data, nullptr))
		, Capacity(std::exchange(Other.Capacity, 0))
	{
	}

	FHeapMemoryBlock& operator=(FHeapMemoryBlock&& Other) noexcept
	{
		if (this != &Other)
		{
			Release();
			Data = std::exchange(Other.Data, nullptr);
			Capacity = std::exchange(Other.Capacity, 0);
		}
		return *this;
	}

	RSE_CLASS_DELETE_COPY(FHeapMemoryBlock)

public:
	NODISCARD byte8* GetData() const
	{
		return Data;
	}

	NODISCARD size64 GetCapacity() const
	{
		return Capacity;
	}

	NODISCARD bool8 IsValid() const
	{
		return Data != nullptr;
	}

	NODISCARD bool8 TryGrow(const size64 RequiredCapacity)
	{
		if (RequiredCapacity <= Capacity)
		{
			return true;
		}
		if (Data == nullptr || FMemory::TryExpand(Data, RequiredCapacity) == nullptr)
		{
			return false;
		}
		Capacity = RequiredCapacity;
		return true;
	}

	NODISCARD bool8 TryShrink(const size64 RequiredCapacity) const
	{
		return RequiredCapacity >= Capacity;
	}

private:
	void Release()
	{
		if (Data != nullptr)
		{
			FMemory::Free(Data);
		}
		Data = nullptr;
		Capacity = 0;
	}

private:
	byte8* Data = nullptr;
	size64 Capacity = 0;
};

static_assert(CMemoryBlock<FHeapMemoryBlock>);
