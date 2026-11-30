// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include <cstdint>

using int8 = signed char;
using int16 = short;
using int32 = int;
using int64 = long long;

using uint8 = unsigned char;
using uint16 = unsigned short;
using uint32 = unsigned int;
using uint64 = unsigned long long;

using size64 = unsigned long long;

using float32 = float;
using float64 = double;

using bool8 = bool;

using byte8 = unsigned char;

using uintptr = unsigned long long;

#pragma region Size Checks

static_assert(sizeof(int8) == 1);
static_assert(sizeof(int16) == 2);
static_assert(sizeof(int32) == 4);
static_assert(sizeof(int64) == 8);

static_assert(sizeof(uint8) == 1);
static_assert(sizeof(uint16) == 2);
static_assert(sizeof(uint32) == 4);
static_assert(sizeof(uint64) == 8);

static_assert(sizeof(size64) == 8);

static_assert(sizeof(float32) == 4);
static_assert(sizeof(float64) == 8);

static_assert(sizeof(bool8) == 1);

static_assert(sizeof(byte8) == 1);

static_assert(sizeof(uintptr) == 8);

#pragma endregion
