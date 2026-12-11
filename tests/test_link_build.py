#!/usr/bin/env python3
"""Pure link-stage regressions with synthetic ELF inputs, no game fixtures.

These tests validate normalization and image accounting independently of GNU ld.
The actual linker is exercised separately by the link-stage integration run.
"""
import importlib.util
import contextlib
import io
import json
from pathlib import Path
import re
import struct
import sys
import tempfile
import unittest
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf
from mips_reloc import section_name, symbol_table

spec = importlib.util.spec_from_file_location('dw2_link_build', ROOT / 'tools/link_build.py')
link_build = importlib.util.module_from_spec(spec)
sys.modules[spec.name] = link_build
spec.loader.exec_module(link_build)

FLAGS = 0x20924001
TEXT_ADDRESS = 0x200000
TEXT = struct.pack('<8I', 0x03e00008, 0, 0x03e00008, 0, 0, 0, 0, 0)
DATA = bytes.fromhex('0102030405060708090a0b0c0d0e0f10')


def synthetic_reference(path):
    """Create a complete small ELF32 executable from invented instructions/data."""
    strings = b'\0first\0second\0global\0'
    symbols = bytes(16) + b''.join((
        struct.pack('<IIIBBH', 1, TEXT_ADDRESS, 8, 0x12, 0, 1),
        struct.pack('<IIIBBH', 7, TEXT_ADDRESS + 8, 8, 0x12, 0, 1),
        struct.pack('<IIIBBH', 14, 0x300000, len(DATA), 0x11, 0, 2),
    ))
    descriptions = [
        ('', 0, 0, 0, b'', 0, 0, 0, 0),
        ('.text', 1, 6, TEXT_ADDRESS, TEXT, 0, 0, 4, 0),
        ('.data', 1, 3, 0x300000, DATA, 0, 0, 4, 0),
        ('.bss', 8, 3, 0x302000, bytes(16), 0, 0, 4, 0),
        ('.reginfo', 0x70000006, 0, 0, bytes(20) + struct.pack('<I', 0x3c1c70), 0, 0, 4, 0),
        ('.strtab', 3, 0, 0, strings, 0, 0, 1, 0),
        ('.symtab', 2, 0, 0, symbols, 5, 1, 4, 16),
        ('.shstrtab', 3, 0, 0, b'', 0, 0, 1, 0),
    ]
    names = bytearray(b'\0')
    name_offsets = {'': 0}
    for name, *_ in descriptions[1:]:
        name_offsets[name] = len(names)
        names.extend(name.encode('ascii') + b'\0')
    descriptions[-1] = ('.shstrtab', 3, 0, 0, bytes(names), 0, 0, 1, 0)
    raw = bytearray(0x100)
    sections = []
    for name, kind, flags, address, data, link, info, alignment, stride in descriptions:
        if not kind:
            sections.append((0,) * 10)
            continue
        while len(raw) % max(alignment, 1):
            raw.append(0)
        offset = len(raw)
        if kind != 8:
            raw.extend(data)
        sections.append((name_offsets[name], kind, flags, address, offset,
                         len(data), link, info, alignment, stride))
    while len(raw) % 4:
        raw.append(0)
    shoff = len(raw)
    for section in sections:
        raw.extend(struct.pack('<10I', *section))
    ident = b'\x7fELF\x01\x01\x01' + bytes(9)
    struct.pack_into('<16sHHIIIIIHHHHHH', raw, 0, ident, 2, 8, 1,
                     TEXT_ADDRESS, 0, shoff, FLAGS, 52, 0, 0, 40, len(sections), 7)
    path.write_bytes(raw)
    return Elf(path)


def section(elf, name):
    return next((i, item) for i, item in enumerate(elf.sections)
                if section_name(elf, i) == name)


def detail(offset, kind, address=0x300008, addend=0):
    return {'offset': hex(offset), 'type': kind, 'symbol': 'synthetic_global',
            'binding': 'global_name', 'symbol_address': hex(address),
            'addend': addend, 'resolved': hex(address + addend)}


class LinkBuildTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory(prefix='dw2-link-tests-')
        self.root = Path(self.directory.name)
        self.original = self.root / 'reference.elf'
        self.ref = synthetic_reference(self.original)
        self.original_bytes = self.original.read_bytes()

    def tearDown(self):
        # All image functions must leave the input file intact, including errors.
        self.assertEqual(self.original.read_bytes(), self.original_bytes)
        self.directory.cleanup()

    def fragment(self, code, rows):
        path = self.root / 'fragment.o'
        path.write_bytes(link_build.make_fragment(code, rows, TEXT_ADDRESS, FLAGS))
        return Elf(path)

    def test_fragment_preserves_unrelocated_code_and_function_symbol(self):
        elf = self.fragment(TEXT[:8], [])
        self.assertEqual(elf.typ, 1)
        function = elf.symbol('dw2_addr_00200000')
        self.assertEqual(function['data'], TEXT[:8])
        self.assertEqual(function['value'], 0)
        self.assertEqual(function['size'], 8)

    def test_fragment_preserves_opcode_bits_and_explicit_addends(self):
        words = [0x3c020031, 0x8c42fff0, 0x0c080100, 0x8f828f98, 0x12345678]
        rows = [detail(0, 'R_MIPS_HI16', addend=-16),
                detail(4, 'R_MIPS_LO16', addend=-16),
                detail(8, 'R_MIPS_26', 0x200400, 4),
                detail(12, 'R_MIPS_GPREL16', addend=8),
                detail(16, 'R_MIPS_32', addend=-4)]
        elf = self.fragment(struct.pack('<5I', *words), rows)
        index, _ = section(elf, '.text')
        self.assertEqual(struct.unpack('<5I', elf.section_bytes(index)),
                         (0x3c020000, 0x8c420000, 0x0c000000, 0x8f820000, 0))
        rela_index, rela = section(elf, '.rela.text')
        self.assertEqual(rela[1], 4)
        self.assertEqual(rela[7], index)
        self.assertEqual(rela[9], 12)
        records = list(struct.iter_unpack('<IIi', elf.section_bytes(rela_index)))
        self.assertEqual([row[0] for row in records], [0, 4, 8, 12, 16])
        self.assertEqual([row[1] & 255 for row in records], [5, 6, 4, 7, 2])
        self.assertEqual([row[2] for row in records], [-16, -16, 4, 8, -4])
        symbols = symbol_table(elf, rela[6])
        for (_, encoded, _), expected in zip(records, rows):
            symbol = symbols[encoded >> 8]
            self.assertEqual(symbol['name'], 'dw2_addr_%08x' % int(expected['symbol_address'], 16))
            self.assertEqual(symbol['section'], 0)

    def test_legacy_literal_is_lowered_to_gprel_with_zero_fragment_gp(self):
        elf = self.fragment(struct.pack('<I', 0xc7824004),
                            [detail(0, 'R_MIPS_LITERAL', addend=4)])
        index, _ = section(elf, '.rela.text')
        _, info, addend = struct.unpack('<IIi', elf.section_bytes(index))
        self.assertEqual((info & 255, addend), (7, 4))
        index, _ = section(elf, '.reginfo')
        self.assertEqual(struct.unpack_from('<I', elf.section_bytes(index), 20)[0], 0)

    def test_generated_symbol_table_has_correct_local_global_boundary(self):
        elf = self.fragment(struct.pack('<I', 0x0c000000), [detail(0, 'R_MIPS_26', 0x200400)])
        index, symtab = section(elf, '.symtab')
        symbols = symbol_table(elf, index)
        local = [symbol['bind'] == 0 for symbol in symbols]
        first_global = next((i for i, is_local in enumerate(local) if not is_local), len(local))
        self.assertEqual(symtab[7], first_global)
        self.assertFalse(any(local[first_global:]))

    def test_fragment_rejects_unsupported_overlapping_and_bad_offsets(self):
        invalid = [
            [detail(0, 'R_MIPS_UNKNOWN')],
            [detail(0, 'R_MIPS_32'), detail(0, 'R_MIPS_32')],
            [detail(2, 'R_MIPS_32')],
            [detail(8, 'R_MIPS_32')],
            [detail(-4, 'R_MIPS_32')],
            [detail(0, 'R_MIPS_32', addend=2**31)],
            [detail(0, 'R_MIPS_32', addend=-2**31-1)],
        ]
        for rows in invalid:
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                link_build.make_fragment(TEXT[:8], rows, TEXT_ADDRESS, FLAGS)

    def test_reference_lookup_accepts_allocated_data_but_exec_mode_rejects_it(self):
        offset = link_build.reference_file_offset(self.ref, 0x300000, len(DATA))
        self.assertEqual(self.ref.data[offset:offset + len(DATA)], DATA)
        with self.assertRaises(ValueError):
            link_build.reference_file_offset(self.ref, 0x300000, 4, executable=True)

    def test_reference_lookup_rejects_nobits_and_cross_section_extents(self):
        for address, size in [(0x302000, 4), (TEXT_ADDRESS + len(TEXT) - 4, 8),
                              (0, 4), (TEXT_ADDRESS, 0), (TEXT_ADDRESS, -4)]:
            with self.subTest(address=address, size=size), self.assertRaises(ValueError):
                link_build.reference_file_offset(self.ref, address, size, executable=True)

    def spans(self):
        return [{'address': TEXT_ADDRESS + 8, 'size': 8, 'data': TEXT[8:16], 'symbol': 'second'},
                {'address': TEXT_ADDRESS, 'size': 8, 'data': TEXT[:8], 'symbol': 'first'}]

    def test_spans_sort_without_losing_untouched_image_bytes(self):
        spans = link_build.validate_spans(self.ref, self.spans())
        self.assertEqual([item['address'] for item in spans], [TEXT_ADDRESS, TEXT_ADDRESS + 8])
        rebuilt = link_build.rebuild_image(self.ref, self.spans())
        self.assertEqual(rebuilt, self.original_bytes)
        self.assertEqual(len(rebuilt), len(self.original_bytes))
        # Exactly 16 input bytes are covered; all headers/data/tables remain retained.
        self.assertEqual(sum(item['size'] for item in spans), 16)
        self.assertEqual(len(rebuilt) - sum(item['size'] for item in spans), len(self.original_bytes) - 16)

    def test_spans_reject_duplicate_overlap_wrong_bytes_and_wrong_size(self):
        good = self.spans()[1]
        cases = [[good, dict(good)],
                 [good, dict(good, address=TEXT_ADDRESS + 4)],
                 [dict(good, data=bytes(8))],
                 [dict(good, size=12)],
                 [dict(good, size=0, data=b'')],
                 [dict(good, address=0x300000, data=DATA[:8])]]
        for spans in cases:
            with self.subTest(spans=spans), self.assertRaises(ValueError):
                link_build.rebuild_image(self.ref, spans)

    def test_link_script_places_selected_functions_without_absolute_shadowing(self):
        fragments = [{'address': TEXT_ADDRESS, 'size': 8, 'path': 'fragments/a.o',
                      'references': [TEXT_ADDRESS + 8, 0x300000]},
                     {'address': TEXT_ADDRESS + 8, 'size': 8, 'path': 'fragments/b.o',
                      'references': [0x300000]}]
        text = link_build.link_script(fragments, 0x3c1c70, TEXT_ADDRESS)
        lower = text.lower()
        self.assertIn('.text_00200000', lower)
        self.assertIn('.text_00200008', lower)
        self.assertIn('fragments/a.o', text)
        self.assertIn('fragments/b.o', text)
        self.assertRegex(lower, r'_gp\s*=\s*0x0*3c1c70')
        self.assertRegex(lower, r'dw2_addr_00300000\s*=\s*0x0*300000')
        self.assertNotRegex(lower, r'dw2_addr_00200008\s*=')

    def test_failed_link_writes_failure_report_without_success_artifact(self):
        output = self.root / 'failed-build'
        with mock.patch.object(link_build, 'run', side_effect=ValueError('synthetic linker failure')):
            with contextlib.redirect_stdout(io.StringIO()):
                code = link_build.main(['--out', str(output)])
        self.assertEqual(code, 1)
        report = json.loads((output / 'report.json').read_text(encoding='utf-8'))
        self.assertEqual(report['status'], 'failed')
        self.assertFalse(report['executable_matches'])
        self.assertFalse(report['full_source_decompilation'])
        self.assertIn('synthetic linker failure', report['error'])
        self.assertFalse((output / 'SLPM_620.05').exists())

    def test_output_guards_preserve_existing_results_and_source_directories(self):
        existing = self.root / 'existing'
        existing.mkdir()
        receipt = existing / 'report.json'
        receipt.write_text('{"status":"verified"}\n', encoding='utf-8')
        before = receipt.read_bytes()
        blocked = [existing, self.root / 'src/new-output', self.root / 'inputs/new-output']
        with mock.patch.object(link_build, 'ROOT', self.root):
            for destination in blocked:
                with self.subTest(destination=destination), contextlib.redirect_stderr(io.StringIO()):
                    with self.assertRaises(SystemExit) as error:
                        link_build.main(['--out', str(destination)])
                    self.assertEqual(error.exception.code, 2)
        self.assertEqual(receipt.read_bytes(), before)
        self.assertFalse((self.root / 'src').exists())
        self.assertFalse((self.root / 'inputs').exists())

    def test_selection_accepts_only_current_exact_claim_with_matching_tier(self):
        for tier in ('exact', 'exact-macro', 'exact-asm'):
            with self.subTest(tier=tier):
                row = dict(address=hex(TEXT_ADDRESS), symbol='first', state=tier)
                unit = dict(claim='exact', tier=tier)
                link_build.validate_selection_row(row, unit, set())

    def test_selection_rejects_exclusion_downgrade_and_stale_tier(self):
        row = dict(address=hex(TEXT_ADDRESS), symbol='first', state='exact')
        cases = [(dict(claim='exact', tier='exact'), {TEXT_ADDRESS}, 'currently excluded'),
                 (dict(claim='nonmatching', tier='exact'), set(), 'no longer claimed exact'),
                 (dict(claim='todo', tier='exact'), set(), 'no longer claimed exact'),
                 (dict(claim='exact', tier='exact-macro'), set(), 'tier differs from ledger'),
                 (dict(claim='exact', tier='exact-asm'), set(), 'tier differs from ledger')]
        for unit, excluded, error in cases:
            with self.subTest(unit=unit, excluded=excluded), self.assertRaisesRegex(ValueError, error):
                link_build.validate_selection_row(row, unit, excluded)

    def test_inline_copies_follow_selected_namesakes_only(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'config').mkdir()
            copies = [dict(address='0x300000', name='first', namesake=hex(TEXT_ADDRESS)),
                      dict(address='0x300010', name='other', namesake='0x200100')]
            (root / 'config/inline_copies.json').write_text(json.dumps(dict(copies=copies)))
            selected = [dict(address=hex(TEXT_ADDRESS), symbol='first')]
            with mock.patch.object(link_build, 'ROOT', root):
                found = link_build.load_copies(selected)
                self.assertEqual(list(found), [TEXT_ADDRESS])
                self.assertEqual([entry['address'] for entry in found[TEXT_ADDRESS]], ['0x300000'])
                with self.assertRaisesRegex(ValueError, 'namesake is'):
                    link_build.load_copies([dict(address=hex(TEXT_ADDRESS), symbol='renamed')])
            with mock.patch.object(link_build, 'ROOT', root / 'missing'):
                self.assertEqual(link_build.load_copies(selected), {})

    def test_region_copy_override_binds_a_section_one_way(self):
        base = {'sections': {'.rodata': {'section': '.rodata', 'offset': '0x10'}},
                'section_ranges': {'.rodata': {'start': '0x0', 'end': '0x10', 'address': '0x300000'}}}
        override = {'sections': {'.rodata': {'section': '.rodata', 'offset': '0x20'}}}
        self.assertIn('.rodata', link_build.merged_bindings(base, override)['section_ranges'])
        merged = link_build.merged_bindings(base, override, one_way=True)
        self.assertEqual(merged['sections']['.rodata']['offset'], '0x20')
        self.assertNotIn('.rodata', merged['section_ranges'])
        self.assertIn('.rodata', base['section_ranges'])

    def test_region_rows_are_keyed_like_verify_all(self):
        self.assertEqual(link_build.region_key(dict(address='0x2cd710', jp_address='0x2c9078')), 0x2c9078)
        self.assertEqual(link_build.region_key(dict(address='0x29e578', jp_address='')), (1 << 32) | 0x29e578)

    def test_copy_bindings_override_per_key_without_changing_unit_bindings(self):
        base = {'sections': {'.rodata': {'section': '.rodata', 'offset': '0x10'}}, 'symbols': {'a': 'b'}}
        merged = link_build.merged_bindings(base, {'sections': {'.rodata': {'section': '.rodata', 'offset': '0x20'}}})
        self.assertEqual(merged['sections']['.rodata']['offset'], '0x20')
        self.assertEqual(merged['symbols'], {'a': 'b'})
        self.assertEqual(base['sections']['.rodata']['offset'], '0x10')
        self.assertEqual(link_build.merged_bindings(None, None), {})


if __name__ == '__main__':
    unittest.main()
