from config import config
from testcase import TestCase, Platform


def test(platform, buildType):
    passed = 0
    failed = 0
    for testname in config['name']:
        tc = TestCase(testname, platform)

        for testcase in config['testcases']:
            if tc.test(testcase, None, buildType):
                passed += 1
            else:
                print('[FAIL]', testname, testcase['name'])
                failed += 1

    print(f'Total PASSED: {passed} and FAILED: {failed} tests')


if __name__ == '__main__':
    test(Platform.Windows, "Debug")
