#include "tinytest/bundle.hpp"

#include "../include/math.hpp"

#include <cmath>

static constexpr float sc_eps = 1e-7;

TINYTEST_BUNDLE(test1);

TINYTEST_TEST(test1, add)
{
    return std::abs(exmpl::Math{}.add(2, 3) - 5) < sc_eps;
}

TINYTEST_TEST(test1, multiply)
{
    return std::abs(exmpl::Math{}.multiply(2, 3) - 5) < sc_eps;
}
