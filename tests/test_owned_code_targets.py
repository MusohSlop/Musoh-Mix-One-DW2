#!/usr/bin/env python3
"""Owned data pointing into the object's own code, and COMMON symbols.

Part 1: a fixture assembled with the legacy EE assembler (991111) holds a .data
table of pointers into three functions (R_MIPS_32 against the .text section
symbol, as GCC emits for EH frames and vtables) and a COMMON symbol. It is
linked with modern GNU ld; the checker, given that linked ELF as the original,
must reproduce ld's bytes (MATCH) and reject every malformed variant.

Part 2: src/library/309_new/new_datablocked.cpp is compiled with its unit
profile and checked against the original ELF: what__C9bad_alloc (vtable word
inside the selected function), __tf9bad_alloc (vtable words into other
functions; COMMON __ti9bad_alloc) and set_new_handler (EH frame FDEs into the
other functions) must MATCH, and mutations must be caught.

Nothing is written into the repository.
"""
import json
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf, compare
from mips_reloc import section_name, symbol_table

ORIGINAL = ROOT / 'inputs/extracted/SLPM_620.05'
LEGACY = ROOT / 'tools/ee-gcc'
RUN = [str(LEGACY / 'qemu-i386'), str(LEGACY / 'runtime/usr/lib32/ld-linux.so.2'),
       '--library-path', str(LEGACY / 'runtime/usr/lib32')]
BINUTILS = [sys.executable, str(ROOT / 'tools/mips-binutils/run.py')]
ASM = '''	.text
	.align	2
	.globl	first
	.ent	first
first:
	.set	noreorder
	lui	$2,%hi(table)
	addiu	$2,$2,%lo(table)
	lui	$3,%hi(tcommon)
	jr	$31
	addiu	$3,$3,%lo(tcommon)
	.set	reorder
	.end	first
	.globl	second
	.ent	second
second:
	.set	noreorder
	addiu	$2,$0,1
	addiu	$2,$2,2
	addiu	$2,$2,3
	jr	$31
	nop
	.set	reorder
	.end	second
	.ent	third
third:
	.set	noreorder
	jr	$31
	nop
	.set	reorder
	.end	third
	.data
	.align	2
	.globl	table
	.type	table,@object
	.size	table,24
table:
	.word	first
	.word	second+8
	.word	third+4
	.word	first+4
	.word	tcommon+4
	.word	0
	.comm	tcommon,12
'''
LINK = ('SECTIONS { . = 0x200000; .text : { *(.text) } . = 0x300000; .data : { *(.data) } '
        '. = 0x400000; .bss : { *(.bss) *(COMMON) } _gp = 0x408000; }\n')
passed = []


def section(elf, name):
    return next(i for i in range(len(elf.sections)) if section_name(elf, i) == name)


def symtab(elf):
    return next(i for i, s in enumerate(elf.sections) if s[1] == 2)


def symbol_entry(elf, name):
    """File offset of the named symbol's Elf32_Sym."""
    index = symtab(elf)
    names = [s['name'] for s in symbol_table(elf, index)]
    return elf.sections[index][4] + 16 * names.index(name)


def rel_entry(elf, target, row):
    rel = next(s for s in elf.sections if s[1] == 9 and section_name(elf, s[7]) == target)
    return rel[4] + 8 * row


def set_word(data, pos, value):
    struct.pack_into('<I', data, pos, value)


def linked_fixture(p):
    s = p / 'fixture.s'
    s.write_text(ASM)
    o, e = p / 'fixture.o', p / 'fixture.elf'
    subprocess.run(RUN + [str(LEGACY / 'ee/bin/as'), '-G', '0', '-o', str(o), str(s)], check=True)
    (p / 'link.ld').write_text(LINK)
    # The legacy assembler lists the local `third` after the globals and sets
    # sh_info to the section symbols only; modern ld refuses that. Link a copy
    # with that one entry moved before the globals (no relocation references
    # either moved entry); the checker reads the unmodified object.
    raw = bytearray(o.read_bytes())
    obj = Elf(o)
    index = symtab(obj)
    names = [s['name'] for s in symbol_table(obj, index)]
    binds = [s['bind'] for s in symbol_table(obj, index)]
    first_global, local = binds.index(1), names.index('third')
    assert binds[local] == 0 and all(binds[first_global:local]) and local == len(names) - 1
    base = obj.sections[index][4]
    a = raw[base + 16 * first_global:base + 16 * first_global + 16]
    raw[base + 16 * first_global:base + 16 * first_global + 16] = raw[base + 16 * local:base + 16 * local + 16]
    raw[base + 16 * local:base + 16 * local + 16] = a
    for rel in (s for s in obj.sections if s[1] == 9):
        for offset, info in struct.iter_unpack('<II', obj.data[rel[4]:rel[4] + rel[5]]):
            assert info >> 8 not in (first_global, local)
    struct.pack_into('<I', raw, obj.shoff + 40 * index + 28, first_global + 1)
    (p / 'fixture_link.o').write_bytes(raw)
    subprocess.run(BINUTILS + ['ld', '-T', str(p / 'link.ld'), str(p / 'fixture_link.o'), '-o', str(e)], check=True)
    return o, e


def run(label, p, ref, obj, name, expected, mutate_obj=None, mutate_ref=None, bindings=None, error=None):
    if mutate_obj or mutate_ref:
        ob, rb = bytearray(obj.read_bytes()), bytearray(ref.read_bytes())
        if mutate_obj:
            mutate_obj(Elf(obj), ob)
        if mutate_ref:
            mutate_ref(Elf(ref), rb)
        obj, ref = p / (label + '.o'), p / (label + '.elf')
        obj.write_bytes(ob)
        ref.write_bytes(rb)
    try:
        code, result = compare(ref, obj, name, None, relocate=True, bindings=bindings)
    except ValueError as exc:
        code, result = 2, dict(status='INVALID', error=str(exc))
    assert code == expected, (label, code, result)
    if error:
        assert error in result.get('error', ''), (label, result)
    passed.append('%s: %s%s' % (label, result['status'], (' (' + result['error'] + ')') if 'error' in result else ''))
    return result


def part1(p):
    o, e = linked_fixture(p)
    obj, ref = Elf(o), Elf(e)
    words = struct.unpack('<6I', ref.section_bytes(section(ref, '.data')))
    assert words[:5] == (0x200000, 0x20001c, 0x20002c, 0x200004, 0x400004), [hex(w) for w in words]
    result = run('fixture', p, e, o, 'first', 0)
    data, = result['owned_data']
    assert data['status'] == 'MATCH' and data['relocation_count'] == 5
    assert [t['binding'] for t in data['code_targets']] == [
        'object_function:second+0x8(reference_symbol:second)',
        'object_function:third+0x4(reference_symbol:third)'], data
    assert {r['binding'] for r in result['relocations'] if r['symbol'] == 'tcommon'} == {'common_symbol:tcommon@.bss'}
    # A vtable-style relocation against the named FUNC symbol `second` (+8).
    second = [s['name'] for s in symbol_table(obj, symtab(obj))].index('second')

    def named(addend):
        def mutate(elf, b):
            pos = rel_entry(elf, '.data', 1)
            set_word(b, pos + 4, (second << 8) | 2)
            set_word(b, elf.sections[section(elf, '.data')][4] + 4, addend)
        return mutate
    run('named_function_symbol', p, e, o, 'first', 0, mutate_obj=named(8))
    run('named_symbol_outside_itself', p, e, o, 'first', 2, mutate_obj=named(0x1c), error='outside its symbol second')

    def word(index, value):
        return lambda elf, b: set_word(b, elf.sections[section(elf, '.data')][4] + 4 * index, value)

    def field(name, offset, value, fmt='<I'):
        return lambda elf, b: struct.pack_into(fmt, b, symbol_entry(elf, name) + offset, value)

    def rename(name, other):
        return lambda elf, b: set_word(b, symbol_entry(elf, name), struct.unpack_from('<I', b, symbol_entry(elf, other))[0])
    run('other_offset_in_function', p, e, o, 'first', 1, mutate_obj=word(1, 0x18))
    run('outside_every_function', p, e, o, 'first', 2, mutate_obj=word(2, 0x30), error='every sized object function')
    run('overlapping_functions', p, e, o, 'first', 2, mutate_obj=field('second', 8, 0x1c), error='overlapping object functions')
    run('original_name_missing', p, e, o, 'first', 2, mutate_ref=rename('second', 'third'), error='second+0x8 unbound')
    run('original_function_too_short', p, e, o, 'first', 2, mutate_ref=field('second', 8, 8), error='not an original function that long')
    run('bound_to_other_function', p, e, o, 'first', 1, bindings={'symbols': {'second': 'first'}})
    run('common_size_differs', p, e, o, 'first', 2, mutate_obj=field('tcommon', 8, 16), error='original size differs')
    run('common_original_missing', p, e, o, 'first', 2, mutate_ref=rename('tcommon', 'second'), error='COMMON symbol unsupported: tcommon')
    data_index = section(ref, '.data')

    def common_in_data(elf, b):
        field('tcommon', 4, 0x300000)(elf, b)
        field('tcommon', 14, data_index, '<H')(elf, b)
    run('common_original_initialized', p, e, o, 'first', 2, mutate_ref=common_in_data, error='zero-initialized')


def part2(p):
    obj = p / 'new_datablocked.o'
    subprocess.run([sys.executable, str(ROOT / 'tools/cc.py'), str(ROOT / 'src/library/309_new/new_datablocked.cpp'),
                    '-o', str(obj), '--language', 'c++', '--compiler-version', '2.9-ee-990721',
                    '--assembler-version', '2.9-ee-991111a'], check=True, cwd=str(p),
                   env=dict(__import__('os').environ, DW2_EE_TOOLCHAIN=str(LEGACY)))
    expected = {
        'what__C9bad_alloc': {'object_function:_$_9bad_alloc+0x0(reference_symbol:_$_9bad_alloc)',
                              'object_function:__tf9bad_alloc+0x0(reference_symbol:__tf9bad_alloc)'},
        '__tf9bad_alloc': {'object_function:_$_9bad_alloc+0x0(reference_symbol:_$_9bad_alloc)',
                           'object_function:what__C9bad_alloc+0x0(reference_symbol:what__C9bad_alloc)'},
        'set_new_handler__FPFv_v': {'object_function:%s+0x0(reference_symbol:%s)' % (n, n) for n in
                                    ('__vn__FUiPv', '__nw__FUiPv', 'what__C9bad_alloc', '__tf9bad_alloc', '_$_9bad_alloc')},
    }
    for name, targets in expected.items():
        result = run('game:' + name, p, ORIGINAL, obj, name, 0)
        found = {t['binding'] for d in result['owned_data'] for t in d.get('code_targets', [])}
        assert found == targets, (name, found)
    result = run('game:__tf9bad_alloc', p, ORIGINAL, obj, '__tf9bad_alloc', 0)
    assert any(r['binding'] == 'common_symbol:__ti9bad_alloc@.bss' and r['resolved'] == '0x474848'
               for r in result['relocations']), result['relocations']

    def vtable_what(elf, b):   # _vt$9bad_alloc slot .text+0x20 (what) -> .text+0x24
        index = section(elf, '.rodata')
        rel = next(s for s in elf.sections if s[1] == 9 and s[7] == index)
        rows = list(struct.iter_unpack('<II', elf.data[rel[4]:rel[4] + rel[5]]))
        offset = next(o for o, info in rows if info >> 8 == 1)
        assert struct.unpack_from('<I', b, elf.sections[index][4] + offset)[0] == 0x20
        set_word(b, elf.sections[index][4] + offset, 0x24)
    run('game_vtable_word', p, ORIGINAL, obj, '__tf9bad_alloc', 1, mutate_obj=vtable_what)
    run('game_common_size', p, ORIGINAL, obj, '__tf9bad_alloc', 2,
        mutate_obj=lambda elf, b: set_word(b, symbol_entry(elf, '__ti9bad_alloc') + 8, 16), error='original size differs')


with tempfile.TemporaryDirectory(prefix='dw2-code-targets-') as temporary:
    part1(Path(temporary))
    part2(Path(temporary))
print(json.dumps({'passed': len(passed), 'tests': passed}, indent=1))
