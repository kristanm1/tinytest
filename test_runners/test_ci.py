import argparse
import sys
from config import config
from testcase import TestCase, platformStr


def test(executable, testname, buildType):
    tc = TestCase(testname, None)

    passed = 0
    failed = 0
    for testcase in config['testcases']:
        if tc.test(testcase, executable, buildType):
            passed += 1
        else:
            print('[FAIL]', testname, testcase['name'])
            failed += 1

    print(f'Total PASSED: {passed} and FAILED: {failed} tests')
    if failed > 0:
        sys.exit(1)
    

if __name__ == '__main__':
    # py test_ci.py --exepath ..\build\tests\pass\Debug\testpass.exe --config Debug --testname pass

    parser = argparse.ArgumentParser()

    parser.add_argument('--exepath');
    parser.add_argument('--config')
    parser.add_argument('--testname')

    args = parser.parse_args()
    test(args.exepath, args.testname, args.config)
