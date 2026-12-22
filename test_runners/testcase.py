import subprocess
import json
from pathlib import Path
from enum import Enum

from config import config


class Platform(Enum):
    Windows = 0
    Linux = 1

platformStr = {
    Platform.Windows: 'win32',
    Platform.Linux: 'unix',
}

class BuildType(Enum):
    Debug = 0
    Release = 1

buildTypeStr = {
    BuildType.Debug: 'Debug',
    BuildType.Release: 'Release',
}

class TestCase:
    def __init__(self, name, platform, buildType):
        self.name = name
        self.platform = platform
        self.buildType = buildType

    def dirname(self):
        return f'{self.name}'

    def exedir(self):
        return f'../{config["build-folder"]}/tests/{self.name}/{buildTypeStr[self.buildType]}'

    def exename(self):
        ext = {
            Platform.Windows: '.exe',
            Platform.Linux: '',
        }
        return f'test{self.name}{ext[self.platform]}'

    def outdir(self):
        return f'{config['expected-folder']}/{buildTypeStr[self.buildType]}/{self.name}'

    def outfile(self, testcase):
        return f'{self.outdir()}/{testcase['name']}'

    def execute(self, testcase):
        exename = '/'.join([self.exedir(), self.exename()])
        result = subprocess.run([exename, *testcase['args']], capture_output=True, text=True)
        return {
            'returncode': result.returncode,
            'stdout': result.stdout.replace("\r", ""),
        }

    def generate(self, testcase):
        out = self.execute(testcase)

        outfile = self.outfile(testcase)
        Path(self.outdir()).mkdir(parents=True, exist_ok=True)

        with open(outfile, 'wb') as file:
            file.write(json.dumps(out).encode('utf-8'))
            print(f'dumped {outfile}', '\n')

    def load(self, testcase):
        with open(self.outfile(testcase), 'rb') as file:
            return json.loads(file.read())

    def test(self, testcase):
        expected = self.load(testcase)
        if not expected:
            return False

        return expected == self.execute(testcase)
        
            

