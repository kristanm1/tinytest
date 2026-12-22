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

class TestCase:
    def __init__(self, name, platform):
        self.name = name
        self.platform = platform

    def dirname(self):
        return f'{self.name}'

    def exedir(self, buildType):
        return f'../{config["build-folder"]}/tests/{self.name}/{buildType}'

    def exename(self):
        ext = {
            Platform.Windows: '.exe',
            Platform.Linux: '',
        }
        return f'test{self.name}{ext[self.platform]}'

    def outdir(self):
        return f'{config['expected-folder']}/{self.name}'

    def outfile(self, testcase, prefix='.'):
        return f'{prefix}/{self.outdir()}/{testcase['name']}'

    def execute(self, testcase, exepath):
        args = testcase['args']
        print(exepath)
        result = subprocess.run([exepath, *args], capture_output=True, text=True)
        return {
            'returncode': result.returncode,
            'stdout': result.stdout.replace("\r", ""),
        }

    def generate(self, testcase, buildType):
        out = self.execute(testcase, '/'.join([self.exedir(buildType), self.exename()]))

        outfile = self.outfile(testcase)
        Path(self.outdir()).mkdir(parents=True, exist_ok=True)

        with open(outfile, 'wb') as file:
            file.write(json.dumps(out).encode('utf-8'))
            print(f'dumped {outfile}', '\n')

    def load(self, testcase, prefix='.'):
        path = self.outfile(testcase, prefix)
        print(path)
        with open(path, 'rb') as file:
            return json.loads(file.read())

    def test(self, testcase, exepath, expectedPrefix, buildType):
        expected = self.load(testcase, expectedPrefix)
        if not expected:
            return False

        if not exepath:
            exepath = '/'.join([self.exedir(buildType), self.exename()])

        return expected == self.execute(testcase, exepath)
        
            

