cmake_minimum_required(VERSION 3.30)

project(macro
    VERSION 0.1
    DESCRIPTION "Macro homework for ITMO C++ course"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


add_library(mini_catch
    src/assertion.cpp
    src/context.cpp
    src/registry.cpp
    src/reporter.cpp
    src/runner.cpp
)

target_include_directories(mini_catch PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)


add_executable(smoke
    tests/simple/smoke.cpp
)

include(CTest)
enable_testing()
include(cmake/mini_catch_discover_tests.cmake)

target_link_libraries(smoke PRIVATE mini_catch)
mini_catch_discover_tests(smoke
    DISCOVERY_MODE PRE_TEST
)
