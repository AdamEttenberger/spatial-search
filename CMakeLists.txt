cmake_minimum_required(VERSION 4.5)
project(spatial_search
  LANGUAGES CXX
  VERSION 0.0.1
)

include(GNUInstallDirs)
include(CheckIPOSupported)
check_ipo_supported(RESULT IPO_SUPPORTED)

# Include CMake generators and utilities
include("${CMAKE_SOURCE_DIR}/cmake/algorithms.cc.cmake")

# Include third-party dependencies
include("${CMAKE_SOURCE_DIR}/cmake/third_party/google_benchmark.cmake")

# Project compilation rules
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
set(CMAKE_LINK_WARNING_AS_ERROR ON)

if(MSVC)
  set(CMAKE_CXX_STANDARD_REQUIRED OFF)
  add_compile_options(/std:c++latest)
else()
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()

option(USE_DOUBLE_PRECISION "Use double precision as default for math types" ON)
option(USE_DOUBLE_PRECISION "Use double precision as default for math types" OFF)

# Common libraries / interfaces
add_subdirectory("packages/api")
add_subdirectory("packages/core")

# Algorithm libraries registered via `register_algorithms`
add_subdirectory("packages/brute_force")
add_subdirectory("packages/uniform_grid")

# Must be last to ensure all packages have been registered via `register_algorithms`
add_subdirectory("packages/benchmark")
