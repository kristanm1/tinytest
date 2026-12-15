# TinyTest

TinyTest is a small C++ testing framework built around test bundles and test cases.
Tests are registered automatically through static objects.

## Features

- Group tests into **bundles**.
- Define bundle with `TINYTEST_BUNDLE`.
- Define individual tests with `TINYTEST_TEST`.
- Register bundles and test cases through static initialization.
- Use plain function pointers for test execution.
- Report individual test results as `[PASS]` or `[FAIL]`.
- Return a process exit code from the test runner. 

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Writing tests

Include `tinytest/bundle.hpp` in a test source file. Declare a bundle, then define
tests belonging to that bundle:

```cpp
#include "tinytest/bundle.hpp"

TINYTEST_BUNDLE(Math);

TINYTEST_TEST(Math, Addition)
{
    return 2 + 3 == 5;
}

TINYTEST_TEST(Math, Multiplication)
{
    return 2 * 3 == 6;
}
```

Each test body returns a `bool`:

## Running the tests

In your program's `main()` function, include `tinytest/tinytest.hpp` and return
`TINYTEST_EXECUTE`:

```cpp
#include "tinytest/tinytest.hpp"

int main()
{
    return TINYTEST_EXECUTE;
}
```

TinyTest executes the registered bundles and prints a result for each executed test,
followed by a result for its bundle. A successful run returns `EXIT_SUCCESS`; a failed run
currently returns `EXIT_FAILURE`.
