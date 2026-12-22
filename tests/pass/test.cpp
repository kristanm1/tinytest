#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(bundle);

TINYTEST_TEST(bundle, require_pass)
{
    TINYTEST_REQUIRE(true);
}

TINYTEST_TEST(bundle, catch_exception)
{
    TINYTEST_REQUIRE_THROW(throw 8, int);
}

