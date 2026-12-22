
config = {
    'build-folder': 'build',
    'expected-folder': 'expected',
    'name': [ 'pass', 'fail', 'todo', 'todofail' ],

    'testcases': [
        {
            'name': 'help',
            'args': ['--help'],
        },
        {
            'name': 'unknown-arg',
            'args': ['--unknown'],
        },
        {
            'name': 'default',
            'args': [],
        },
        {
            'name': 'show-pass',
            'args': ['--show-passed'],
        },
    ],
}
