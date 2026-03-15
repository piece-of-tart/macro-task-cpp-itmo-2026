function(mini_catch_discover_tests target)
    if(POLICY CMP0110)
        cmake_policy(SET CMP0110 NEW)
    endif()

    set(options)
    set(oneValueArgs
        WORKING_DIRECTORY
        TEST_PREFIX
        TEST_SUFFIX
        TEST_LIST
        DISCOVERY_MODE
    )
    set(multiValueArgs
        EXTRA_ARGS
        DISCOVERY_EXTRA_ARGS
    )
    cmake_parse_arguments(MCT "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    if(NOT TARGET "${target}")
        message(FATAL_ERROR "mini_catch_discover_tests: '${target}' is not a target")
    endif()

    if(NOT MCT_WORKING_DIRECTORY)
        set(MCT_WORKING_DIRECTORY "$<TARGET_FILE_DIR:${target}>")
    endif()

    if(NOT MCT_DISCOVERY_MODE)
        set(MCT_DISCOVERY_MODE PRE_TEST)
    endif()

    if(NOT MCT_DISCOVERY_MODE STREQUAL "PRE_TEST")
        message(FATAL_ERROR "mini_catch_discover_tests: this minimal implementation supports only DISCOVERY_MODE PRE_TEST")
    endif()

    set(_impl "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/mini_catch_discover_tests_impl.cmake")
    if(NOT EXISTS "${_impl}")
        message(FATAL_ERROR "mini_catch_discover_tests: implementation script not found: ${_impl}")
    endif()

    string(REPLACE ";" " " _extra_args_str "${MCT_EXTRA_ARGS}")
    string(REPLACE ";" " " _discovery_extra_args_str "${MCT_DISCOVERY_EXTRA_ARGS}")

    set(_generated_include "${CMAKE_CURRENT_BINARY_DIR}/${target}_mini_catch_include.cmake")
    set(_generated_ctest_file "${CMAKE_CURRENT_BINARY_DIR}/${target}_mini_catch_tests.cmake")

    file(GENERATE
        OUTPUT "${_generated_include}"
        CONTENT
"set(TEST_EXECUTABLE \"$<TARGET_FILE:${target}>\")
set(TEST_WORKING_DIR \"${MCT_WORKING_DIRECTORY}\")
set(TEST_PREFIX \"${MCT_TEST_PREFIX}\")
set(TEST_SUFFIX \"${MCT_TEST_SUFFIX}\")
set(TEST_LIST \"${MCT_TEST_LIST}\")
set(TEST_EXTRA_ARGS \"${_extra_args_str}\")
set(TEST_DISCOVERY_EXTRA_ARGS \"${_discovery_extra_args_str}\")
set(CTEST_FILE \"${_generated_ctest_file}\")
include(\"${_impl}\")
include(\"${_generated_ctest_file}\")
"
    )

    set_property(DIRECTORY APPEND PROPERTY TEST_INCLUDE_FILES "${_generated_include}")
endfunction()
