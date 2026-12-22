add_executable(testpass)

target_link_libraries(testpass
    PRIVATE
        tinytestlib)

target_sources(testpass
    PRIVATE
        test1.cpp
        test2.cpp
        main.cpp)

add_test(
    NAME testpass
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/${TINYTEST_CI_TEST_RUNNER}"
        --exepath "$<TARGET_FILE:testpass>"
        --config $<CONFIG>
        --testname pass)
