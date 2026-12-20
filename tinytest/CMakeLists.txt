add_library(tinytest STATIC)

target_sources(tinytest
    PRIVATE
        src/bundle.cpp
        src/tinytest.cpp
    
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            include
        FILES
            include/tinytest/bundle.hpp
            include/tinytest/options.hpp
            include/tinytest/tinytest.hpp)
