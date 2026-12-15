add_executable(testexample)

target_link_libraries(testexample
    PRIVATE
        tinytest)

target_sources(testexample
    PRIVATE
        src/test1.cpp
        src/test2.cpp
        src/test3.cpp
        src/main.cpp)
