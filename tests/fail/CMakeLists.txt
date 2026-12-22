add_executable(testfail)

target_link_libraries(testfail
    PRIVATE
        tinytestlib)

target_sources(testfail
    PRIVATE
        test.cpp
        main.cpp)

add_test(
    NAME testfail
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../test_runners/test.py"
        --exepath "$<TARGET_FILE:testfail>"
        --expected "${CMAKE_CURRENT_SOURCE_DIR}/../../test_runners"
        --config $<CONFIG>
        --testname fail)
