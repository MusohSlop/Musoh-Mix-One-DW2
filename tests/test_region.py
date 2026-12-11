#!/usr/bin/env python3
"""Region tooling regressions without game fixtures: the base-delta solver and include/region.h."""
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import region  # noqa: E402

GP = 0x3e9b70


def lui(rt, imm):
    return (15 << 26) | (rt << 16) | (imm & 0xffff)


def addiu(rt, rs, imm):
    return (9 << 26) | (rs << 21) | (rt << 16) | (imm & 0xffff)


def site(typ, T, word, region_word, P=0x200000):
    return (dict(typ=typ, T=T, word=word), region_word, P)


class Solve(unittest.TestCase):
    def test_hi_lo_pair_gives_one_delta(self):
        jp, us = 0x3a7110, 0x3cc210
        hi = lui(2, 0)
        lo = addiu(2, 2, 0)
        sites = [site(5, jp, hi, region.patch(hi, 5, us, 0, GP)), site(6, jp, lo, region.patch(lo, 6, us, 0, GP))]
        self.assertEqual(region.solve(sites, GP), us - jp)

    def test_disagreeing_sites_give_none(self):
        w = 0
        sites = [site(2, 0x3b0000, w, 0x3d0000), site(2, 0x3b0000, w, 0x3d0010)]
        self.assertIsNone(region.solve(sites, GP))

    def test_gprel_out_of_range_is_not_patchable(self):
        self.assertIsNone(region.patch(addiu(2, 28, 0), 7, GP + 0x9000, 0, GP))

    def test_jal_target_keeps_region(self):
        w = 3 << 26
        T = 0x2b6498
        sites = [site(4, T, w, region.patch(w, 4, T + 0x3bd8, 0x2b0000, GP), P=0x2b0000)]
        self.assertEqual(region.solve(sites, GP), 0x3bd8)

    def test_instruction_rule_needs_our_opcode_and_registers(self):
        self.assertTrue(region.same_instruction(5, lui(2, 0), lui(2, 0x3d)))
        self.assertFalse(region.same_instruction(5, lui(2, 0), lui(3, 0x3d)))      # other register
        self.assertFalse(region.same_instruction(6, addiu(2, 2, 0), lui(2, 0x3d)))  # other opcode
        self.assertFalse(region.same_instruction(2, 0, 0x3d0000))                   # a data word is no instruction
        self.assertFalse(region.same_instruction(5, lui(2, 0), None))               # past the region function

    def test_instruction_delta_needs_every_site(self):
        jp, us = 0x3b1860, 0x3d7f90
        hi, lo = lui(2, 0), addiu(2, 2, 0)
        pair = [site(5, jp, hi, region.patch(hi, 5, us, 0, GP)), site(6, jp, lo, region.patch(lo, 6, us, 0, GP))]
        self.assertEqual(region.instruction_delta(pair, GP), (us - jp, None))
        d, why = region.instruction_delta(pair + [None], GP)
        self.assertIsNone(d)
        self.assertIn('1 of 3', why)
        other = [site(5, jp + 0x10, hi, region.patch(hi, 5, us + 0x20000, 0, GP))]
        self.assertIsNone(region.instruction_delta(pair + other, GP)[0])

    def test_base_name_strips_static_number(self):
        self.assertEqual(region.base_name('abcd.444'), 'abcd')
        self.assertEqual(region.base_name('nLastWait'), 'nLastWait')


@unittest.skipUnless(shutil.which('cpp'), 'needs cpp')
class Header(unittest.TestCase):
    def value(self, *defines):
        with tempfile.TemporaryDirectory() as d:
            src = Path(d) / 't.c'
            src.write_text('#include "region.h"\n#if DW2_REGION >= DW2_REGION_US\nint us;\n#else\nint jp;\n#endif\n')
            r = subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I', str(ROOT / 'include'),
                                *['-D' + x for x in defines], str(src)], capture_output=True, text=True)
            return r.returncode, r.stdout.split()

    def test_default_is_japan(self):
        self.assertEqual(self.value(), (0, ['int', 'jp;']))

    def test_us_define(self):
        self.assertEqual(self.value('DW2_REGION=1'), (0, ['int', 'us;']))

    def test_unknown_region_fails(self):
        self.assertNotEqual(self.value('DW2_REGION=7')[0], 0)


if __name__ == '__main__':
    unittest.main()
