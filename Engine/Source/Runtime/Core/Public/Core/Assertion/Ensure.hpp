// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/Assertion/Assertion.hpp"
#include "Core/CoreCompilerTraits.hpp"
#include "Core/CoreFeatureFlags.hpp"
#include "Core/CoreMacros.hpp"

#include <atomic>

#define _INNER_RSE_ENSURE_IMPL(bOnce, Expression, Code, ...)                                                       \
	(static_cast<bool>(Expression) || [&] NOINLINE(const char* RseEnsureFunction) -> bool                          \
		{                                                                                                          \
			static std::atomic<bool8> bRseEnsureHasReported{ false };                                              \
			if ((bOnce) && bRseEnsureHasReported.exchange(true, std::memory_order_relaxed))                        \
			{                                                                                                      \
				return false;                                                                                      \
			}                                                                                                      \
			const uint64 RseEnsureErrorCode = FAssertion::ToPlatformErrorCode(Code);                               \
			static const FAssertionSite RseAssertionSite{ #Expression, RSE_FILE_NAME, RseEnsureFunction, __LINE__, \
				EAssertionKind::Ensure };                                                                          \
			if (FAssertion::Report(RseAssertionSite, RseEnsureErrorCode __VA_OPT__(, ) __VA_ARGS__)                \
				== EAssertionAction::Break)                                                                        \
			{                                                                                                      \
				DEBUGBREAK();                                                                                      \
			}                                                                                                      \
			return false;                                                                                          \
		}(RSE_CURRENT_FUNCTION))

#define _INNER_RSE_ENSURE_DISABLED(Expression) (static_cast<bool>(Expression))

#define _INNER_RSE_ENSURE_CODE_DISABLED(Expression, Code) ((void)sizeof(Code), static_cast<bool>(Expression))

#if RSE_FEATURE_FLAG_ENSURES
#	define RSE_ENSURE(Expression) _INNER_RSE_ENSURE_IMPL(true, Expression, 0)
#	define RSE_ENSUREF(Expression, Format, ...) \
		_INNER_RSE_ENSURE_IMPL(true, Expression, 0, Format __VA_OPT__(, ) __VA_ARGS__)
#	define RSE_ENSURE_ALWAYS(Expression) _INNER_RSE_ENSURE_IMPL(false, Expression, 0)
#	define RSE_ENSUREF_ALWAYS(Expression, Format, ...) \
		_INNER_RSE_ENSURE_IMPL(false, Expression, 0, Format __VA_OPT__(, ) __VA_ARGS__)
#	define RSE_ENSURE_CODE(Expression, Code) _INNER_RSE_ENSURE_IMPL(true, Expression, Code)
#	define RSE_ENSUREF_CODE(Expression, Code, Format, ...) \
		_INNER_RSE_ENSURE_IMPL(true, Expression, Code, Format __VA_OPT__(, ) __VA_ARGS__)
#	define RSE_ENSURE_CODE_ALWAYS(Expression, Code) _INNER_RSE_ENSURE_IMPL(false, Expression, Code)
#	define RSE_ENSUREF_CODE_ALWAYS(Expression, Code, Format, ...) \
		_INNER_RSE_ENSURE_IMPL(false, Expression, Code, Format __VA_OPT__(, ) __VA_ARGS__)
#else
#	define RSE_ENSURE(Expression) _INNER_RSE_ENSURE_DISABLED(Expression)
#	define RSE_ENSUREF(Expression, Format, ...) _INNER_RSE_ENSURE_DISABLED(Expression)
#	define RSE_ENSURE_ALWAYS(Expression) _INNER_RSE_ENSURE_DISABLED(Expression)
#	define RSE_ENSUREF_ALWAYS(Expression, Format, ...) _INNER_RSE_ENSURE_DISABLED(Expression)
#	define RSE_ENSURE_CODE(Expression, Code) _INNER_RSE_ENSURE_CODE_DISABLED(Expression, Code)
#	define RSE_ENSUREF_CODE(Expression, Code, Format, ...) _INNER_RSE_ENSURE_CODE_DISABLED(Expression, Code)
#	define RSE_ENSURE_CODE_ALWAYS(Expression, Code) _INNER_RSE_ENSURE_CODE_DISABLED(Expression, Code)
#	define RSE_ENSUREF_CODE_ALWAYS(Expression, Code, Format, ...) _INNER_RSE_ENSURE_CODE_DISABLED(Expression, Code)
#endif
