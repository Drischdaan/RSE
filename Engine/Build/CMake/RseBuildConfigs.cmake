set(RSE_CONFIGURATIONS Debug Development Shipping)

get_property(RSE_IS_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)

if(RSE_IS_MULTI_CONFIG)
  option(RSE_SHIPPING_SOLUTION "Multi-config generators: Generate a Shipping-only solution instead of Debug/Development" OFF)
  
  if(RSE_SHIPPING_SOLUTION)
    set(CMAKE_CONFIGURATION_TYPES Shipping CACHE STRING "" FORCE)
  else()
    set(CMAKE_CONFIGURATION_TYPES Debug Development CACHE STRING "" FORCE)
  endif()
else()
  if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Development CACHE STRING "Build Configuration" FORCE)
  endif()

  set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS ${RSE_CONFIGURATIONS})

  if(NOT CMAKE_BUILD_TYPE IN_LIST RSE_CONFIGURATIONS)
    message(FATAL_ERROR "RSE: CMAKE_BUILD_TYPE must be one of: ${RSE_CONFIGURATIONS}")
  endif()
endif()

if(RSE_SHIPPING_SOLUTION OR (NOT RSE_IS_MULTI_CONFIG AND CMAKE_BUILD_TYPE STREQUAL "Shipping"))
	set(RSE_DEFAULT_LIBRARY_TYPE STATIC)
else()
	set(RSE_DEFAULT_LIBRARY_TYPE SHARED)
endif()
message(STATUS "RSE: engine libraries default to ${RSE_DEFAULT_LIBRARY_TYPE}")

function(rse_set_default_flags Variable Value)
	if("${${Variable}}" STREQUAL "")
		set(${Variable} "${Value}" CACHE STRING "" FORCE)
	endif()
endfunction()

if(MSVC)
	foreach(Language C CXX)
		if(CMAKE_${Language}_COMPILER_ID STREQUAL "MSVC")
			set(CMAKE_${Language}_FLAGS_DEBUG "/Od /RTC1" CACHE STRING "" FORCE)
			rse_set_default_flags(CMAKE_${Language}_FLAGS_SHIPPING "/O2 /Ob3 /DNDEBUG")
		else()
			set(CMAKE_${Language}_FLAGS_DEBUG "/Od" CACHE STRING "" FORCE)
			rse_set_default_flags(CMAKE_${Language}_FLAGS_SHIPPING "/O2 /DNDEBUG")
		endif()
		rse_set_default_flags(CMAKE_${Language}_FLAGS_DEVELOPMENT "/O2")
	endforeach()
	if(RSE_COMPILER_CACHE)
		set(RseMsvcDebugFormat Embedded)
	else()
		set(RseMsvcDebugFormat ProgramDatabase)
	endif()
	set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,Development>:${RseMsvcDebugFormat}>")
	foreach(LinkerKind EXE SHARED MODULE)
		rse_set_default_flags(CMAKE_${LinkerKind}_LINKER_FLAGS_DEVELOPMENT "/DEBUG /INCREMENTAL:NO /OPT:REF /OPT:ICF")
		rse_set_default_flags(CMAKE_${LinkerKind}_LINKER_FLAGS_SHIPPING "/INCREMENTAL:NO /OPT:REF /OPT:ICF")
	endforeach()
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

	if(NOT RSE_ENABLE_EXCEPTIONS)
		string(REGEX REPLACE "(^| )/(GR|EHsc)( |$)" " " CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
		add_compile_definitions(_HAS_EXCEPTIONS=0)
	endif()
endif()

include(CheckIPOSupported)
check_ipo_supported(RESULT RSE_IPO_SUPPORTED OUTPUT RSE_IPO_ERROR LANGUAGES C CXX)
if(RSE_IPO_SUPPORTED)
	set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_SHIPPING ON)
endif()

set(CMAKE_MAP_IMPORTED_CONFIG_DEVELOPMENT RelWithDebInfo Release "")
set(CMAKE_MAP_IMPORTED_CONFIG_SHIPPING Release RelWithDebInfo "")

if(WIN32)
	add_compile_definitions(UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
endif()

add_compile_definitions(
	RSE_BUILD_DEBUG=$<IF:$<CONFIG:Debug>,1,0>
	RSE_BUILD_DEVELOPMENT=$<IF:$<CONFIG:Development>,1,0>
	RSE_BUILD_SHIPPING=$<IF:$<CONFIG:Shipping>,1,0>
	RSE_BUILD_CONFIG_NAME="$<CONFIG>"
)