add_executable(testpass)

target_link_libraries(testpass
    PRIVATE
        tinytestlib)

target_sources(testpass
    PRIVATE
        test.cpp
        main.cpp)

add_test(
    NAME testpass
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../test_runners/test.py"
        --exepath "$<TARGET_FILE:testpass>"
        --expected "${CMAKE_CURRENT_SOURCE_DIR}/../../test_runners"
        --config $<CONFIG>
        --testname pass)
