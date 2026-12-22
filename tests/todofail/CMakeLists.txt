add_executable(testtodofail)

target_link_libraries(testtodofail
    PRIVATE
        tinytestlib)

target_sources(testtodofail
    PRIVATE
        test.cpp
        main.cpp)

add_test(
    NAME testtodofail
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/${TINYTEST_CI_TEST_RUNNER}"
        --exepath "$<TARGET_FILE:testtodofail>"
        --config $<CONFIG>
        --testname todofail)
