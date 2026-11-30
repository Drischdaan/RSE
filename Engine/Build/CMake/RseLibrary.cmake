function(_rse_resolve_dependencies OutVar)
  set(Resolved "")
  foreach(Dependency IN LISTS ARGN)
    if(TARGET Rse::${Dependency})
      list(APPEND Resolved Rse::${Dependency})
    else()
      list(APPEND Resolved ${Dependency})
    endif()
  endforeach()
  set(${OutVar} ${Resolved} PARENT_SCOPE)
endfunction()

function(_rse_configure_target TargetName Name)
  rse_set_compiler_options(${TargetName})

  if(RSE_USE_PCH AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Private/${Name}PCH.hpp")
    target_precompile_headers(${TargetName} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Private/${Name}PCH.hpp")
  endif()

  set_target_properties(${TargetName} PROPERTIES
    UNITY_BUILD ${RSE_UNITY_BUILD}
    UNITY_BUILD_BATCH_SIZE 16
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
  )
endfunction()

function(rse_add_library Name)
  cmake_parse_arguments(PARSE_ARGV 1 Arg "STATIC;SHARED" "FOLDER" "PUBLIC_DEPS;PRIVATE_DEPS;PUBLIC_DEFINES;PRIVATE_DEFINES")
  if(Arg_STATIC AND Arg_SHARED)
    message(FATAL_ERROR "RSE: Library ${Name} cannot be both STATIC and SHARED")
  elseif(Arg_STATIC)
    set(LibraryType STATIC)
  elseif(Arg_SHARED)
    set(LibraryType SHARED)
  else()
    set(LibraryType ${RSE_DEFAULT_LIBRARY_TYPE})
  endif()

  file(GLOB_RECURSE Sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cpp"
  )

  set(TargetName Rse${Name})
  add_library(${TargetName} ${LibraryType} ${Sources})
  add_library(Rse::${Name} ALIAS ${TargetName})

  string(TOUPPER ${Name} UpperName)
  set(GeneratedPublicDir "${CMAKE_CURRENT_BINARY_DIR}/Generated/Public")

  if(LibraryType STREQUAL "STATIC")
    target_compile_definitions(${TargetName} PUBLIC "${UpperName}_API=")
  else()
    if(WIN32)
			set(ExportAttribute "__declspec(dllexport)")
			set(ImportAttribute "__declspec(dllimport)")
		endif()
		target_compile_definitions(${TargetName}
			PRIVATE "${UpperName}_API=${ExportAttribute}"
			INTERFACE "${UpperName}_API=${ImportAttribute}"
		)

		set(AnchorSource "${CMAKE_CURRENT_BINARY_DIR}/Generated/Private/${Name}ModuleAnchor.cpp")
		file(CONFIGURE OUTPUT "${AnchorSource}"
			CONTENT "${UpperName}_API void Rse${Name}ModuleAnchor()\n{\n}\n"
		)
		target_sources(${TargetName} PRIVATE "${AnchorSource}")
  endif()

  target_include_directories(${TargetName}
		PUBLIC
			"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>"
			"$<BUILD_INTERFACE:${GeneratedPublicDir}>"
		PRIVATE
			"${CMAKE_CURRENT_SOURCE_DIR}/Private"
	)

	_rse_resolve_dependencies(PublicDeps ${Arg_PUBLIC_DEPS})
	_rse_resolve_dependencies(PrivateDeps ${Arg_PRIVATE_DEPS})
	target_link_libraries(${TargetName} PUBLIC ${PublicDeps} PRIVATE ${PrivateDeps})
	target_compile_definitions(${TargetName}
		PUBLIC ${Arg_PUBLIC_DEFINES}
		PRIVATE RSE_LIBRARY_NAME="${Name}" ${Arg_PRIVATE_DEFINES}
	)

	_rse_configure_target(${TargetName} ${Name})

	if(NOT Arg_FOLDER)
		set(Arg_FOLDER "Engine/Runtime")
	endif()
	set_target_properties(${TargetName} PROPERTIES FOLDER ${Arg_FOLDER})
	source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${Sources})

	if(RSE_BUILD_TESTS AND IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Test")
		_rse_add_library_tests(${TargetName})
	endif()
endfunction()

function(_rse_add_test_executable ExecutableName LibraryTarget Folder)
	add_executable(${ExecutableName} ${ARGN})
	target_include_directories(${ExecutableName} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Test")
	target_link_libraries(${ExecutableName} PRIVATE ${LibraryTarget})
	_rse_configure_target(${ExecutableName} ${ExecutableName})
	set_target_properties(${ExecutableName} PROPERTIES
		FOLDER ${Folder}
		UNITY_BUILD OFF
		RUNTIME_OUTPUT_DIRECTORY "${RSE_BINARIES_DIR}/TestExecutables"
	)

	if(WIN32)
		set(RuntimeDlls "$<TARGET_RUNTIME_DLLS:${ExecutableName}>")
		add_custom_command(TARGET ${ExecutableName} POST_BUILD
			COMMAND "$<IF:$<BOOL:${RuntimeDlls}>,${CMAKE_COMMAND};-E;copy_if_different;${RuntimeDlls};$<TARGET_FILE_DIR:${ExecutableName}>,${CMAKE_COMMAND};-E;true>"
			COMMAND_EXPAND_LISTS
		)
	endif()

	source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${ARGN})
endfunction()

function(_rse_add_library_tests TargetName)
	file(GLOB_RECURSE TestSources CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/Test/*.hpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/Test/*.cpp"
	)
	set(BenchmarkSources ${TestSources})
	list(FILTER BenchmarkSources INCLUDE REGEX "Benchmarks\\.cpp$")
	list(FILTER TestSources EXCLUDE REGEX "Benchmarks\\.cpp$")

	if(TestSources MATCHES "\\.cpp")
		_rse_add_test_executable(${TargetName}Tests ${TargetName} "Tests" ${TestSources})
		target_link_libraries(${TargetName}Tests PRIVATE GTest::gtest GTest::gtest_main)
		gtest_discover_tests(${TargetName}Tests DISCOVERY_MODE PRE_TEST NO_PRETTY_TYPES)
	endif()

	if(BenchmarkSources)
		_rse_add_test_executable(${TargetName}Benchmarks ${TargetName} "Benchmarks" ${BenchmarkSources})
		target_link_libraries(${TargetName}Benchmarks PRIVATE benchmark::benchmark benchmark::benchmark_main)
	endif()
endfunction()

function(rse_add_program Name)
	cmake_parse_arguments(PARSE_ARGV 1 Arg "" "FOLDER" "PRIVATE_DEPS")

	file(GLOB_RECURSE Sources CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/Private/*.hpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cpp"
	)

	add_executable(${Name} ${Sources})
	target_include_directories(${Name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Private")
	_rse_resolve_dependencies(PrivateDeps ${Arg_PRIVATE_DEPS})
	target_link_libraries(${Name} PRIVATE ${PrivateDeps})
	_rse_configure_target(${Name} ${Name})

	if(NOT Arg_FOLDER)
		set(Arg_FOLDER "Programs")
	endif()
	set_target_properties(${Name} PROPERTIES FOLDER ${Arg_FOLDER})
	source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${Sources})
endfunction()

function(rse_add_test Name)
	rse_add_program(${Name} FOLDER "Tests" ${ARGN})
	add_test(NAME ${Name} COMMAND ${Name})
endfunction()