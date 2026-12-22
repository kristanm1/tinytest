#include "tinytest/tinytest.hpp"

int main(int argc, char *argv[])
{
    // Passed test results are hidden by default to reduce output noise.
    // Uncomment the next line to display results for all executed tests.
    // TINYTEST_SHOW_PASSED;

    // Show source filenames for failed and empty tests by default.
    // Uncomment the next line to display absolute source file paths.
    // TINYTEST_SHOW_ABSOLUTE_PATH;

    return TINYTEST_EXECUTE(argc, argv);
}