add_executable(testtodo)

target_link_libraries(testtodo
    PRIVATE
        tinytestlib)

target_sources(testtodo
    PRIVATE
        test.cpp
        main.cpp)
