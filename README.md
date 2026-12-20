# TinyTest

TinyTest is a small C++ testing framework built around test bundles and test cases.
Tests are registered automatically through static objects.

## Features

- Group tests into **bundles**.
- Define bundle with `TINYTEST_BUNDLE`.
- Define individual tests with `TINYTEST_TEST`.
- Bundles and test cases are automatically registered.
- Report individual test results as `[PASS]`, `[FAIL]` or empty `[----]`.
- Test required conditions with `TINYTEST_REQUIRE` and `TINYTEST_REQUIRE_THROW`.
- By default, only failed/empty tests are displayed. To display all executed tests, use `TINYTEST_SHOW_PASSED`.
- Return a process exit code from the test runner. 

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Writing tests

Include `tinytest/bundle.hpp` in a test source file. Declare a bundle, then define
tests belonging to that bundle. Each test returns a `bool`.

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
```cpp
#include "tinytest/tinytest.hpp"

int main()
{
    // TINYTEST_SHOW_PASSED
    
    return TINYTEST_EXECUTE;
}
```

TinyTest executes the registered bundles and prints a result for each executed test,
followed by a result for its bundle. A successful run returns `EXIT_SUCCESS` and a failed run returns `EXIT_FAILURE`.
