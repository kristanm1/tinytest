add_executable(testpass)

target_link_libraries(testpass
    PRIVATE
        tinytestlib)

target_sources(testpass
    PRIVATE
        test.cpp
        main.cpp)
