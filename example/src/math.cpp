#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(math);

TINYTEST_TEST(math, add)
{
    TINYTEST_REQUIRE(2 + 3 == 5);
}

TINYTEST_TEST(math, multiply)
{
    TINYTEST_REQUIRE(2 * 3 == 6);
}
