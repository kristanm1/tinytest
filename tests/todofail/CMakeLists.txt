add_executable(testtodofail)

target_link_libraries(testtodofail
    PRIVATE
        tinytestlib)

target_sources(testtodofail
    PRIVATE
        test.cpp
        main.cpp)
