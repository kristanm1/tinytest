from config import config
from testcase import TestCase, Platform

def generate(platform, buildType):

    for testname in config['name']:
        tc = TestCase(testname, platform)

        for testcase in config['testcases']:
            tc.generate(testcase, buildType)

        print()


if __name__ == '__main__':
    generate(Platform.Windows, 'Debug')
