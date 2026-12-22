add_executable(example)

target_link_libraries(example
    PRIVATE
        tinytestlib)

target_sources(example
    PRIVATE
        math.cpp
        main.cpp)
