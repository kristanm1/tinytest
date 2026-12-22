
#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(bundle);

TINYTEST_TEST(bundle, require_fail)
{
    TINYTEST_REQUIRE(false);
}

TINYTEST_TEST(bundle, caught_exception)
{
    TINYTEST_REQUIRE_THROW(throw "catch me", char const*);
}

TINYTEST_TEST(bundle, uncaught_exception_require)
{
    TINYTEST_REQUIRE_THROW(throw "catch me", int);
}

TINYTEST_TEST(bundle, uncaught_exception_throw)
{
    TINYTEST_REQUIRE_THROW(throw "catch me", int);
}
