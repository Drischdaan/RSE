// Raven Storm Studio @ 2026. All Rights Reserved.

#include "Core/Assertion/Assertion.hpp"

#include "Core/Platform/PlatformMisc.hpp"

#include <print>

namespace
{
	constexpr size64 MaxMessageLength = 2048;

	const char* GetKindName(const EAssertionKind Kind)
	{
		switch (Kind)
		{
			case EAssertionKind::Check:
				return "Check";
			case EAssertionKind::Verify:
				return "Verify";
			case EAssertionKind::Ensure:
				return "Ensure";
			case EAssertionKind::NoEntry:
				return "No-entry check";
			case EAssertionKind::NoReentry:
				return "No-reentry check";
			case EAssertionKind::Unimplemented:
				return "Unimplemented check";
		}
		return "Assertion";
	}

	EAssertionAction DefaultHandler(const FAssertionFailure& Failure)
	{
		const FAssertionSite& Site = *Failure.Site;
		std::println(stderr, "{} failed: {}", GetKindName(Site.Kind), Site.Expression);
		if (Failure.Message[0] != '\0')
		{
			std::println(stderr, "  Message:  {}", Failure.Message);
		}
		if (Failure.PlatformErrorCode != 0)
		{
			std::println(stderr, "  Error:    0x{:08X} ({})", Failure.PlatformErrorCode, Failure.PlatformErrorCode);
		}
		std::println(stderr, "  Location: {}({})\n  Function: {}", Site.File, Site.Line, Site.Function);
		(void)std::fflush(stderr);
		return FPlatformMisc::IsDebuggerAttached() ? EAssertionAction::Break : EAssertionAction::Continue;
	}

	constinit std::atomic<FAssertionHandler> GHandler = { &DefaultHandler };

	EAssertionAction Dispatch(const FAssertionFailure& Failure)
	{
		return GHandler.load(std::memory_order_acquire)(Failure);
	}

	struct FBoundedWriter
	{
		using difference_type = std::ptrdiff_t;

		char* Cursor;
		char* End;

		FBoundedWriter& operator*()
		{
			return *this;
		}

		FBoundedWriter& operator++()
		{
			return *this;
		}

		FBoundedWriter operator++(int)
		{
			return *this;
		}

		FBoundedWriter& operator=(const char Character)
		{
			if (Cursor != End)
			{
				*Cursor++ = Character;
			}
			return *this;
		}
	};
}

void FAssertion::SetHandler(const FAssertionHandler NewHandler)
{
	GHandler.exchange(NewHandler != nullptr ? NewHandler : &DefaultHandler, std::memory_order_acq_rel);
}

void FAssertion::ResetHandler()
{
	SetHandler(nullptr);
}

EAssertionAction FAssertion::Report(const FAssertionSite& Site, const uint64 PlatformErrorCode)
{
	return Dispatch({ &Site, "", PlatformErrorCode });
}

void FAssertion::Abort()
{
	(void)std::fflush(nullptr);
	std::abort();
}

EAssertionAction FAssertion::ReportFormatted(const FAssertionSite& Site, const uint64 PlatformErrorCode,
	const std::string_view Format, const std::format_args Arguments)
{
	char Message[MaxMessageLength];
	const FBoundedWriter Result =
		std::vformat_to(FBoundedWriter{ Message, Message + MaxMessageLength - 1 }, Format, Arguments);
	*Result.Cursor = '\0';
	return Dispatch({ &Site, Message, PlatformErrorCode });
}
