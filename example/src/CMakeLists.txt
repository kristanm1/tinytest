add_executable(example)

target_link_libraries(example
    PRIVATE
        tinytestlib)

target_sources(example
    PRIVATE
        testpass.cpp
        testtodo.cpp
        testfail.cpp
        main.cpp)
