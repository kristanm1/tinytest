#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(exceptions);

TINYTEST_TEST(exceptions, no_require)
{
}

TINYTEST_TEST(exceptions, escaped_exception)
{
    TINYTEST_REQUIRE([]()-> bool { throw "error"; }());
}

TINYTEST_TEST(exceptions, require_throw)
{
    TINYTEST_REQUIRE_THROW([]()-> bool { throw 2; }(), int);
}
