// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#include "Core/CoreCompiler.hpp"

#if RSE_COMPILER_MSVC
#	define FORCEINLINE __forceinline
#	define NOINLINE [[msvc::noinline]]
#	define DEBUGBREAK() __debugbreak()
#	define NO_UNIQUE_ADDRESS [[msvc::no_unique_address]]
#	define NODISCARD [[nodiscard]]
#	define NORETURN [[noreturn]]
#	define DEPRECATED(...) [[deprecated __VA_OPT__((__VA_ARGS__))]]
#	define LIKELY [[likely]]
#	define UNLIKELY [[unlikely]]
#	define MAYBE_UNUSED [[maybe_unused]]
#endif
