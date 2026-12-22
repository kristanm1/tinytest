
#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(bundle1);

TINYTEST_TEST(bundle1, require_fail)
{
    TINYTEST_REQUIRE(false);
}

TINYTEST_TEST(bundle1, caught_exception)
{
    TINYTEST_REQUIRE_THROW(char const*, throw "catch me");
}

TINYTEST_TEST(bundle1, uncaught_exception_require)
{
    TINYTEST_REQUIRE_THROW(int, throw "catch me");
}

TINYTEST_TEST(bundle1, uncaught_exception_throw)
{
    TINYTEST_REQUIRE_THROW(char const*, throw "catch me");

    throw 1;
}

TINYTEST_TEST(bundle1, escape)
{
    TINYTEST_REQUIRE(true);

    throw 1;
}
