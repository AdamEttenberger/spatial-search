cmake_minimum_required(VERSION 4.5)
project(algorithm_benchmark
  LANGUAGES CXX
  VERSION 0.0.1
)

add_executable("${PROJECT_NAME}")
set_target_properties("${PROJECT_NAME}" PROPERTIES
    OUTPUT_NAME "benchmark"
)

if(IPO_SUPPORTED)
  set_property(TARGET "${PROJECT_NAME}"
    PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE
  )
endif()

target_link_libraries("${PROJECT_NAME}"
  PRIVATE
    "api"
    "benchmark::benchmark"
)

target_sources("${PROJECT_NAME}"
  PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cc"
)

target_link_algorithms("${PROJECT_NAME}")
install(TARGETS "${PROJECT_NAME}")
