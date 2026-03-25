function(make_tests TARGET_NAME)
    if (NOT OPTION_BUILD_TESTS)
        return()
    endif()

    set(options)
    set(oneValueArgs)
    set(multiValueArgs EXTERNAL_LIBRARIES TEST_FILES)
    cmake_parse_arguments(MT "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    set(TEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/test)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    if (NOT EXISTS ${TEST_DIR})
        return()
    endif()

    file(GLOB_RECURSE TEST_SOURCES
        ${TEST_DIR}/*.hpp
        ${TEST_DIR}/*.cpp
    )

    if (NOT TEST_SOURCES)
        return()
    endif()

    set(TEST_TARGET ${TARGET_NAME}Tests)
    message("-- building tests ${TEST_TARGET} for target ${TARGET_NAME}")

    add_executable(${TEST_TARGET} ${TEST_SOURCES})

    target_link_libraries(${TEST_TARGET} PUBLIC
        GTest::gtest_main
        ${TARGET_NAME}
        ${MT_EXTERNAL_LIBRARIES}
    )

    set_target_properties(${TEST_TARGET} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    )

    if(MT_TEST_FILES)
        add_custom_target(${TARGET_NAME}_testdata ALL
            COMMAND ${CMAKE_COMMAND} -E make_directory
                    ${CMAKE_BINARY_DIR}/test/data
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${MT_TEST_FILES}
                    ${CMAKE_BINARY_DIR}/test/data
        )

        add_dependencies(${TARGET_NAME}
                         ${TARGET_NAME}_testdata)
    endif()

    include(GoogleTest)
    gtest_discover_tests(
        ${TEST_TARGET}
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        DISCOVERY_TIMEOUT 300
    )
endfunction()
