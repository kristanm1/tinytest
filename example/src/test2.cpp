#include "tinytest/bundle.hpp"

#include "../include/math.hpp"

#include <cmath>

static constexpr float sc_eps = 1e-7;

TINYTEST_BUNDLE(test2);

TINYTEST_TEST(test2, add)
{
    return std::abs(exmpl::Math{}.add(2, 3) - 4) < sc_eps;
}

TINYTEST_TEST(test2, multiply)
{
    return std::abs(exmpl::Math{}.multiply(2, 3) - 6) < sc_eps;
}
