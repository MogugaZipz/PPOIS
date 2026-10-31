cmake_minimum_required(VERSION 3.10)
project(Lab1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR})

add_library(lab_core STATIC
    Cli/cli.cpp
    Rectangle/rectangle.cpp
    PostMachine/post_machine.cpp
)
target_compile_options(lab_core PRIVATE -Wall -Wextra)

add_executable(program main.cpp)
target_link_libraries(program lab_core)

enable_testing()
add_executable(unit_tests
    tests/test_main.cpp
    tests/test_rectangle.cpp
    tests/test_post_machine.cpp
    tests/test_cli.cpp
)
target_include_directories(unit_tests PRIVATE tests)
target_link_libraries(unit_tests lab_core)
add_test(NAME unit_tests COMMAND unit_tests)
