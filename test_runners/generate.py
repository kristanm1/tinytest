from config import config
from testcase import TestCase, Platform, BuildType

def generate(platform, buildType):

    for testname in config['name']:
        tc = TestCase(testname, platform, buildType)

        for testcase in config['testcases']:
            tc.generate(testcase)

        print()


if __name__ == '__main__':
    generate(Platform.Windows, BuildType.Debug)
    generate(Platform.Windows, BuildType.Release)
