// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#ifndef RSE_FEATURE_FLAG_CHECKS
#	if RSE_BUILD_DEBUG || RSE_BUILD_DEVELOPMENT
#		define RSE_FEATURE_FLAG_CHECKS 1
#	else
#		define RSE_FEATURE_FLAG_CHECKS 0
#	endif
#endif

#ifndef RSE_FEATURE_FLAG_CHECKS_SLOW
#	if RSE_BUILD_DEBUG
#		define RSE_FEATURE_FLAG_CHECKS_SLOW 1
#	else
#		define RSE_FEATURE_FLAG_CHECKS_SLOW 0
#	endif
#endif

#ifndef RSE_FEATURE_FLAG_ENSURES
#	if RSE_BUILD_DEBUG || RSE_BUILD_DEVELOPMENT
#		define RSE_FEATURE_FLAG_ENSURES 1
#	else
#		define RSE_FEATURE_FLAG_ENSURES 0
#	endif
#endif
