cmake_minimum_required(VERSION 3.28)
project(client_server_architecture VERSION 1.0.0 LANGUAGES CXX)

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 21)
    message(FATAL_ERROR "Required minimum clang version 21, but was ${CMAKE_CXX_COMPILER_VERSION}.")
endif ()

Set(CMAKE_CXX_STANDARD 23)
Set(CMAKE_CXX_STANDARD_REQUIRED ON)
Set(CMAKE_CXX_EXTENSIONS ON)

Set(OUTPUT_DIR ${CMAKE_BINARY_DIR}/bin)
Set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR})
Set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${OUTPUT_DIR})

add_subdirectory(core)
add_subdirectory(project1)
add_subdirectory(project2)
add_subdirectory(project3)