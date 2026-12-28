cmake_minimum_required(VERSION 3.25)
project(Don LANGUAGES CXX)
if(NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    file(TOUCH "${CMAKE_BINARY_DIR}/.gdignore")
endif()

include(CTest)
add_subdirectory(native)
