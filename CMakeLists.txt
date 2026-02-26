cmake_minimum_required(VERSION 3.20..3.31.5)

project(
    SimpleSystemSimulator
    VERSION 0.0
    DESCRIPTION "Simple System Simulator"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Build tests" ON)

include(FetchContent)
FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.12.0
)

FetchContent_MakeAvailable(spdlog)

# TODO: MSVC Support?
#if (MSVC)
#    add_compile_options(/W4 /permissive-)
#else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wno-unused-local-typedefs)
#endif()

file(GLOB_RECURSE SOURCES
    ${CMAKE_SOURCE_DIR}/simple_system_simulator/*.cpp
)

file(GLOB_RECURSE HEADERS
    ${CMAKE_SOURCE_DIR}/simple_system_simulator/*.hpp
    ${CMAKE_SOURCE_DIR}/simple_system_simulator/*.inl
    ${CMAKE_SOURCE_DIR}/simple_system_simulator/*.h
)

add_library(LibSimpleSystemSimulator ${SOURCES} ${HEADERS})
target_link_libraries(LibSimpleSystemSimulator PRIVATE spdlog::spdlog_header_only)
target_include_directories(LibSimpleSystemSimulator
    PUBLIC
    ${CMAKE_SOURCE_DIR}/simple_system_simulator
)

add_executable(SimpleSystemSimulatorApp ${CMAKE_SOURCE_DIR}/simple_system_simulator/main.cpp)
target_link_libraries(SimpleSystemSimulatorApp PRIVATE LibSimpleSystemSimulator)
target_link_libraries(SimpleSystemSimulatorApp PRIVATE spdlog::spdlog_header_only)
set_target_properties(SimpleSystemSimulatorApp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
)

if (BUILD_TESTS)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    file(GLOB_RECURSE TEST_SOURCES
        ${CMAKE_SOURCE_DIR}/test/*.cpp
    )

    add_executable(SimpleSystemSimulatorTests ${TEST_SOURCES})

    target_include_directories(SimpleSystemSimulatorTests PRIVATE
        ${CMAKE_SOURCE_DIR}/mips-emulator
    )

    target_link_libraries(SimpleSystemSimulatorTests
        PRIVATE
        GTest::gtest_main
        LibSimpleSystemSimulator
    )

    include(GoogleTest)
    gtest_discover_tests(SimpleSystemSimulatorTests)
endif()

message(STATUS "=== Build Configuration ===")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Tests enabled: ${BUILD_TESTS}")
message(STATUS "Doxygen found: ${DOXYGEN_FOUND}")
