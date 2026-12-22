add_executable(testfail)

target_link_libraries(testfail
    PRIVATE
        tinytestlib)

target_sources(testfail
    PRIVATE
        test1.cpp
        test2.cpp
        main.cpp)

add_test(
    NAME testfail
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/${TINYTEST_CI_TEST_RUNNER}"
        --exepath "$<TARGET_FILE:testfail>"
        --config $<CONFIG>
        --testname fail)
