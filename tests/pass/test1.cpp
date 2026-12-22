#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(bundle1);

TINYTEST_TEST(bundle1, require_pass)
{
    TINYTEST_REQUIRE(true);
}

TINYTEST_TEST(bundle1, catch_exception)
{
    TINYTEST_REQUIRE_THROW(int, throw 0);
}

