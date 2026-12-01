include(FetchContent)

set(MI_OVERRIDE OFF)
set(MI_BUILD_SHARED OFF)
set(MI_BUILD_STATIC ON)
set(MI_BUILD_OBJECT OFF)
set(MI_BUILD_TESTS OFF)
set(MI_WIN_REDIRECT OFF)
set(MI_NO_PADDING ON)
FetchContent_Declare(mimalloc
	URL https://github.com/microsoft/mimalloc/archive/refs/tags/v3.6.1.tar.gz
	URL_HASH SHA256=2672e6a99d4579fb4bb32d9de0d63aa424ce600d31fbfaf06eb74d940d2e07a6
	SYSTEM
)

set(CMAKE_FOLDER ThirdParty)
FetchContent_MakeAvailable(mimalloc)
unset(CMAKE_FOLDER)

if(RSE_BUILD_TESTS)
	set(BUILD_GMOCK ON)
	set(INSTALL_GTEST OFF)
	set(gtest_force_shared_crt ON)
	FetchContent_Declare(googletest
		URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz
		URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
		SYSTEM
	)

	set(BENCHMARK_ENABLE_TESTING OFF)
	set(BENCHMARK_ENABLE_GTEST_TESTS OFF)
	set(BENCHMARK_ENABLE_INSTALL OFF)
	set(BENCHMARK_INSTALL_DOCS OFF)
	set(BENCHMARK_INSTALL_TOOLS OFF)
	set(BENCHMARK_ENABLE_WERROR OFF)
	set(BENCHMARK_ENABLE_EXCEPTIONS ${RSE_ENABLE_EXCEPTIONS})
	FetchContent_Declare(benchmark
		URL https://github.com/google/benchmark/archive/refs/tags/v1.10.0.tar.gz
		URL_HASH SHA256=acc5c7c0fbed855c4aaa2d7c3c36fb82b0c15c28f4e151e3f679c2fc0aa404af
		SYSTEM
	)

	set(CMAKE_FOLDER ThirdParty)
	FetchContent_MakeAvailable(googletest benchmark)
	unset(CMAKE_FOLDER)

	include(GoogleTest)
endif()
