cmake_minimum_required(VERSION 4.5)
project(brute_force
  LANGUAGES CXX
  VERSION 0.0.1
)

add_library("${PROJECT_NAME}" STATIC)

if(IPO_SUPPORTED)
  set_property(TARGET "${PROJECT_NAME}"
    PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE
  )
endif()

target_link_libraries("${PROJECT_NAME}"
  PRIVATE
    "api"
    "core"
)

target_include_directories("${PROJECT_NAME}"
  PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_sources("${PROJECT_NAME}"
  PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/algorithm.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/brute_force.cc"
)

register_algorithms("${PROJECT_NAME}" "register_${PROJECT_NAME}")
install(TARGETS "${PROJECT_NAME}")
