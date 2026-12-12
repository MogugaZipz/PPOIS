cmake_minimum_required(VERSION 3.20)
project(lab3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE LAB3_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

add_library(lab3_core STATIC ${LAB3_SOURCES})

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

if(ENABLE_COVERAGE)
    target_compile_options(lab3_core PUBLIC --coverage -O0 -g)
    target_link_options(lab3_core PUBLIC --coverage)
endif()

target_include_directories(lab3_core PUBLIC include)

add_executable(lab3_app
    app/ConsoleMenu.cpp
    app/main.cpp
)
target_include_directories(lab3_app PRIVATE app)
target_link_libraries(lab3_app PRIVATE lab3_core)

include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(lab3_tests
    tests/value_test.cpp
    tests/menu_test.cpp
    tests/restaurants_test.cpp
    tests/people_test.cpp
    tests/order_test.cpp
    tests/payment_test.cpp
    tests/delivery_test.cpp
    tests/service_test.cpp
    tests/registry_test.cpp
    tests/error_test.cpp
)
target_link_libraries(lab3_tests PRIVATE lab3_core GTest::gtest_main)
gtest_discover_tests(lab3_tests)
