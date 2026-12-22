add_executable(testtodo)

target_link_libraries(testtodo
    PRIVATE
        tinytestlib)

target_sources(testtodo
    PRIVATE
        test.cpp
        main.cpp)

add_test(
    NAME testtodo
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/${TINYTEST_CI_TEST_RUNNER}"
        --exepath "$<TARGET_FILE:testtodo>"
        --config $<CONFIG>
        --testname todo)
