#ifndef TINYTEST_OPTIONS_HPP
#define TINYTEST_OPTIONS_HPP

namespace tinytest
{

    struct TestCase;

    struct Callbacks
    {
        using processFile_t = char const*(*)(char const* file);
        using displayTest_t = void(*)(TestCase const* test);

        enum class ProcessFile
        {
            FileName,
            FullPath,
        };

        enum class DisplayTest
        {
            FailAndEmpty,
            All,
        };

        static processFile_t getCallback(ProcessFile file);
        static displayTest_t getCallback(DisplayTest test);
    };

}

#endif
