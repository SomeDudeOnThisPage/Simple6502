cmake_minimum_required(VERSION 3.20..3.31.5)

file(
    GLOB_RECURSE SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp
)

file(
    GLOB_RECURSE HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/source/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/source/*.inl
)

add_library(SimpleSystemSimulator_Core ${SOURCES} ${HEADERS})
target_include_directories(SimpleSystemSimulator_Core
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)


make_tests(SimpleSystemSimulator_Core)
