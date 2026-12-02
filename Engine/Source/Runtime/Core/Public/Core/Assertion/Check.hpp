// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/Assertion/Assertion.hpp"
#include "Core/CoreCompilerTraits.hpp"
#include "Core/CoreFeatureFlags.hpp"
#include "Core/CoreMacros.hpp"

#include <atomic>

#define _INNER_RSE_ASSERTION_FAILED(Kind, ExpressionText, Code, ...)                                               \
	do                                                                                                             \
	{                                                                                                              \
		static constexpr FAssertionSite RseAssertionSite{ ExpressionText, RSE_FILE_NAME, RSE_CURRENT_FUNCTION,     \
			__LINE__, EAssertionKind::Kind };                                                                      \
		if (FAssertion::Report(RseAssertionSite, FAssertion::ToPlatformErrorCode(Code) __VA_OPT__(, ) __VA_ARGS__) \
			== EAssertionAction::Break)                                                                            \
		{                                                                                                          \
			DEBUGBREAK();                                                                                          \
		}                                                                                                          \
		FAssertion::Abort();                                                                                       \
	} while (false)

#define _INNER_RSE_ASSERTION_IMPL(Kind, Expression, Code, ...)                               \
	do                                                                                       \
	{                                                                                        \
		if (!(Expression)) [[unlikely]]                                                      \
		{                                                                                    \
			_INNER_RSE_ASSERTION_FAILED(Kind, #Expression, Code __VA_OPT__(, ) __VA_ARGS__); \
		}                                                                                    \
	} while (false)

#define _INNER_RSE_CHECK_DISABLED(Expression) \
	do                                        \
	{                                         \
		(void)sizeof(!(Expression));          \
	} while (false)

#define _INNER_RSE_CHECK_CODE_DISABLED(Expression, Code) \
	do                                                   \
	{                                                    \
		(void)sizeof(!(Expression));                     \
		(void)sizeof(Code);                              \
	} while (false)

#define _INNER_RSE_VERIFY_DISABLED(Expression) \
	do                                         \
	{                                          \
		(void)(Expression);                    \
	} while (false)

#if RSE_FEATURE_FLAG_CHECKS
#	define RSE_CHECK(Expression) _INNER_RSE_ASSERTION_IMPL(Check, Expression, 0)
#	define RSE_CHECKF(Expression, Format, ...) \
		_INNER_RSE_ASSERTION_IMPL(Check, Expression, 0, Format __VA_OPT__(, ) __VA_ARGS__)
#	define RSE_VERIFY(Expression) _INNER_RSE_ASSERTION_IMPL(Verify, Expression, 0)
#	define RSE_VERIFYF(Expression, Format, ...) \
		_INNER_RSE_ASSERTION_IMPL(Verify, Expression, 0, Format __VA_OPT__(, ) __VA_ARGS__)
#	define RSE_CHECK_CODE(Expression, Code) _INNER_RSE_ASSERTION_IMPL(Check, Expression, Code)
#	define RSE_CHECKF_CODE(Expression, Code, Format, ...) \
		_INNER_RSE_ASSERTION_IMPL(Check, Expression, Code, Format __VA_OPT__(, ) __VA_ARGS__)
#	define RSE_VERIFY_CODE(Expression, Code) _INNER_RSE_ASSERTION_IMPL(Verify, Expression, Code)
#	define RSE_VERIFYF_CODE(Expression, Code, Format, ...) \
		_INNER_RSE_ASSERTION_IMPL(Verify, Expression, Code, Format __VA_OPT__(, ) __VA_ARGS__)
#	define RSE_CHECK_NO_ENTRY() \
		_INNER_RSE_ASSERTION_FAILED(NoEntry, "RSE_CHECK_NO_ENTRY()", 0, "Enclosing block should never be called")
#	define RSE_CHECK_NO_REENTRY()                                                                        \
		do                                                                                                \
		{                                                                                                 \
			static std::atomic<bool8> bHasBeenEntered{ false };                                           \
			if (bHasBeenEntered.exchange(true, std::memory_order_relaxed)) [[unlikely]]                   \
			{                                                                                             \
				_INNER_RSE_ASSERTION_FAILED(                                                              \
					NoReentry, "RSE_CHECK_NO_REENTRY()", 0, "Enclosing block was called more than once"); \
			}                                                                                             \
		} while (false)
#	define RSE_UNIMPLEMENTED() \
		_INNER_RSE_ASSERTION_FAILED(Unimplemented, "RSE_UNIMPLEMENTED()", 0, "Unimplemented function called")
#else
#	define RSE_CHECK(Expression) _INNER_RSE_CHECK_DISABLED(Expression)
#	define RSE_CHECKF(Expression, Format, ...) _INNER_RSE_CHECK_DISABLED(Expression)
#	define RSE_VERIFY(Expression) _INNER_RSE_VERIFY_DISABLED(Expression)
#	define RSE_VERIFYF(Expression, Format, ...) _INNER_RSE_VERIFY_DISABLED(Expression)
#	define RSE_CHECK_CODE(Expression, Code) _INNER_RSE_CHECK_CODE_DISABLED(Expression, Code)
#	define RSE_CHECKF_CODE(Expression, Code, Format, ...) _INNER_RSE_CHECK_CODE_DISABLED(Expression, Code)
#	define RSE_VERIFY_CODE(Expression, Code) _INNER_RSE_VERIFY_DISABLED(Expression)
#	define RSE_VERIFYF_CODE(Expression, Code, Format, ...) _INNER_RSE_VERIFY_DISABLED(Expression)
#	define RSE_CHECK_NO_ENTRY() FAssertion::Abort()
#	define RSE_CHECK_NO_REENTRY() \
		do                         \
		{                          \
		} while (false)
#	define RSE_UNIMPLEMENTED() FAssertion::Abort()
#endif

#if RSE_FEATURE_FLAG_CHECKS_SLOW
#	define RSE_CHECK_SLOW(Expression) RSE_CHECK(Expression)
#	define RSE_CHECKF_SLOW(Expression, Format, ...) RSE_CHECKF(Expression, Format __VA_OPT__(, ) __VA_ARGS__)
#	define RSE_CHECK_CODE_SLOW(Expression, Code) RSE_CHECK_CODE(Expression, Code)
#	define RSE_CHECKF_CODE_SLOW(Expression, Code, Format, ...) \
		RSE_CHECKF_CODE(Expression, Code, Format __VA_OPT__(, ) __VA_ARGS__)
#else
#	define RSE_CHECK_SLOW(Expression) _INNER_RSE_CHECK_DISABLED(Expression)
#	define RSE_CHECKF_SLOW(Expression, Format, ...) _INNER_RSE_CHECK_DISABLED(Expression)
#	define RSE_CHECK_CODE_SLOW(Expression, Code) _INNER_RSE_CHECK_CODE_DISABLED(Expression, Code)
#	define RSE_CHECKF_CODE_SLOW(Expression, Code, Format, ...) _INNER_RSE_CHECK_CODE_DISABLED(Expression, Code)
#endif
