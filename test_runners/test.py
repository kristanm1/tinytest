
import argparse
import sys

from config import config
from testcase import TestCase, Platform, platformStr

# executable = sys.argv[1]

# cmake -S . -B build -DTINYTEST_BUILD_TESTS=ON
# cmake --build build --config Debug
# ctest --test-dir build -C Debug --output-on-failure

# test.py --platform win32 --config Debug

def testAll(platform, buildType):
    passed = 0
    failed = 0
    for testname in config['name']:
        tc = TestCase(testname, platform)

        for testcase in config['testcases']:
            if tc.test(testcase, None, '.', buildType):
                passed += 1
            else:
                print('[FAIL]', testname, testcase['name'])
                failed += 1

    print(f'Total PASSED: {passed} and FAILED: {failed} tests')


def test(executable, testname, expectedPath, buildType):
    tc = TestCase(testname, None)

    passed = 0
    failed = 0
    for testcase in config['testcases']:
        if tc.test(testcase, executable, expectedPath, buildType):
            passed += 1
        else:
            print('[FAIL]', testname, testcase['name'])
            failed += 1

    print(f'Total PASSED: {passed} and FAILED: {failed} tests')

if __name__ == '__main__':

    parser = argparse.ArgumentParser()

    parser.add_argument('--config')

    parser.add_argument('--platform', choices=[v for _, v in platformStr.items()])

    parser.add_argument('--exepath');
    parser.add_argument('--testname')
    parser.add_argument('--expected')

    args = parser.parse_args()

    strPlatform = {v: k for k, v in platformStr.items()}

    if not args.exepath:
        print(f'Test all on platform: {args.platform} build type: {args.config}')
        testAll(strPlatform[args.platform], args.config)
    else:
        print(f'Test exepath: {args.exepath} build type: {args.config}')
        test(args.exepath, args.testname, args.expected, args.config)
