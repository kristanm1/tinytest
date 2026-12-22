add_executable(testfail)

target_link_libraries(testfail
    PRIVATE
        tinytestlib)

target_sources(testfail
    PRIVATE
        test.cpp
        main.cpp)
