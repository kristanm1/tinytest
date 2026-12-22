#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(bundle2);

TINYTEST_TEST(bundle2, require_pass)
{
    TINYTEST_REQUIRE(true);
}

TINYTEST_TEST(bundle2, catch_exception)
{
    TINYTEST_REQUIRE_THROW(int, throw 0);
}

