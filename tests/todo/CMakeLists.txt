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
        "${CMAKE_CURRENT_SOURCE_DIR}/../../test_runners/test.py"
        --exepath "$<TARGET_FILE:testtodo>"
        --expected "${CMAKE_CURRENT_SOURCE_DIR}/../../test_runners"
        --config $<CONFIG>
        --testname todo)
