from config import config
from testcase import TestCase, Platform

def generate(platform, buildType):

    for testname in config['name']:
        tc = TestCase(testname, platform)

        for testcase in config['testcases']:
            tc.generate(testcase, buildType)

        print()


if __name__ == '__main__':
    # cmake -S . -B build -DTINYTEST_BUILD_TESTS=ON
    # cmake --build build --config Debug
    # ctest --test-dir build -C Debug --output-on-failure

    generate(Platform.Windows, 'Debug')
