#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(not_complete);

TINYTEST_TEST(not_complete, pass)
{
    TINYTEST_REQUIRE(true);
}

TINYTEST_TEST(not_complete, empty)
{

}
