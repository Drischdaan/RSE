// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreTypes.hpp"

#include <concepts>

template <typename TMemoryBlock>
concept CMemoryBlock = requires(TMemoryBlock& Block, const TMemoryBlock& ConstBlock, size64 Size) {
	{ ConstBlock.GetData() } -> std::same_as<byte8*>;
	{ ConstBlock.GetCapacity() } -> std::same_as<size64>;
	{ Block.TryGrow(Size) } -> std::same_as<bool8>;
	{ Block.TryShrink(Size) } -> std::same_as<bool8>;
};
