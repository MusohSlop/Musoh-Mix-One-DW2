#!/usr/bin/env python3
"""Regression for function-identical switch tables and owned literals/strings.

Uses private, compiler-generated slot D objects and the unchanged input ELF.
No game data is written into this test or committed as a fixture.
"""
import argparse
import json
from pathlib import Path
import struct
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf, compare
from mips_reloc import section_name

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--slot', type=Path, default=ROOT.parent / 'dw2-worktrees/slot-D')
parser.add_argument('--original', type=Path, default=ROOT / 'inputs/extracted/SLPM_620.05')
args = parser.parse_args()
results = []


def run(number, expected, mutation=None, error=None):
    path = args.slot / ('build/slot_D%d.990721.o' % number)
    obj = Elf(path)
    name, = obj.function_names()
    bindings = json.loads((args.slot / ('bindings/slot_D%d.json' % number)).read_text())
    label = 'D%d' % number
    with tempfile.TemporaryDirectory(prefix='dw2-owned-data-') as temporary:
        if mutation:
            label += ':' + mutation.__name__
            data = bytearray(obj.data)
            mutation(obj, data)
            path = Path(temporary) / 'candidate.o'
            path.write_bytes(data)
            assert Elf(path).symbol(name)['data'] == obj.symbol(name)['data'], 'negative must preserve function text'
        try:
            code, result = compare(args.original, path, name, None, relocate=True, bindings=bindings)
        except ValueError as exc:
            code, result = 2, {'status': 'INVALID', 'error': str(exc)}
        assert code == expected, (label, code, result)
        if error:
            assert error in result.get('error', ''), (label, result)
        if expected == 0:
            assert result['owned_data'] and all(x['status'] == 'MATCH' for x in result['owned_data'])
        results.append({'test': label, 'passed': True, 'result': result})


def data_section(obj, name):
    return next(s for i, s in enumerate(obj.sections) if section_name(obj, i) == name)


def corrupt_string(obj, data):
    data[data_section(obj, '.rodata')[4]] ^= 1


def corrupt_literal(obj, data):
    data[data_section(obj, '.lit4')[4]] ^= 1


def wrong_jump_target(obj, data):
    pos = data_section(obj, '.rodata')[4]
    struct.pack_into('<I', data, pos, struct.unpack_from('<I', data, pos)[0] + 4)


def outside_function(obj, data):
    struct.pack_into('<I', data, data_section(obj, '.rodata')[4], 0x100000)


def data_rel(obj):
    return next(s for s in obj.sections if s[1] == 9 and section_name(obj, s[7]) == '.rodata')


def unsupported_data_relocation(obj, data):
    pos = data_rel(obj)[4] + 4
    struct.pack_into('<I', data, pos, (struct.unpack_from('<I', data, pos)[0] & ~255) | 5)


def duplicate_data_relocation(obj, data):
    struct.pack_into('<I', data, data_rel(obj)[4] + 8, 0)


def misaligned_data_relocation(obj, data):
    struct.pack_into('<I', data, data_rel(obj)[4], 1)


for number in (40, 48, 49, 51, 52, 53, 58):
    run(number, 0)
run(50, 1)
run(48, 1, corrupt_string)
run(40, 2, corrupt_literal, 'LITERAL bytes differ')
run(51, 1, wrong_jump_target)
run(51, 2, outside_function, 'outside selected function')
run(51, 2, unsupported_data_relocation, 'unsupported owned-data relocation')
run(51, 2, duplicate_data_relocation, 'overlapping owned-data relocations')
run(51, 2, misaligned_data_relocation, 'unaligned/out-of-bounds owned-data relocation')
output = ROOT / 'artifacts/checker_validation/owned_data_checks.json'
output.parent.mkdir(parents=True, exist_ok=True)
output.write_text(json.dumps({'passed': len(results), 'tests': results}, indent=2) + '\n')
print(json.dumps({'passed': len(results), 'D50': 'MISMATCH', 'D51': 'MATCH'}))
