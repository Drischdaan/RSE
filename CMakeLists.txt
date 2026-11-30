cmake_minimum_required(VERSION 4.5)

project(RavenStormEngine
  VERSION 0.0.0
  DESCRIPTION "Raven Storm Engine (RSE)"
  LANGUAGES CXX
)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/Engine/Build/CMake")

include(RseOptions)
include(RseBuildConfigs)
include(RseCompilerOptions)
include(RseLibrary)
include(RseDependencies)

enable_testing()

add_subdirectory(Engine/Source)
