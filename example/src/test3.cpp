#include "tinytest/bundle.hpp"

#include "../include/math.hpp"

#include <cmath>

static constexpr float sc_eps = 1e-7;

TINYTEST_BUNDLE(test3);

TINYTEST_TEST(test3, add)
{
    return std::abs(exmpl::Math{}.add(2, 3) - 5) < sc_eps;
}

TINYTEST_TEST(test3, multiply)
{
    return std::abs(exmpl::Math{}.multiply(2, 3) - 6) < sc_eps;
}
