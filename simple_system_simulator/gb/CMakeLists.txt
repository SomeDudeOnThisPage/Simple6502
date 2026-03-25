cmake_minimum_required(VERSION 3.20..3.31.5)

option(SM83_TEST_SAMPLES)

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

add_library(SimpleSystemSimulator_SM83 ${SOURCES} ${HEADERS})
target_include_directories(SimpleSystemSimulator_SM83
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../core/include
)

target_link_libraries(
    SimpleSystemSimulator_SM83
    SimpleSystemSimulator_Core
)

# copy memtrace files used for testing into the build directory
file(GLOB_RECURSE SM83_JSON_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/lib/SM83TraceFiles/v2/*.json")
make_tests(
    SimpleSystemSimulator_SM83
    EXTERNAL_LIBRARIES nlohmann_json::nlohmann_json
    TEST_FILES ${SM83_JSON_FILES}
)
target_compile_definitions(SimpleSystemSimulator_SM83Tests PUBLIC SM83_TEST_SAMPLES=10)
