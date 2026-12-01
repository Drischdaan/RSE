// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Memory/MemoryBlocks/VirtualMemoryBlock.hpp"

#include "Core/Assertion/Check.hpp"
#include "Core/Assertion/Ensure.hpp"

#include <Windows.h>

#include <limits>
#include <utility>

namespace
{
	size64 GetAllocationGranularity()
	{
		static const size64 Granularity = []
		{
			SYSTEM_INFO SystemInfo = {};
			GetSystemInfo(&SystemInfo);
			return static_cast<size64>(SystemInfo.dwAllocationGranularity);
		}();
		return Granularity;
	}

	size64 AlignUp(const size64 Value, const size64 Alignment)
	{
		return (Value + Alignment - 1) & ~(Alignment - 1);
	}
}

FVirtualMemoryBlock::FVirtualMemoryBlock(const size64 InReserveSize, const size64 InInitialCapacity)
{
	const size64 Granularity = GetAllocationGranularity();
	if (InReserveSize == 0 || InReserveSize > std::numeric_limits<size64>::max() - Granularity)
	{
		return;
	}

	const size64 AlignedReserveSize = AlignUp(InReserveSize, Granularity);
	Data = static_cast<byte8*>(VirtualAlloc(nullptr, AlignedReserveSize, MEM_RESERVE, PAGE_NOACCESS));
	if (!RSE_ENSUREF_CODE(Data != nullptr, GetLastError(), "Failed to reserve {} bytes", AlignedReserveSize))
	{
		return;
	}
	ReservedSize = AlignedReserveSize;

	if (InInitialCapacity > 0 && !Commit(InInitialCapacity))
	{
		Release();
	}
}

FVirtualMemoryBlock::~FVirtualMemoryBlock()
{
	Release();
}

FVirtualMemoryBlock::FVirtualMemoryBlock(FVirtualMemoryBlock&& Other) noexcept
	: Data(std::exchange(Other.Data, nullptr))
	, ReservedSize(std::exchange(Other.ReservedSize, 0))
	, CommittedSize(std::exchange(Other.CommittedSize, 0))
{
}

FVirtualMemoryBlock& FVirtualMemoryBlock::operator=(FVirtualMemoryBlock&& Other) noexcept
{
	if (this != &Other)
	{
		Release();
		Data = std::exchange(Other.Data, nullptr);
		ReservedSize = std::exchange(Other.ReservedSize, 0);
		CommittedSize = std::exchange(Other.CommittedSize, 0);
	}
	return *this;
}

bool8 FVirtualMemoryBlock::TryShrink(const size64 RequiredCapacity)
{
	if (RequiredCapacity >= CommittedSize)
	{
		return true;
	}

	const size64 NewCommittedSize = AlignUp(RequiredCapacity, GetPageSize());
	if (NewCommittedSize == CommittedSize)
	{
		return true;
	}

	if (!RSE_ENSURE_CODE(
			VirtualFree(Data + NewCommittedSize, CommittedSize - NewCommittedSize, MEM_DECOMMIT) != 0, GetLastError()))
	{
		return false;
	}
	CommittedSize = NewCommittedSize;
	return true;
}

size64 FVirtualMemoryBlock::GetPageSize()
{
	static const size64 PageSize = []
	{
		SYSTEM_INFO SystemInfo = {};
		GetSystemInfo(&SystemInfo);
		return static_cast<size64>(SystemInfo.dwPageSize);
	}();
	return PageSize;
}

bool8 FVirtualMemoryBlock::Commit(const size64 RequiredCapacity)
{
	if (RequiredCapacity > ReservedSize)
	{
		return false;
	}

	const size64 NewCommittedSize = AlignUp(RequiredCapacity, GetPageSize());
	if (!RSE_ENSUREF_CODE(
			VirtualAlloc(Data + CommittedSize, NewCommittedSize - CommittedSize, MEM_COMMIT, PAGE_READWRITE) != nullptr,
			GetLastError(), "Failed to commit {} bytes", NewCommittedSize - CommittedSize))
	{
		return false;
	}
	CommittedSize = NewCommittedSize;
	return true;
}

void FVirtualMemoryBlock::Release()
{
	if (Data != nullptr)
	{
		RSE_VERIFY_CODE(VirtualFree(Data, 0, MEM_RELEASE) != 0, GetLastError());
	}
	Data = nullptr;
	ReservedSize = 0;
	CommittedSize = 0;
}
