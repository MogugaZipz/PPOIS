cmake_minimum_required(VERSION 3.10)
project(Lab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/src)

add_library(polyclinic STATIC
    src/core/date.cpp
    src/core/time_interval.cpp
    src/core/address.cpp
    src/core/contact_info.cpp
    src/core/person.cpp
)
target_compile_options(polyclinic PRIVATE -Wall -Wextra)

enable_testing()
add_executable(unit_tests
    tests/test_main.cpp
    tests/test_core.cpp
)
target_include_directories(unit_tests PRIVATE tests)
target_link_libraries(unit_tests polyclinic)
add_test(NAME unit_tests COMMAND unit_tests)
