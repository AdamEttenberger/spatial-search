cmake_minimum_required(VERSION 4.5)
project(core
  LANGUAGES CXX
  VERSION 0.0.1
)

add_library("${PROJECT_NAME}" INTERFACE)

if(IPO_SUPPORTED)
  set_property(TARGET "${PROJECT_NAME}"
    PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE
  )
endif()

target_include_directories("${PROJECT_NAME}"
  INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

install(TARGETS "${PROJECT_NAME}")
