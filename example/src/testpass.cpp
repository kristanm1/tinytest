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

struct division_by_zero{};
float divide(int x, int y)
{
    if (y == 0)
        throw division_by_zero{};
    
    return x / y;
}

TINYTEST_TEST(math, division_by_zero)
{
    TINYTEST_REQUIRE_THROW(divide(1, 0), division_by_zero);
}
