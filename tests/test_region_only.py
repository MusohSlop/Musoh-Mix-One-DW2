#!/usr/bin/env python3
"""Region-only units (sidecar "functions": [], "functions_<region>"): Japan never loads them, a region loads them
under keys no Japanese address can take, the gate's JP selection (tools/check_changed.py) ignores them, and gate
step 8 judges them by region address. No game fixtures."""
import json
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import verify_all  # noqa: E402
import check_changed  # noqa: E402

D = 'src/game_c/058_mobcon/'
PROFILE = ['--small-data', '8', '--compiler-version', '2.9-ee-990721', '--assembler-version', '2.10-ee-001003-1']
JP_UNIT = dict(compile=PROFILE, check=['--relocate'], bindings=None, functions=['0x29a600'], tier='exact', state='exact')
US_ONLY = dict(JP_UNIT, functions=[], functions_us=['0x29e578', '0x29e580'])
MIXED = dict(JP_UNIT, functions=['0x29a5e0'], functions_us=['0x29e588'])
K = verify_all.REGION_KEY


class LoadWave(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.t = Path(self.tmp.name)
        (self.t / D).mkdir(parents=True)
        for stem, side in dict(CheckMobjEventFlag=JP_UNIT, GetEventTable=US_ONLY, SetMobjEventFlag=MIXED).items():
            (self.t / D / (stem + '.c')).write_text('int x;\n')
            (self.t / D / (stem + '.unit.json')).write_text(json.dumps(side))

    def tearDown(self):
        self.tmp.cleanup()

    def units(self, *args):
        units, warnings = verify_all.load_wave(self.t, {}, *args)
        self.assertEqual(warnings, [])
        return {Path(u['source']).stem: u for u in units}

    def test_japan_leaves_region_only_units_out(self):
        skipped = []
        self.assertEqual(sorted(self.units(None, skipped)), ['CheckMobjEventFlag', 'SetMobjEventFlag'])
        self.assertEqual(sorted(skipped), [D + 'GetEventTable.c', D + 'GetEventTable.unit.json'])
        # two-argument callers (tools/link_build.py, tools/check_changed.py) get the Japanese set
        self.assertEqual(sorted(self.units()), ['CheckMobjEventFlag', 'SetMobjEventFlag'])

    def test_japanese_unit_dicts_are_unchanged(self):
        u = self.units()
        self.assertNotIn('region_functions', u['CheckMobjEventFlag'])
        self.assertEqual(u['SetMobjEventFlag']['functions'], [0x29a5e0])
        self.assertEqual(verify_all.claimed(u['SetMobjEventFlag'], None), [0x29a5e0])

    def test_region_loads_them(self):
        u = self.units('us')
        self.assertEqual(sorted(u), ['CheckMobjEventFlag', 'GetEventTable', 'SetMobjEventFlag'])
        self.assertEqual(u['GetEventTable']['functions'], [])
        self.assertEqual(u['GetEventTable']['region_functions'], {'us': [0x29e578, 0x29e580]})
        self.assertEqual(verify_all.claimed(u['GetEventTable'], 'us'), [K | 0x29e578, K | 0x29e580])
        self.assertEqual(verify_all.claimed(u['SetMobjEventFlag'], 'us'), [0x29a5e0, K | 0x29e588])
        self.assertEqual(verify_all.claimed(u['CheckMobjEventFlag'], 'us'), [0x29a600])

    def test_another_region_leaves_them_out(self):
        self.assertNotIn('GetEventTable', self.units('eu'))


class Keys(unittest.TestCase):
    def test_region_keys_never_meet_japanese_addresses(self):
        self.assertGreater(K | 0x29e578, 0xffffffff)
        self.assertEqual(verify_all.key_name(0x29a600), '0x29a600')
        self.assertTrue(verify_all.key_name(K | 0x29e578).endswith(':0x29e578'))
        self.assertEqual(verify_all.only_entry(K | 0x29e578, 'MATCH'),
                         dict(result='MATCH', region_address='0x29e578', region_only=True))
        self.assertEqual(verify_all.only_entry(0x29a600, 'MATCH'), dict(result='MATCH', region_address='0x29a600'))

    def test_region_only_means_no_japanese_functions(self):
        self.assertTrue(verify_all.region_only(US_ONLY))
        self.assertFalse(verify_all.region_only(MIXED))
        self.assertFalse(verify_all.region_only(JP_UNIT))
        self.assertFalse(verify_all.region_only(dict(JP_UNIT, functions=[])))


class JapaneseProofSelection(unittest.TestCase):
    """tools/check_changed.py, the gate's JP proof (step 7)."""
    def files(self, jp=JP_UNIT):
        f = {D + 'GetEventTable.bindings_us.json': '{}'}
        for stem, side in dict(CheckMobjEventFlag=jp,
                               GetEventTable=dict(US_ONLY, bindings_us=D + 'GetEventTable.bindings_us.json')).items():
            f[D + stem + '.c'] = 'int x;\n'
            f[D + stem + '.unit.json'] = json.dumps(side)
        return f

    def test_region_only_unit_owns_no_japanese_function(self):
        f = self.files()
        m = check_changed.metadata(set(f), f.__getitem__)
        side = m[D + 'GetEventTable.unit.json']
        self.assertTrue(side['region_only'])
        self.assertEqual(side['functions'], [])
        self.assertEqual(side['region_files'], [D + 'GetEventTable.bindings_us.json'])
        self.assertEqual(check_changed.ownership(m), {0x29a600: {D + 'CheckMobjEventFlag.unit.json'}})

    def test_its_paths_select_nothing(self):
        f = self.files()
        m = check_changed.metadata(set(f), f.__getitem__)
        us = [D + 'GetEventTable.c', D + 'GetEventTable.unit.json', D + 'GetEventTable.bindings_us.json']
        self.assertEqual(check_changed.affected_units(us, m), set())
        self.assertEqual(check_changed.affected_units(us + [D + 'CheckMobjEventFlag.c'], m),
                         {D + 'CheckMobjEventFlag.unit.json'})
        with self.assertRaises(check_changed.FullVerification):
            check_changed.affected_units([D + 'Other.c'], m)

    def test_an_empty_japanese_unit_still_needs_full_verification(self):
        f = self.files(jp=dict(JP_UNIT, functions=[]))
        with self.assertRaises(check_changed.FullVerification):
            check_changed.metadata(set(f), f.__getitem__)


class GateRegionStep(unittest.TestCase):
    """docs/wf/gate.py step 8 on a verify_all --only-source units.json."""
    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, str(ROOT / 'docs/wf'))
        import gate
        cls.gate = gate

    def setUp(self):
        rows = [dict(address='0x29d7f0', jp_address='0x29a600', symbol='CheckMobjEventFlag', state='exact'),
                dict(address='0x29e578', jp_address=None, symbol='GetEventTable', state='todo'),
                dict(address='0x29e580', jp_address=None, symbol='SetEventTable', state='todo')]
        self.b = dict(by_jp={'0x29a600': rows[0]}, by_addr={r['address']: r for r in rows}, owners={'0x29e580': 's4'})

    def judge(self, us='MATCH', jp='MATCH', claim='exact', error=None, at='0x29e578', sess='t1'):
        doc = dict(units=[
            dict(id='t1:a', sidecar='a.unit.json', claim='exact', tier='exact', error=None, region_only=False,
                 functions={'0x29a600': dict(result=jp, region_address='0x29d7f0')}),
            dict(id='t1:b', sidecar='b.unit.json', claim=claim, tier='exact', error=error, region_only=True,
                 functions={} if error else {'us:' + at: dict(result=us, region_address=at, region_only=True)})])
        errors, notes = [], []
        return self.gate.region_results('us', self.b, doc, sess, errors, notes), errors

    def test_region_exact_function_is_new(self):
        self.assertEqual(self.judge(), (['0x29e578'], []))

    def test_exact_claim_must_match(self):
        new, errors = self.judge(us='MISMATCH @0x4')
        self.assertEqual(new, [])
        self.assertEqual(len(errors), 1)

    def test_nonmatching_claim_may_differ(self):
        self.assertEqual(self.judge(us='MISMATCH @0x4', claim='nonmatching'), ([], []))

    def test_exact_unit_must_build(self):
        self.assertEqual(len(self.judge(error='compile failed')[1]), 1)
        self.assertEqual(self.judge(error='compile failed', claim='nonmatching')[1], [])

    def test_owner_rule(self):
        self.assertIn('owned by s4', self.judge(at='0x29e580')[1][0])
        self.assertEqual(self.judge(at='0x29e580', sess='s4'), (['0x29e580'], []))

    def test_a_row_with_a_japanese_address_is_refused(self):
        self.assertEqual(len(self.judge(at='0x29d7f0')[1]), 1)

    def test_japanese_backed_regression_still_blocks(self):
        new, errors = self.judge(jp='MISMATCH @0x8')
        self.assertIn('regression', errors[0])


if __name__ == '__main__':
    unittest.main()
