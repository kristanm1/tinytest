cmake_minimum_required(VERSION 3.23)

option(TINYTEST_BUILD_EXAMPLES "Build tinytest examples" ON)

project(tinytest)

add_subdirectory(tinytest)

if(TINYTEST_BUILD_EXAMPLES)
    add_subdirectory(example)
endif()
