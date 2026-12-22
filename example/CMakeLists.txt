add_executable(example)

target_link_libraries(example
    PRIVATE
        tinytest)

target_sources(example
    PRIVATE
        math.cpp
        main.cpp)
