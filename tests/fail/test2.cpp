
#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(bundle2);

TINYTEST_TEST(bundle2, require_fail)
{
    TINYTEST_REQUIRE(false);
}

TINYTEST_TEST(bundle2, caught_exception)
{
    TINYTEST_REQUIRE_THROW(char const*, throw "catch me");
}

TINYTEST_TEST(bundle2, uncaught_exception_require)
{
    TINYTEST_REQUIRE_THROW(int, throw "catch me");
}

TINYTEST_TEST(bundle2, uncaught_exception_throw)
{
    TINYTEST_REQUIRE_THROW(int, throw "catch me");
}
