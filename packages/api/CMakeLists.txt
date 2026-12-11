cmake_minimum_required(VERSION 4.5)
project(api
  LANGUAGES CXX
  VERSION 0.0.1
)

add_library("${PROJECT_NAME}" INTERFACE)

target_compile_definitions("${PROJECT_NAME}"
  INTERFACE
    "USE_DOUBLE_PRECISION=$<IF:$<BOOL:${USE_DOUBLE_PRECISION}>,1,0>"
)

target_compile_options("${PROJECT_NAME}"
  INTERFACE
    "$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/W4>"
    "$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/w14265>"
    "$<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-Wconversion;-Wdouble-promotion>"
)

target_include_directories("${PROJECT_NAME}"
  INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

install(TARGETS "${PROJECT_NAME}")
