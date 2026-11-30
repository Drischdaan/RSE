// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreTypes.hpp"

#include <limits>

namespace RSE::Private
{
  void UnitLiteralOverflow();

  consteval size64 ScaleUnit(const unsigned long long Value, const size64 Unit)
  {
    if (Value > std::numeric_limits<size64>::max() / Unit)
    {
      UnitLiteralOverflow();
    }
    return static_cast<size64>(Value) * Unit;
  }

  consteval size64 ScaleUnit(const long double Value, const size64 Unit)
  {
    const long double Scaled = Value * static_cast<long double>(Unit);
    if (Value < 0.0L || Scaled >= static_cast<long double>(std::numeric_limits<size64>::max()))
    {
      UnitLiteralOverflow();
    }
    const size64 Truncated = static_cast<size64>(Scaled);
    const long double Fraction = Scaled - static_cast<long double>(Truncated);
    return Fraction >= 0.5L ? Truncated + 1 : Truncated;
  }

  inline constexpr size64 Kibibyte = size64{ 1 } << 10;
  inline constexpr size64 Mebibyte = size64{ 1 } << 20;
  inline constexpr size64 Gibibyte = size64{ 1 } << 30;
  inline constexpr size64 Tebibyte = size64{ 1 } << 40;

  inline constexpr size64 Kilobyte = 1'000;
  inline constexpr size64 Megabyte = 1'000'000;
  inline constexpr size64 Gigabyte = 1'000'000'000;
  inline constexpr size64 Terabyte = 1'000'000'000'000;
}

consteval size64 operator""_KiB(const unsigned long long Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Kibibyte);
}

consteval size64 operator""_KiB(const long double Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Kibibyte);
}

consteval size64 operator""_MiB(const unsigned long long Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Mebibyte);
}

consteval size64 operator""_MiB(const long double Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Mebibyte);
}

consteval size64 operator""_GiB(const unsigned long long Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Gibibyte);
}

consteval size64 operator""_GiB(const long double Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Gibibyte);
}

consteval size64 operator""_TiB(const unsigned long long Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Tebibyte);
}

consteval size64 operator""_TiB(const long double Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Tebibyte);
}

consteval size64 operator""_KB(const unsigned long long Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Kilobyte);
}

consteval size64 operator""_KB(const long double Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Kilobyte);
}

consteval size64 operator""_MB(const unsigned long long Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Megabyte);
}

consteval size64 operator""_MB(const long double Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Megabyte);
}

consteval size64 operator""_GB(const unsigned long long Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Gigabyte);
}

consteval size64 operator""_GB(const long double Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Gigabyte);
}

consteval size64 operator""_TB(const unsigned long long Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Terabyte);
}

consteval size64 operator""_TB(const long double Value)
{
  return RSE::Private::ScaleUnit(Value, RSE::Private::Terabyte);
}
