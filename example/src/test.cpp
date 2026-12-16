#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(math);

TINYTEST_TEST(math, add)
{
    return 2 + 3 == 5;
}

TINYTEST_TEST(math, multiply)
{
    return 2 * 3 == 6;
}
