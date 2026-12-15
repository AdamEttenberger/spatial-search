cmake_minimum_required(VERSION 4.5)
project(api
  LANGUAGES CXX
  VERSION 0.0.1
)

add_library("${PROJECT_NAME}" INTERFACE)

target_link_libraries("${PROJECT_NAME}"
  INTERFACE
    "core"
)

target_include_directories("${PROJECT_NAME}"
  INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

install(TARGETS "${PROJECT_NAME}")
