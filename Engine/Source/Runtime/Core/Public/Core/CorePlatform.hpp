// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#if defined(_WIN64)
#  define RSE_PLATFORM_WINDOWS 1
#  define RSE_PLATFORM_NAME Windows
#else
#  error Unsupported platform
#endif

#if (defined(_M_X64) || defined(_M_AMD64)) && !defined(_M_ARM64EC)
#  define RSE_PROCESSOR_X64 1
#elif defined(_M_IX86)
#  error 32-bit x86 is unsupported
#else
#  error Unsupported processor
#endif

#define RSE_PLATFORM_POINTER_SIZE 8
#define RSE_PLATFORM_DEFAULT_ALIGNMENT 16

#ifndef RSE_PROCESSOR_CACHE_LINE_SIZE
#  define RSE_PROCESSOR_CACHE_LINE_SIZE 64
#endif

#pragma region Define all undefined macros

#ifndef RSE_PLATFORM_WINDOWS
#  define RSE_PLATFORM_WINDOWS 0
#endif

#ifndef RSE_PROCESSOR_X64
#  define RSE_PROCESSOR_X64 0
#endif

#pragma endregion

static_assert(sizeof(void*) == RSE_PLATFORM_POINTER_SIZE);

#ifdef __STDCPP_DEFAULT_NEW_ALIGNMENT__
static_assert(__STDCPP_DEFAULT_NEW_ALIGNMENT__ == RSE_PLATFORM_DEFAULT_ALIGNMENT);
#endif
