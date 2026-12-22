cmake_minimum_required(VERSION 4.5)
project(spatial_search
  LANGUAGES CXX
  VERSION 0.0.1
)

enable_testing()

include(GNUInstallDirs)
include(GoogleTest)

# Include CMake generators and utilities
include("${CMAKE_SOURCE_DIR}/cmake/algorithms.cc.cmake")

# Include third-party dependencies
include("${CMAKE_SOURCE_DIR}/cmake/third_party/google_benchmark.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/third_party/google_test.cmake")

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
option(USE_INTERPROCEDURAL_OPTIMIZATION "Use double precision as default for math types" ON)

if(USE_INTERPROCEDURAL_OPTIMIZATION)
  include(CheckIPOSupported)
  check_ipo_supported(RESULT IPO_SUPPORTED)
  if(IPO_SUPPORTED)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
  endif()
endif()

# Common libraries / interfaces
add_subdirectory("packages/api")
add_subdirectory("packages/core")

# Algorithm libraries registered via `register_algorithms`
add_subdirectory("packages/brute_force")
add_subdirectory("packages/kd_tree")
add_subdirectory("packages/quad_tree")
add_subdirectory("packages/uniform_grid")

# Must be last to ensure all packages have been registered via `register_algorithms`
add_subdirectory("packages/benchmark")
add_subdirectory("packages/test")
