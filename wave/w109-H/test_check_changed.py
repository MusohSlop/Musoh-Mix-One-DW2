#!/usr/bin/env python3
"""Run the incremental wrapper's existing gate tests in temporary Git repositories.

    python3 wave/w109-H/test_check_changed.py

These test selection/refusal and include dependency rules only. They do not run
the game compiler/checker, fabricate MATCH results, or update canonical progress.
"""
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

PROJECT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT / 'tools'))
SPEC = importlib.util.spec_from_file_location('check_changed', PROJECT / 'tools/check_changed.py')
changed = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(changed)


class GateTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='dw2-incremental-gates-')
        self.root = Path(self.temp.name)
        self.previous_root = changed.ROOT
        changed.ROOT = self.root
        self.git('init')
        self.git('config', 'user.name', 'Incremental gate test')
        self.git('config', 'user.email', 'gate-test@example.invalid')
        (self.root / 'src').mkdir()
        (self.root / 'include').mkdir()
        self.write('src/unit.c', 'int unit(void) { return 1; }\n')
        self.sidecar('0x200000')

    def tearDown(self):
        changed.ROOT = self.previous_root
        self.temp.cleanup()

    def git(self, *args):
        return subprocess.check_output(
            ['git', '-C', str(self.root), *args], text=True,
            stderr=subprocess.DEVNULL).strip()

    def write(self, name, text):
        (self.root / name).write_text(text)

    def sidecar(self, address):
        self.write('src/unit.unit.json', json.dumps(dict(
            functions=[address], check=['--relocate'], state='nonmatching')))

    def commit(self, message):
        self.git('add', '-f', '.')
        self.git('commit', '-m', message)
        return self.git('rev-parse', 'HEAD')

    def tracked(self):
        return set(changed.git('ls-files', '-z').split('\0'))

    def test_changed_input_gate(self):
        self.write('include/shared.h', '/* baseline */\n')
        baseline = self.commit('Baseline')
        self.assertEqual(changed.select(baseline)[2], set())

        self.write('include/shared.h', '/* changed */\n')
        with self.assertRaisesRegex(changed.FullVerification, 'dirty'):
            changed.select(baseline)
        new_baseline = self.commit('Header change')
        with self.assertRaisesRegex(changed.FullVerification, 'shared header/include changed'):
            changed.select(baseline)

        self.write('src/untracked.c', 'int surprise;\n')
        with self.assertRaisesRegex(changed.FullVerification, 'untracked'):
            changed.select(new_baseline)
        (self.root / 'src/untracked.c').unlink()

        self.write('src/unit.c', 'int unit(void) { return 2; }\n')
        self.commit('Source change')
        self.assertEqual(changed.select(new_baseline)[2], {'src/unit.unit.json'})

        self.sidecar('0x200004')
        self.commit('Ownership change')
        with self.assertRaisesRegex(changed.FullVerification, 'ownership changed'):
            changed.select(new_baseline)

    def test_include_dependency_gate(self):
        self.write('src/unit.c', '#include "shared.h"\nint unit(void) { return 1; }\n')
        self.write('include/shared.h', '#include "nested.h"\n')
        self.write('include/nested.h', '/* nested */\n')
        self.write('.gitignore', 'src/*.h\ninclude/ignored*.h\nsrc/*.unit.json\nsrc/*.c\n')
        baseline = self.commit('Baseline with nested includes')
        tracked = self.tracked()
        source = self.root / 'src/unit.c'
        changed.validate_includes(source, tracked, set())

        self.write('src/shared.h', '/* ignored source-local shadow */\n')
        with self.assertRaisesRegex(changed.FullVerification, 'untracked'):
            changed.select(baseline)
        with self.assertRaisesRegex(changed.FullVerification, 'untracked'):
            changed.validate_includes(source, tracked, set())
        (self.root / 'src/shared.h').unlink()

        self.write('include/shared.h', '#include "ignorednested.h"\n')
        self.write('include/ignorednested.h', '/* ignored nested include */\n')
        # Exercise recursion directly: the dirty-header gate cannot conceal it.
        with self.assertRaisesRegex(changed.FullVerification, 'untracked'):
            changed.validate_includes(source, tracked, set())
        self.write('include/shared.h', '#include "nested.h"\n')
        (self.root / 'include/ignorednested.h').unlink()

        for name in ('ignored.c', 'ignored.unit.json'):
            with self.subTest(ignored_input=name):
                self.write('src/' + name, 'ignored input')
                with self.assertRaisesRegex(changed.FullVerification, 'untracked'):
                    changed.select(baseline)
                (self.root / 'src' / name).unlink()

        (self.root / 'build').mkdir()
        self.write('build/ignored.h', '/* unrelated ignored build artifact */\n')
        with (self.root / '.git/info/exclude').open('a') as exclude:
            exclude.write('\nbuild/\n')
        self.assertEqual(changed.select(baseline)[2], set())

        self.write('include/nested.h', '#include "shared.h"\n')
        changed.validate_includes(source, tracked, set())


if __name__ == '__main__':
    unittest.main()
