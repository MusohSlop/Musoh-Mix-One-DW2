#!/usr/bin/env python3
"""Explicit-addend (RELA) relocation against real GNU ld, plus negatives.

Modern GNU as (-march=r5900 -mabi=n32) emits genuine RELA for HI16/LO16,
global and local GPREL16, R_MIPS_26 and data R_MIPS_32 (pointer into local
data and a text label). The checker's relocated function and owned data must
equal the bytes GNU ld links. Synthetic fixture only; no game bytes.
"""
from pathlib import Path
import json, struct, subprocess, sys, tempfile
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf, compare
from mips_reloc import relocate_function, RelocationError, section_name
from data_verify import verify_owned_data

BINUTILS = [sys.executable, str(ROOT / 'tools/mips-binutils/run.py')]
ASM = '''	.set	noreorder
	.text
	.globl	rela_fn
	.ent	rela_fn
rela_fn:
	lui	$2,%hi(ext_table+0x12340)
	lw	$2,%lo(ext_table+0x12340)($2)
	lw	$3,%gp_rel(g_small+4)($28)
	lw	$4,%gp_rel(local_small+4)($28)
	addiu	$7,$28,%gp_rel(local_small)
	lui	$5,%hi(local_data+8)
	addiu	$5,$5,%lo(local_data+8)
	jal	ext_func+8
	nop
$L1:	jr	$31
	nop
	.end	rela_fn
	.sdata
	.align	2
	.type	local_small,@object
	.size	local_small,12
local_small:
	.word	1
	.word	local_data+4
	.word	3
	.data
	.align	2
	.type	local_data,@object
	.size	local_data,16
local_data:
	.word	10,11,12,13
	.rdata
	.align	2
	.word	$L1
'''
LINK = ('SECTIONS { . = 0x200000; .text : { *(.text) } . = 0x330000; .data : { *(.data) } '
        '.rodata : { *(.rodata) } . = 0x3bb000; .sdata : { *(.sdata) } _gp = 0x3c1c70; '
        'ext_table = 0x340000; g_small = 0x3bb800; ext_func = 0x210000; }\n')
BIND = {'symbols': {'local_small': 'local_small', 'local_data': 'local_data'},
        'sections': {'.rodata': {'section': '.rodata', 'offset': 0}}}
passed = []


def expect_invalid(label, fn, text=''):
    try:
        fn()
    except (RelocationError, ValueError) as exc:
        assert text in str(exc), (label, exc)
        passed.append('%s rejected (%s)' % (label, exc))
    else:
        raise AssertionError(label + ' unexpectedly accepted')


with tempfile.TemporaryDirectory(prefix='dw2-rela-') as folder:
    p = Path(folder)
    (p / 't.s').write_text(ASM); (p / 't.ld').write_text(LINK)
    subprocess.run(BINUTILS + ['as', '-march=r5900', '-mabi=n32', '-G8', str(p / 't.s'), '-o', str(p / 't.o')], check=True)
    subprocess.run(BINUTILS + ['ld', '-m', 'elf32ltsmipn32', '-T', str(p / 't.ld'), str(p / 't.o'), '-o', str(p / 't.elf')], check=True)
    obj, ref = Elf(p / 't.o'), Elf(p / 't.elf')
    names = [section_name(obj, i) for i in range(len(obj.sections))]
    assert '.rela.text' in names and '.rel.text' not in names and '.rela.sdata' in names, names
    cand, target = obj.symbol('rela_fn'), ref.symbol('rela_fn')
    data, details = relocate_function(ref, obj, target, cand, 'rela_fn', BIND)
    assert data == target['data'], (data.hex(), target['data'].hex())
    assert len(details) == 8 and all(d.get('form') == 'RELA' for d in details), details
    assert {d['type'] for d in details} == {'R_MIPS_HI16', 'R_MIPS_LO16', 'R_MIPS_GPREL16', 'R_MIPS_26'}
    passed.append('RELA HI16/LO16 (+0x12340), global/local GPREL16, R_MIPS_26 (+8) equal real ld')
    owned = verify_owned_data(ref, obj, target, cand, 'rela_fn', BIND)
    assert sorted((r['section'], r['relocation_count'], r['status']) for r in owned) == [
        ('.data', 0, 'MATCH'), ('.sdata', 1, 'MATCH')], owned
    code, result = compare(p / 't.elf', p / 't.o', 'rela_fn', None, relocate=True, bindings=BIND)
    assert code == 0, result
    passed.append('RELA owned .sdata pointer (R_MIPS_32 +4) and .data equal real ld; check.py MATCH')

    reltext = next(i for i, n in enumerate(names) if n == '.rela.text')
    relsdata = next(i for i, n in enumerate(names) if n == '.rela.sdata')
    textpos = obj.sections[cand['section']][4] + cand['offset']
    sdata = obj.sections[names.index('.sdata')]

    def variant(label, change):
        raw = bytearray(obj.data); change(raw)
        path = p / (label + '.o'); path.write_bytes(raw); return path

    def run(path):
        return compare(p / 't.elf', path, 'rela_fn', None, relocate=True, bindings=BIND)

    # The explicit addend is used: changing it changes the relocated bytes.
    rec = obj.sections[reltext][4]
    path = variant('addend', lambda b: struct.pack_into('<i', b, rec + 8, struct.unpack_from('<i', b, rec + 8)[0] + 0x10000))
    code, result = run(path)
    assert code == 1 and result['first_difference_offset'] in ('0x0', '0x1'), result
    passed.append('changed RELA addend changes the HI16 immediate (MISMATCH at %s)' % result['first_difference_offset'])
    lo = textpos + 4
    expect_invalid('nonzero in-place field under RELA',
                   lambda: run(variant('inplace', lambda b: struct.pack_into('<I', b, lo, struct.unpack_from('<I', b, lo)[0] | 4))), 'nonzero in-place')
    expect_invalid('nonzero in-place owned-data word under RELA',
                   lambda: run(variant('dataword', lambda b: struct.pack_into('<I', b, sdata[4] + 4, 4))), 'nonzero in-place')
    expect_invalid('unsupported RELA type',
                   lambda: run(variant('type', lambda b: b.__setitem__(rec + 4, 9))), 'unsupported MIPS relocation type')
    expect_invalid('RELA symbol index out of range',
                   lambda: run(variant('index', lambda b: struct.pack_into('<I', b, rec + 4, 0xffffff05))), 'out of range')
    expect_invalid('unbound local data without bindings', lambda: compare(p / 't.elf', p / 't.o', 'rela_fn', None, relocate=True))

    def add_table(raw, kind, target_index, nonempty=True):
        # Append one extra relocation section header (and a NONE entry).
        extra = list(obj.sections[reltext]); stride = 12 if kind == 4 else 8
        extra[0] = 0; extra[1] = kind; extra[4] = len(raw); extra[5] = stride if nonempty else 0; extra[7] = target_index; extra[9] = stride
        if nonempty: raw.extend(bytes(stride))
        newoff = len(raw)
        for section in [*obj.sections, tuple(extra)]: raw.extend(struct.pack('<10I', *section))
        struct.pack_into('<I', raw, 32, newoff); struct.pack_into('<H', raw, 48, obj.shnum + 1)
    expect_invalid('mixed nonempty REL and RELA for .text',
                   lambda: run(variant('mixed', lambda b: add_table(b, 9, cand['section']))), 'mixed nonempty')
    expect_invalid('mixed nonempty REL and RELA for owned .sdata',
                   lambda: run(variant('mixeddata', lambda b: add_table(b, 9, names.index('.sdata')))), 'mixed nonempty')
    code, result = run(variant('emptyrel', lambda b: add_table(b, 9, cand['section'], False)))
    assert code == 0, result
    passed.append('empty REL table beside RELA keeps MATCH')
print(json.dumps({'passed': len(passed), 'tests': passed}))
