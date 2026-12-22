
import argparse
import sys

from config import config
from testcase import TestCase, Platform, platformStr, BuildType, buildTypeStr

# executable = sys.argv[1]

# cmake -S . -B build -DTINYTEST_BUILD_TESTS=ON
# cmake --build build
# ctest --test-dir build -C Debug --output-on-failure

# test.py --platform win32 --config Debug

def testAll(platform, buildType):
    passed = 0
    failed = 0
    for testname in config['name']:
        tc = TestCase(testname, platform, buildType)

        for testcase in config['testcases']:
            if tc.test(testcase):
                passed += 1
            else:
                print('[FAIL]', testname, testcase['name'])
                failed += 1

    print(f'Total PASSED: {passed} and FAILED: {failed} tests')


if __name__ == '__main__':

    parser = argparse.ArgumentParser()

    parser.add_argument('--platform', choices=[v for _, v in platformStr.items()])
    parser.add_argument('--config', choices=[v for _, v in buildTypeStr.items()])

    args = parser.parse_args()

    strPlatform = {v: k for k, v in platformStr.items()}
    strBuildType = {v: k for k, v in buildTypeStr.items()}

    print(f'Test on platform: {args.platform} build type: {args.config}')
    testAll(strPlatform[args.platform], strBuildType[args.config])
