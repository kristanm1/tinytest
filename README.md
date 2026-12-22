# TinyTest

![CI](https://github.com/kristanm1/tinytest/actions/workflows/ci.yml/badge.svg)
![License](https://img.shields.io/github/license/kristanm1/tinytest)
![CMake](https://img.shields.io/badge/CMake-supported-brightgreen)


TinyTest is a small C++ testing framework built around test bundles and test cases.
Tests are registered automatically through static objects.

## Features

- Group tests into **bundles**.
- Define bundle with `TINYTEST_BUNDLE`.
- Define individual tests with `TINYTEST_TEST`.
- Report individual test results as `[PASS]`, `[FAIL]` or `[TODO]` (for tests without assertions).
- Check conditions with `TINYTEST_REQUIRE` and `TINYTEST_REQUIRE_THROW`.
- Hide passed test results by default to reduce output noise. Use `TINYTEST_SHOW_PASSED` to display all test results.
- Display bundle summaries and source filenames for bundles that did not pass. Use `TINYTEST_SHOW_ABSOLUTE_PATH` to display absolute source file paths.
- Return a process exit code from the test runner. 

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Writing tests

Include `tinytest/bundle.hpp` in a test source file. Declare a bundle, then define
tests belonging to that bundle. Use `TINYTEST_REQUIRE` to check conditions and `TINYTEST_REQUIRE_THROW` to verify that an expression throws the expected exception.

```cpp
#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(Math);

TINYTEST_TEST(Math, Addition)
{
    TINYTEST_REQUIRE(2 + 3 == 5);
}

TINYTEST_TEST(Math, Multiplication)
{
    TINYTEST_REQUIRE(2 * 3 == 6);
}
```

## Running the tests

Include `tinytest/tinytest.hpp` in the source file containing `main()`.

```cpp
#include "tinytest/tinytest.hpp"

int main()
{
    // TINYTEST_SHOW_PASSED;
    // TINYTEST_SHOW_ABSOLUTE_PATH;
    
    return TINYTEST_EXECUTE(argc, argv);
}
```

TinyTest executes all registered bundles and their test cases, printing a result for each test case followed by a summary for its bundle.

The test runner returns `EXIT_SUCCESS` if all tests pass, or `EXIT_FAILURE` if any test fails.
