// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#ifdef _MSC_VER
#  define RSE_COMPILER_MSVC 1
#  define RSE_COMPILER_NAME MSVC
#  define RSE_COMPILER_VERSION_RAW _MSC_VER
#  define RSE_COMPILER_VERSION_MAJOR _MSC_VER
#  define RSE_COMPILER_VERSION_MINOR 0
#  define RSE_COMPILER_VERSION_PATCH 0
#else
#  error Unsupported compiler
#endif

#ifndef RSE_COMPILER_MSVC
#  define RSE_COMPILER_MSVC 0
#endif
