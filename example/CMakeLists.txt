add_executable(testexample)

target_link_libraries(testexample
    PRIVATE
        tinytest)

target_sources(testexample
    PRIVATE
        src/test.cpp
        src/exceptions.cpp
        src/main.cpp)
