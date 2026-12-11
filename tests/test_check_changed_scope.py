"""tools/check_changed.py: a unit with checker options the wave check does not support (e.g. a migrated legacy unit
with "check": []) blocks only a change that selects it, not every gate."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import check_changed  # noqa: E402


class Scope(unittest.TestCase):
    current = {
        'src/a/A.unit.json': dict(source='src/a/A.c', functions=[1], bindings=None, unsupported=False),
        'src/b/B.unit.json': dict(source='src/b/B.c', functions=[2], bindings=None, unsupported=True),
    }

    def test_unselected_unsupported_unit_is_ignored(self):
        self.assertEqual(check_changed.affected_units(['src/a/A.c'], self.current), {'src/a/A.unit.json'})

    def test_selected_unsupported_unit_needs_full_verification(self):
        with self.assertRaises(check_changed.FullVerification):
            check_changed.affected_units(['src/b/B.c'], self.current)


if __name__ == '__main__':
    unittest.main()
