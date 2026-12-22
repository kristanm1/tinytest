#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(bundle);

TINYTEST_TEST(bundle, todo)
{
}

TINYTEST_TEST(bundle, fail)
{
    TINYTEST_REQUIRE(false);
}
