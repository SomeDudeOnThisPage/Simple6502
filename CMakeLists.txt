cmake_minimum_required(VERSION 3.20..3.31.5)

project(
    GameBoyEmulator
    VERSION 0.0
    DESCRIPTION "Simple System Simulator"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(OPTION_BUILD_TESTS "Build tests" ON)

include(cmake/ExternalDependencies.cmake)
include(cmake/AddTests.cmake)

message(STATUS "=== Build Configuration ===")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Tests enabled: ${OPTION_BUILD_TESTS}")
message(STATUS "Doxygen found: ${DOXYGEN_FOUND}")

add_compile_options(-Wall -Wextra -Wpedantic -Wno-unused-local-typedefs)

add_subdirectory(simple_system_simulator/core)
add_subdirectory(simple_system_simulator/gb)
