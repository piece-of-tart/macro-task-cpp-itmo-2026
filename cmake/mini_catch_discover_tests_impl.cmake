if(POLICY CMP0110)
    cmake_policy(SET CMP0110 NEW)
endif()

function(_mini_catch_add_command name)
    set(_args "")
    math(EXPR _last_arg "${ARGC} - 1")
    foreach(_n RANGE 1 ${_last_arg})
        set(_arg "${ARGV${_n}}")
        if(_arg MATCHES "[^-./:a-zA-Z0-9_]")
            set(_args "${_args} [==[${_arg}]==]")
        else()
            set(_args "${_args} ${_arg}")
        endif()
    endforeach()
    set(_mini_catch_script "${_mini_catch_script}${name}(${_args})\n" PARENT_SCOPE)
endfunction()

if(NOT DEFINED TEST_EXECUTABLE)
    message(FATAL_ERROR "TEST_EXECUTABLE is not set")
endif()

if(NOT DEFINED TEST_WORKING_DIR)
    set(TEST_WORKING_DIR "")
endif()

if(NOT DEFINED TEST_PREFIX)
    set(TEST_PREFIX "")
endif()

if(NOT DEFINED TEST_SUFFIX)
    set(TEST_SUFFIX "")
endif()

if(NOT DEFINED TEST_DISCOVERY_EXTRA_ARGS)
    set(TEST_DISCOVERY_EXTRA_ARGS "")
endif()

if(NOT DEFINED TEST_EXTRA_ARGS)
    set(TEST_EXTRA_ARGS "")
endif()

if(NOT DEFINED CTEST_FILE)
    message(FATAL_ERROR "CTEST_FILE is not set")
endif()

separate_arguments(TEST_DISCOVERY_EXTRA_ARGS)
separate_arguments(TEST_EXTRA_ARGS)

execute_process(
    COMMAND "${TEST_EXECUTABLE}" --list-tests ${TEST_DISCOVERY_EXTRA_ARGS}
    WORKING_DIRECTORY "${TEST_WORKING_DIR}"
    RESULT_VARIABLE _res
    OUTPUT_VARIABLE _out
    ERROR_VARIABLE _err
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(NOT _res EQUAL 0)
    message(FATAL_ERROR
        "mini_catch discovery failed\n"
        "executable: ${TEST_EXECUTABLE}\n"
        "exit code: ${_res}\n"
        "stdout:\n${_out}\n"
        "stderr:\n${_err}\n")
endif()

string(REPLACE "\r\n" "\n" _out "${_out}")
string(REPLACE "\r" "\n" _out "${_out}")
string(REPLACE "\n" ";" _tests "${_out}")

set(_mini_catch_script "")
set(_registered_tests "")

foreach(_test_name IN LISTS _tests)
    if(_test_name STREQUAL "")
        continue()
    endif()

    set(_ctest_name "${TEST_PREFIX}${_test_name}${TEST_SUFFIX}")

    _mini_catch_add_command(
        add_test
        "${_ctest_name}"
        "${TEST_EXECUTABLE}"
        "--run-test=${_test_name}"
        ${TEST_EXTRA_ARGS}
    )

    if(NOT TEST_WORKING_DIR STREQUAL "")
        _mini_catch_add_command(
            set_tests_properties
            "${_ctest_name}"
            PROPERTIES
            WORKING_DIRECTORY
            "${TEST_WORKING_DIR}"
        )
    endif()

    list(APPEND _registered_tests "${_ctest_name}")
endforeach()

if(DEFINED TEST_LIST AND NOT TEST_LIST STREQUAL "")
    _mini_catch_add_command(set "${TEST_LIST}" ${_registered_tests})
endif()

file(WRITE "${CTEST_FILE}" "${_mini_catch_script}")
