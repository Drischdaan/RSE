// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreCompilerTraits.hpp"
#include "Core/CoreTypes.hpp"

#include <concepts>
#include <format>
#include <type_traits>

enum class EAssertionKind : uint8
{
	Check,
	Verify,
	Ensure,
	NoEntry,
	NoReentry,
	Unimplemented
};

enum class EAssertionAction : uint8
{
	Continue,
	Break
};

struct FAssertionSite
{
	const char* Expression = "";
	const char* File = "";
	const char* Function = "";
	int32 Line = 0;
	EAssertionKind Kind = EAssertionKind::Check;
};

struct FAssertionFailure
{
	const FAssertionSite* Site = nullptr;
	const char* Message = "";
	uint64 PlatformErrorCode = 0;
};

using FAssertionHandler = EAssertionAction (*)(const FAssertionFailure& Failure);

class CORE_API FAssertion
{
public:
	static void SetHandler(FAssertionHandler NewHandler);
	static void ResetHandler();

	NOINLINE static EAssertionAction Report(const FAssertionSite& Site, uint64 PlatformErrorCode);

	NORETURN NOINLINE static void Abort();

public:
	template <std::integral TCode>
	static constexpr uint64 ToPlatformErrorCode(const TCode Code)
	{
		return static_cast<uint64>(static_cast<std::make_unsigned_t<TCode>>(Code));
	}

	template <typename... TArguments>
	static EAssertionAction Report(const FAssertionSite& Site, const uint64 PlatformErrorCode,
		std::format_string<TArguments...> Format, TArguments&&... Arguments)
	{
		return ReportFormatted(Site, PlatformErrorCode, Format.get(), std::make_format_args(Arguments...));
	}

private:
	NOINLINE static EAssertionAction ReportFormatted(
		const FAssertionSite& Site, uint64 PlatformErrorCode, std::string_view Format, std::format_args Arguments);
};
