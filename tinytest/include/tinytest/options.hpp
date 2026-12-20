#ifndef TINYTEST_CONFIGS_HPP
#define TINYTEST_CONFIGS_HPP

namespace tinytest
{

    struct Options
    {
        enum class Bool
        {
            ShowPass,
        };

        bool showPassedTest = false;
    };

}

#endif
