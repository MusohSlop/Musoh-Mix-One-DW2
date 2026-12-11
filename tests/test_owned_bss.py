#!/usr/bin/env python3
"""Synthetic ELF regressions for zero-initialized owned storage; no game data."""
from pathlib import Path
import struct
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf, compare


def fixture(path, reference=False, storage_type=8, storage_size=16,
            storage_flags=3, storage_address=0x2000, storage_bytes=None,
            storage_relocation=None, overlap=False):
    """Write a tiny MIPS ELF with one function referencing its owned section."""
    names = ['.text', '.storage' if reference else '.bss', '.rel.text',
             '.symtab', '.strtab', '.shstrtab', '.rel.storage']
    if overlap:
        names.append('.overlap')
    shstrings = b'\0' + b''.join(name.encode() + b'\0' for name in names)
    strings = b'\0fixture_fn\0'
    text = struct.pack('<IIII', 0x3c020000, 0x24420000, 0x03e00008, 0)
    if reference:
        text = struct.pack('<IIII', 0x3c020000 | (((storage_address + 0x8000) >> 16) & 0xffff),
                           0x24420000 | (storage_address & 0xffff), 0x03e00008, 0)
    symbols = (bytes(16) + struct.pack('<IIIBBH', 1, 0x1000 if reference else 0,
                                     16, 0x12, 0, 1) +
               struct.pack('<IIIBBH', 0, storage_address if reference else 0,
                           0, 3, 0, 2))
    text_relocations = b'' if reference else struct.pack('<IIII', 0, 2 << 8 | 5,
                                                       4, 2 << 8 | 6)
    storage_relocations = (b'' if storage_relocation is None else
                           struct.pack('<II', 0, 2 << 8 | storage_relocation))
    if storage_bytes is None:
        storage_bytes = bytes(storage_size) if storage_type == 1 else b''
    # name, type, flags, address, data, memory size, link, info, alignment, stride
    specs = [('.text', 1, 6, 0x1000 if reference else 0, text, 16, 0, 0, 4, 0),
             (names[1], storage_type, storage_flags,
              storage_address if reference else 0, storage_bytes, storage_size, 0, 0, 4, 0),
             ('.rel.text', 9, 0, 0, text_relocations, len(text_relocations), 4, 1, 4, 8),
             ('.symtab', 2, 0, 0, symbols, len(symbols), 5, 1, 4, 16),
             ('.strtab', 3, 0, 0, strings, len(strings), 0, 0, 1, 0),
             ('.shstrtab', 3, 0, 0, shstrings, len(shstrings), 0, 0, 1, 0),
             ('.rel.storage', 9, 0, 0, storage_relocations,
              len(storage_relocations), 4, 2, 4, 8)]
    if overlap:
        specs.append(('.overlap', 8, 3, storage_address, b'', storage_size, 0, 0, 4, 0))
    image = bytearray(52)
    sections = [bytes(40)]
    for name, kind, flags, address, data, size, link, info, alignment, stride in specs:
        image.extend(bytes((-len(image)) % alignment))
        offset = len(image)
        if kind != 8:
            image.extend(data)
        sections.append(struct.pack('<IIIIIIIIII', shstrings.index(name.encode() + b'\0'),
                                    kind, flags, address, offset, size, link, info,
                                    alignment, stride))
    image.extend(bytes((-len(image)) % 4))
    shoff = len(image)
    image.extend(b''.join(sections))
    image[:16] = b'\x7fELF\x01\x01\x01' + bytes(9)
    struct.pack_into('<HHIIIIIHHHHHH', image, 16, 2 if reference else 1, 8, 1,
                     0, 0, shoff, 0x00920000, 52, 0, 0, 40, len(sections), 6)
    path.write_bytes(image)


class OwnedBssTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory(prefix='owned-bss-')
        self.addCleanup(self.directory.cleanup)
        self.ref = Path(self.directory.name) / 'reference.elf'
        self.obj = Path(self.directory.name) / 'candidate.o'
        self.bindings = {'sections': {'.bss': {'section': '.storage'}}}
        fixture(self.ref, reference=True)
        fixture(self.obj)

    def check(self):
        return compare(self.ref, self.obj, 'fixture_fn', None, relocate=True,
                       bindings=self.bindings)

    def test_nobits_matches_nobits(self):
        code, result = self.check()
        self.assertEqual(code, 0)
        self.assertEqual(result['owned_data'][0]['size'], 16)
        self.assertEqual(result['owned_data'][0]['status'], 'MATCH')
        with self.assertRaisesRegex(ValueError, 'NOBITS section has no comparison bytes'):
            Elf(self.obj).section_bytes(2)

    def test_nobits_matches_zero_progbits(self):
        fixture(self.ref, reference=True, storage_type=1)
        self.assertEqual(self.check()[0], 0)

    def test_progbits_matches_reference_nobits(self):
        fixture(self.obj, storage_type=1)
        self.assertEqual(self.check()[0], 0)

    def test_nonzero_reference_progbits_mismatches(self):
        fixture(self.ref, reference=True, storage_type=1,
                storage_bytes=bytes(7) + b'\x01' + bytes(8))
        code, result = self.check()
        self.assertEqual(code, 1)
        self.assertEqual(result['owned_data'][0]['first_difference_offset'], '0x7')

    def test_nonzero_candidate_progbits_mismatches_reference_nobits(self):
        fixture(self.obj, storage_type=1, storage_bytes=b'\x01' + bytes(15))
        self.assertEqual(self.check()[0], 1)

    def test_out_of_bounds_mapping_rejected_before_zero_allocation(self):
        fixture(self.obj, storage_size=0xffff0000)
        with self.assertRaisesRegex(ValueError, 'outside unique original data section'):
            self.check()

    def test_u32_end_overflow_rejected(self):
        fixture(self.ref, reference=True, storage_address=0xfffffff0)
        fixture(self.obj, storage_size=32)
        with self.assertRaisesRegex(ValueError, 'owned-data end overflows'):
            self.check()

    def test_nonallocated_or_executable_reference_rejected(self):
        for flags in (0, 6):
            with self.subTest(flags=flags):
                fixture(self.ref, reference=True, storage_flags=flags)
                with self.assertRaises(ValueError):
                    self.check()

    def test_ambiguous_reference_range_rejected(self):
        fixture(self.ref, reference=True, overlap=True)
        with self.assertRaisesRegex(ValueError, 'outside unique original data section'):
            self.check()

    def test_nobits_relocations_rejected(self):
        for kind in (2, 5):
            with self.subTest(kind=kind):
                fixture(self.obj, storage_relocation=kind)
                with self.assertRaisesRegex(ValueError, 'unsupported owned-data relocation in NOBITS'):
                    self.check()

    def test_none_relocation_allowed_in_nobits(self):
        fixture(self.obj, storage_relocation=0)
        self.assertEqual(self.check()[0], 0)


if __name__ == '__main__':
    unittest.main()
