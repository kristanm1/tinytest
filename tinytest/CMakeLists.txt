add_library(tinytestlib STATIC)

target_compile_features(tinytestlib
    PUBLIC
        cxx_std_11)

target_sources(tinytestlib
    PRIVATE
        src/bundle.cpp
        src/options.cpp
        src/tinytest.cpp
    
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            include
        FILES
            include/tinytest/bundle.hpp
            include/tinytest/options.hpp
            include/tinytest/tinytest.hpp)
