#!/usr/bin/env python3
"""Independent GNU ld checks for normalized recovered-function fragments.

Uses invented MIPS instructions, symbols and ELF reference bytes only. Run on
the restored Linux build guest: python3 tests/test_link_build_gnu.py -v
Windows and machines without the pinned linker skip these integration tests.
"""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import link_build
from check import Elf

RUNNER = ROOT / 'tools/mips-binutils/run.py'
LINKER = ROOT / 'tools/mips-binutils/runtime/usr/bin/mipsel-linux-gnu-ld'
AVAILABLE = sys.platform.startswith('linux') and LINKER.is_file()
FLAGS = 0x20924001
BASE, HELPER, GP = 0x200000, 0x200100, 0x3c1c70
GLOBAL, SMALL, LITERAL = 0x408000, 0x3bf000, 0x3c1800
HELPER_CODE = struct.pack('<II', 0x03e00008, 0x24020007)  # return 7


def records():
    # A is the checker's already-normalized addend. The code below deliberately
    # retains the input fields a legacy assembler would have biased by GP0=0x4000.
    return [
        dict(offset='0x0', type='R_MIPS_HI16', symbol_address=hex(GLOBAL), addend=4),
        dict(offset='0x4', type='R_MIPS_LO16', symbol_address=hex(GLOBAL), addend=4),
        dict(offset='0x8', type='R_MIPS_GPREL16', symbol_address=hex(SMALL), addend=12),
        dict(offset='0xc', type='R_MIPS_GPREL16', symbol_address=hex(SMALL + 8), addend=-8),
        dict(offset='0x10', type='R_MIPS_LITERAL', symbol_address=hex(LITERAL), addend=4),
        dict(offset='0x14', type='R_MIPS_26', symbol_address=hex(HELPER), addend=0),
        dict(offset='0x24', type='R_MIPS_32', symbol_address=hex(GLOBAL), addend=16),
    ]


INPUT_CODE = struct.pack('<10I',
    0x3c020000, 0x24420004, 0x8f83c00c, 0x8f84bff8, 0xc780c004,
    0x0c000000, 0, 0x03e00008, 0, 16)


def expected_code():
    # Independent instruction encoding, with no use of make_fragment or checker
    # relocation output. HI carry is required because the low half has bit15 set.
    address = GLOBAL + 4
    hi = ((address + 0x8000) >> 16) & 0xffff
    lo = address & 0xffff
    first_gp = (SMALL + 12 - GP) & 0xffff
    second_gp = (SMALL + 8 - 8 - GP) & 0xffff
    literal_gp = (LITERAL + 4 - GP) & 0xffff
    call = 0x0c000000 | ((HELPER >> 2) & 0x03ffffff)
    return struct.pack('<10I', 0x3c020000 | hi, 0x24420000 | lo,
                       0x8f830000 | first_gp, 0x8f840000 | second_gp,
                       0xc7800000 | literal_gp, call, 0, 0x03e00008, 0,
                       GLOBAL + 16)


def synthetic_reference(path):
    text = expected_code() + bytes(HELPER - BASE - len(INPUT_CODE)) + HELPER_CODE
    strings = b'\0main\0helper\0'
    symbols = (bytes(16)
        + struct.pack('<IIIBBH', 1, BASE, len(INPUT_CODE), 0x12, 0, 1)
        + struct.pack('<IIIBBH', 6, HELPER, len(HELPER_CODE), 0x12, 0, 1))
    names = b'\0.text\0.strtab\0.symtab\0.shstrtab\0'
    specs = [(0, 0, 0, 0, b'', 0, 0, 0, 0),
             (1, 1, 6, BASE, text, 0, 0, 4, 0),
             (7, 3, 0, 0, strings, 0, 0, 1, 0),
             (15, 2, 0, 0, symbols, 2, 1, 4, 16),
             (23, 3, 0, 0, names, 0, 0, 1, 0)]
    image = bytearray(0x100)
    sections = []
    for no, kind, flags, address, data, link, info, alignment, stride in specs:
        if not kind:
            sections.append((0,) * 10)
            continue
        image.extend(bytes((-len(image)) % alignment))
        offset = len(image)
        image.extend(data)
        sections.append((no, kind, flags, address, offset, len(data), link, info, alignment, stride))
    image.extend(bytes((-len(image)) % 4))
    section_offset = len(image)
    for section in sections:
        image.extend(struct.pack('<10I', *section))
    struct.pack_into('<16sHHIIIIIHHHHHH', image, 0,
                     b'\x7fELF\x01\x01\x01' + bytes(9), 2, 8, 1,
                     BASE, 0, section_offset, FLAGS, 52, 0, 0, 40, len(sections), 4)
    path.write_bytes(image)
    return Elf(path)


@unittest.skipUnless(AVAILABLE, 'requires Linux and the restored pinned MIPS GNU linker')
class GnuLinkIntegrationTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory(prefix='dw2-gnu-link-')
        self.root = Path(self.directory.name)
        self.original = self.root / 'reference.elf'
        self.reference = synthetic_reference(self.original)
        self.original_bytes = self.original.read_bytes()

    def tearDown(self):
        self.assertEqual(self.original.read_bytes(), self.original_bytes)
        self.directory.cleanup()

    def link(self, rows, missing_reference=None, success=True):
        (self.root / 'main.o').write_bytes(link_build.make_fragment(INPUT_CODE, rows, BASE, FLAGS))
        (self.root / 'helper.o').write_bytes(link_build.make_fragment(HELPER_CODE, [], HELPER, FLAGS))
        references = sorted({int(row['symbol_address'], 0) for row in rows})
        if missing_reference is not None:
            references.remove(missing_reference)
        fragments = [dict(address=BASE, size=len(INPUT_CODE), path='main.o', references=references),
                     dict(address=HELPER, size=len(HELPER_CODE), path='helper.o', references=[])]
        script = link_build.link_script(fragments, GP, BASE)
        (self.root / 'link.ld').write_text(script, encoding='utf-8')
        command = [sys.executable, str(RUNNER), 'ld', '-EL', '--no-undefined', '--fatal-warnings',
                   '-T', 'link.ld', '-Map', 'link.map', '-o', 'linked.elf']
        result = subprocess.run(command, cwd=self.root, capture_output=True, text=True)
        if success:
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            return Elf(self.root / 'linked.elf')
        self.assertNotEqual(result.returncode, 0, 'GNU ld unexpectedly accepted invalid linkage')
        return result

    def spans(self, linked):
        return [dict(address=address, size=size, symbol=name,
                     data=linked.symbol(link_build.address_name(address), address)['data'])
                for address, size, name in ((BASE, len(INPUT_CODE), 'main'), (HELPER, len(HELPER_CODE), 'helper'))]

    def test_real_gnu_linker_matches_independent_instruction_encoding(self):
        linked = self.link(records())
        main = linked.symbol(link_build.address_name(BASE), BASE)
        helper = linked.symbol(link_build.address_name(HELPER), HELPER)
        self.assertEqual(main['size'], len(INPUT_CODE))
        self.assertEqual(main['data'], expected_code())
        self.assertEqual(helper['data'], HELPER_CODE)
        self.assertEqual(link_build.rebuild_image(self.reference, self.spans(linked)), self.original_bytes)

    def test_changed_addend_links_but_final_byte_comparison_rejects_it(self):
        rows = records()
        rows[2]['addend'] += 4  # legal GP offset, wrong program
        linked = self.link(rows)
        self.assertNotEqual(linked.symbol(link_build.address_name(BASE), BASE)['data'], expected_code())
        with self.assertRaisesRegex(ValueError, 'linked bytes differ'):
            link_build.rebuild_image(self.reference, self.spans(linked))

    def test_real_gnu_linker_rejects_unresolved_external_symbol(self):
        result = self.link(records(), missing_reference=GLOBAL, success=False)
        self.assertIn('undefined reference', result.stdout + result.stderr)

    def test_real_gnu_linker_rejects_gp_relative_overflow(self):
        rows = records()
        rows[2]['addend'] = 0x10000
        result = self.link(rows, success=False)
        self.assertIn('relocation truncated to fit', result.stdout + result.stderr)


if __name__ == '__main__':
    unittest.main()
