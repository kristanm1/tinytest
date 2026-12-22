cmake_minimum_required(VERSION 3.23)

option(TINYTEST_BUILD_EXAMPLES "Build tinytest examples" ON)
option(TINYTEST_BUILD_TESTS "Build tinytest tests" OFF)

project(tinytest)

include(CTest)

add_subdirectory(tinytest)

if(TINYTEST_BUILD_EXAMPLES)
    add_subdirectory(example)
endif()

if(TINYTEST_BUILD_TESTS)
    add_subdirectory(tests)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)

    add_test(
        NAME testpass
        COMMAND
            "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/test_runners/test.py"
            "${CMAKE_CURRENT_SOURCE_DIR}"
    )

endif()
