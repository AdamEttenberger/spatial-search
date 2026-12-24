cmake_minimum_required(VERSION 4.5)
project(algorithm_unit_tests
  LANGUAGES CXX
  VERSION 0.0.1
)

add_executable("${PROJECT_NAME}")
set_target_properties("${PROJECT_NAME}" PROPERTIES
    OUTPUT_NAME "unit_tests"
)

target_link_libraries("${PROJECT_NAME}"
  PRIVATE
    "api"
    "GTest::gtest_main"
)

target_sources("${PROJECT_NAME}"
  PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/check_test.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/span_heap_test.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/uniform_grid_test.cc"
)

target_link_algorithms("${PROJECT_NAME}")
install(TARGETS "${PROJECT_NAME}")
gtest_discover_tests("${PROJECT_NAME}"
  DISCOVERY_MODE PRE_TEST
)
