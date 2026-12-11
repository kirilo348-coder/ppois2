cmake_minimum_required(VERSION 3.16)
project(OceanariumLab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
option(OCEANARIUM_ENABLE_COVERAGE "Enable GCC/Clang code coverage" OFF)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

enable_testing()
add_executable(oceanarium_cli src/main.cpp)
target_include_directories(oceanarium_cli PRIVATE include)

add_executable(oceanarium_tests tests/oceanarium_tests.cpp)
target_include_directories(oceanarium_tests PRIVATE include)

if(MSVC)
    target_compile_options(oceanarium_cli PRIVATE /utf-8)
    target_compile_options(oceanarium_tests PRIVATE /utf-8)
endif()

if(OCEANARIUM_ENABLE_COVERAGE)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        message(FATAL_ERROR "Coverage is supported with GCC or Clang")
    endif()
    foreach(target oceanarium_cli oceanarium_tests)
        target_compile_options(${target} PRIVATE --coverage -O0 -g)
        target_link_options(${target} PRIVATE --coverage)
    endforeach()
endif()

add_test(NAME oceanarium_tests COMMAND oceanarium_tests)
add_test(
    NAME oceanarium_cli_scenario
    COMMAND ${CMAKE_COMMAND}
        -DPROGRAM=$<TARGET_FILE:oceanarium_cli>
        -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_scenario.txt
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_cli_scenario.cmake
)
