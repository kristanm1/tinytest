#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(exceptions);

TINYTEST_TEST(exceptions, empty)
{
}

TINYTEST_TEST(exceptions, fail)
{
    TINYTEST_REQUIRE(false);
}

TINYTEST_TEST(exceptions, unexpected_exception)
{
    TINYTEST_REQUIRE([]()-> bool { throw "error"; }());
}
