#ifndef TINYTEST_CONFIGS_HPP
#define TINYTEST_CONFIGS_HPP

#define TINYTEST_BIT(n) (1U << (n))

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
