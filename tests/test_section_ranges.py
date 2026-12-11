#!/usr/bin/env python3
"""section_ranges bindings: whole-object sub-ranges of one section, each at its own address.

Part 1: a fixture function `use` (legacy EE assembler 991111) reads a word
constant ($LC0, load only), a string ($LC1, address taken), a jump table ($LC2,
words into `use`) and a global `gconst` (+0 address, +4 load). The candidate
object keeps them contiguous in .rodata; the "original" is the same function
assembled with the four objects interleaved with other data and linked by
modern GNU ld. With one range per object the checker must reproduce ld's code
bytes and compare every range's bytes (MATCH); a single section binding cannot
(MISMATCH); every malformed range set is INVALID and wrong bytes are MISMATCH.

Part 2: compile two game units with their pinned profiles. The three named
.sdata sections in set_sh_moji (060_briefing) use their current bindings.
Dropping its EOF binding is INVALID. BobjCont (058_mobcon) still exercises
two ranges in one .rodata section, at 0x3aee40 and 0x3aee70.

Part 3: alignment from the assembly (check.py --asm). A fixture `pick` takes the
address of an 8-aligned named static `msg` and jumps through a 16-aligned table;
the candidate's 16-aligned .rodata has msg at 0, the original has it at 8 mod 16.
Without the assembly the range at msg breaks the section alignment (INVALID);
with it the range keeps msg's own .align 3 (MATCH). An assembly that gives msg
.align 4, or a range that also covers the unnamed table, stays INVALID.

Nothing is written into the repository.
"""
import json
import os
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
TEXT = '''	.text
	.align	2
	.globl	use
	.ent	use
use:
	.set	noreorder
	lui	$2,%hi($LC0)
	lw	$2,%lo($LC0)($2)
	lui	$3,%hi($LC1)
	addiu	$3,$3,%lo($LC1)
	lui	$6,%hi(gconst)
	addiu	$7,$6,%lo(gconst)
	lw	$6,%lo(gconst+4)($6)
	lui	$4,%hi($LC2)
	addiu	$4,$4,%lo($LC2)
	sll	$5,$5,2
	addu	$4,$4,$5
	lw	$4,0($4)
	jr	$4
	nop
$L1:
	jr	$31
	nop
$L2:
	jr	$31
	nop
	.set	reorder
	.end	use
'''
CONST = '$LC0:\n\t.word\t0x12345678\n\t.align\t3\n'
STRING = '$LC1:\n\t.ascii\t"abc\\000"\n\t.align\t3\n'
TABLE = '$LC2:\n\t.word\t$L1\n\t.word\t$L2\n\t.align\t3\n'
GCONST = '\t.globl\tgconst\n\t.type\tgconst,@object\n\t.size\tgconst,8\ngconst:\n\t.word\t7,9\n\t.align\t3\n'
OTHER = '\t.word\t0x%08x,0x%08x\n'
# Candidate: contiguous $LC0 (0), $LC1 (8), $LC2 (16), gconst (24); 32 bytes.
CANDIDATE = TEXT + '\t.rdata\n\t.align\t3\n' + CONST + STRING + TABLE + GCONST
# Original: other data between the objects (offsets 0x300000 + 8, 24, 40, 56).
ORIGINAL_ASM = (TEXT + '\t.rdata\n\t.align\t3\n' + OTHER % (0x11111111, 0x22222222) + STRING +
                OTHER % (0x33333333, 0x44444444) + CONST + OTHER % (0x55555555, 0x66666666) + TABLE +
                OTHER % (0x77777777, 0x88888888) + GCONST)
LINK = 'SECTIONS { . = 0x200000; .text : { *(.text) } . = 0x300000; .rodata : { *(.rodata) } _gp = 0x308000; }\n'
GOOD = [dict(offset=0, size=8, address='0x300018'), dict(offset=8, size=8, address='0x300008'),
        dict(offset=16, size=8, address='0x300028'), dict(offset=24, size=8, address='0x300038')]
passed = []


def ranges(*items, **extra):
    out = {'section_ranges': {'.rodata': [dict(x) for x in items]}}
    out.update(extra)
    return out


def section(elf, name):
    return next(i for i in range(len(elf.sections)) if section_name(elf, i) == name)


def assemble(p, name, text):
    s, o = p / (name + '.s'), p / (name + '.o')
    s.write_text(text)
    subprocess.run(RUN + [str(LEGACY / 'ee/bin/as'), '-G', '0', '-o', str(o), str(s)], check=True)
    return o


def run(label, ref, obj, name, expected, bindings, error=None, mutate=None, p=None, asm=None):
    if mutate:
        raw = bytearray(obj.read_bytes())
        mutate(Elf(obj), raw)
        obj = p / (label + '.o')
        obj.write_bytes(raw)
    try:
        code, result = compare(ref, obj, name, None, relocate=True, bindings=bindings, asm=asm)
    except ValueError as exc:
        code, result = 2, dict(status='INVALID', error=str(exc))
    assert code == expected, (label, code, result)
    if error:
        assert error in result.get('error', ''), (label, error, result)
    passed.append('%s: %s%s' % (label, result['status'], (' (' + result['error'] + ')') if 'error' in result else ''))
    return result


def text_word(elf, raw, index, change):
    """Rewrite instruction `index` of the candidate .text in place."""
    pos = elf.sections[section(elf, '.text')][4] + 4 * index
    struct.pack_into('<I', raw, pos, change(struct.unpack_from('<I', raw, pos)[0]))


def opcode(value):
    return lambda word: (word & 0x03ffffff) | (value << 26)


def named_gconst(e, b):
    """Relocate the three gconst instructions (.text+0x10..0x18) against the symbol gconst."""
    names = [x['name'] for x in symbol_table(e, next(i for i, x in enumerate(e.sections) if x[1] == 2))]
    rel = next(x for x in e.sections if x[1] == 9 and section_name(e, x[7]) == '.text')
    rows = 0
    for pos in range(rel[4], rel[4] + rel[5], 8):
        offset, info = struct.unpack_from('<II', b, pos)
        if offset in (0x10, 0x14, 0x18):
            struct.pack_into('<II', b, pos, offset, (names.index('gconst') << 8) | (info & 255))
            rows += 1
    assert rows == 3
    for index, addend in ((5, 0), (6, 4)):
        text_word(e, b, index, lambda word, a=addend: (word & 0xffff0000) | a)


def part1(p):
    obj = assemble(p, 'candidate', CANDIDATE)
    original = assemble(p, 'original', ORIGINAL_ASM)
    (p / 'link.ld').write_text(LINK)
    ref = p / 'original.elf'
    subprocess.run(BINUTILS + ['ld', '-T', str(p / 'link.ld'), str(original), '-o', str(ref)], check=True)
    o, r = Elf(obj), Elf(ref)
    rodata = o.section_bytes(section(o, '.rodata'))
    assert len(rodata) == 32 and rodata[:4] == struct.pack('<I', 0x12345678) and rodata[8:12] == b'abc\0', rodata.hex()
    assert o.sections[section(o, '.rodata')][8] == 8
    gconst = next(s for s in symbol_table(r, next(i for i, s in enumerate(r.sections) if s[1] == 2)) if s['name'] == 'gconst')
    assert gconst['value'] == 0x300038, hex(gconst['value'])

    result = run('fixture', ref, obj, 'use', 0, ranges(*GOOD))
    data = result['owned_data']
    assert [(d['range_offset'], d['original_address'], d['status']) for d in data] == [
        ('0x0', '0x300018', 'MATCH'), ('0x8', '0x300008', 'MATCH'), ('0x10', '0x300028', 'MATCH'),
        ('0x18', '0x300038', 'MATCH')], data
    assert data[2]['relocation_count'] == 2
    # The legacy assembler relocates gconst through the section symbol (+0x18);
    # the named form (gconst+0, gconst+4) must bind the same and be cross-checked.
    result = run('named_global_symbol', ref, obj, 'use', 0, ranges(*GOOD), p=p, mutate=named_gconst)
    assert {r['binding'] for r in result['relocations'] if r['symbol'] == 'gconst'} == {'section_range:.rodata+0x18@0x300038'}
    # One range over two objects places the second one wrongly.
    run('one_range_for_two_objects', ref, obj, 'use', 1,
        ranges(GOOD[0], dict(offset=8, size=16, address='0x300008'), GOOD[3]))
    # Order in the JSON is irrelevant.
    run('unsorted', ref, obj, 'use', 0, ranges(*reversed(GOOD)))
    # The problem being solved: one section binding places all four contiguously.
    run('single_section_binding', ref, obj, 'use', 1, {'sections': {'.rodata': {'section': '.rodata', 'offset': 0x18}}})

    # Bindings supply addresses, the bytes decide.
    run('swapped_addresses', ref, obj, 'use', 1,
        ranges(dict(GOOD[0], address='0x300008'), dict(GOOD[1], address='0x300018'), GOOD[2], GOOD[3]),
        error=None)
    res = run('string_byte_differs', ref, obj, 'use', 1, ranges(*GOOD), p=p,
              mutate=lambda e, b: b.__setitem__(e.sections[section(e, '.rodata')][4] + 9, ord('x')))
    assert 'first_difference_offset' not in res and res['owned_data'][1]['status'] == 'MISMATCH', res
    res = run('padding_byte_differs', ref, obj, 'use', 1, ranges(*GOOD), p=p,
              mutate=lambda e, b: b.__setitem__(e.sections[section(e, '.rodata')][4] + 13, 1))
    assert res['owned_data'][1]['status'] == 'MISMATCH'
    res = run('jump_table_word_differs', ref, obj, 'use', 1, ranges(*GOOD), p=p,
              mutate=lambda e, b: struct.pack_into('<I', b, e.sections[section(e, '.rodata')][4] + 16,
                                                   struct.unpack_from('<I', b, e.sections[section(e, '.rodata')][4] + 16)[0] + 4))
    assert res['owned_data'][2]['status'] == 'MISMATCH'

    # Rejections (INVALID).
    run('relocation_into_unbound_part', ref, obj, 'use', 2, ranges(GOOD[0], GOOD[2], GOOD[3]),
        error='targets unbound offset 0x8')
    run('overlapping_ranges', ref, obj, 'use', 2, ranges(GOOD[0], dict(offset=0, size=16, address='0x300000'), GOOD[2], GOOD[3]),
        error='overlapping ranges')
    run('outside_section', ref, obj, 'use', 2, ranges(GOOD[0], GOOD[1], GOOD[2], dict(offset=24, size=16, address='0x300038')),
        error='outside the 0x20-byte section')
    run('unaligned_address', ref, obj, 'use', 2, ranges(GOOD[0], dict(GOOD[1], address='0x30000c'), GOOD[2], GOOD[3]),
        error='breaks the section alignment 8')
    run('edge_not_a_boundary', ref, obj, 'use', 2, ranges(dict(offset=0, size=4, address='0x300018'), *GOOD[1:]),
        error='range edge 0x4 is not an object boundary')
    run('splits_named_symbol', ref, obj, 'use', 2,
        ranges(*GOOD[:3], dict(offset=24, size=4, address='0x300038'), dict(offset=28, size=4, address='0x300004')),
        error='splits symbol gconst')
    run('global_symbol_elsewhere', ref, obj, 'use', 2, ranges(*GOOD[:3], dict(GOOD[3], address='0x300000')),
        p=p, mutate=named_gconst, error='gconst is 0x300038 in the original')
    run('same_original_bytes_twice', ref, obj, 'use', 2, ranges(GOOD[0], dict(GOOD[1], address='0x300018'), GOOD[2], GOOD[3]),
        error='overlapping original bytes')
    run('outside_original_section', ref, obj, 'use', 2, ranges(dict(GOOD[0], address='0x200000'), *GOOD[1:]),
        error='outside original .rodata')
    run('also_section_binding', ref, obj, 'use', 2, ranges(*GOOD, sections={'.rodata': {'section': '.rodata', 'offset': 0}}),
        error='also bound by sections')
    run('unknown_section', ref, obj, 'use', 2, {'section_ranges': {'.sdata': GOOD}}, error='no unique object section')
    run('malformed_range', ref, obj, 'use', 2, ranges(dict(GOOD[0], extra=1), *GOOD[1:]), error='exactly offset, size and address')
    run('empty_range', ref, obj, 'use', 2, ranges(dict(GOOD[0], size=0), *GOOD[1:]), error='outside the')
    run('empty_list', ref, obj, 'use', 2, {'section_ranges': {'.rodata': []}}, error='nonempty list')
    run('executable_section', ref, obj, 'use', 2, {'section_ranges': {'.text': [dict(offset=0, size=8, address='0x200000')]}},
        error='non-executable data section')
    # lw -> lq at $LC0: a 16-byte access from offset 0 crosses range 0's end.
    run('access_crosses_range', ref, obj, 'use', 2, ranges(*GOOD), p=p,
        mutate=lambda e, b: text_word(e, b, 1, opcode(0x1e)), error='16-byte access')
    # $LC0 address taken (lw -> addiu) and $LC1 only loaded (addiu -> lw): the
    # edge at 8 could then lie inside the object addressed at 0.
    def escape(e, b):
        text_word(e, b, 1, opcode(9))
        text_word(e, b, 3, opcode(0x23))
    run('edge_inside_addressed_object', ref, obj, 'use', 2, ranges(*GOOD), p=p, mutate=escape,
        error='range edge 0x8 may split the object addressed at 0x0')
    # The same with $LC0 merely loaded: nothing escapes before the edge (MISMATCH, not INVALID).
    run('load_only_edge', ref, obj, 'use', 1, ranges(*GOOD), p=p, mutate=lambda e, b: text_word(e, b, 3, opcode(0x23)))
    run('unsupported_instruction', ref, obj, 'use', 2, ranges(*GOOD), p=p,
        mutate=lambda e, b: text_word(e, b, 1, opcode(0x22)), error='unsupported instruction')

    def jal(e, b):
        rel = next(s for s in e.sections if s[1] == 9 and section_name(e, s[7]) == '.text')
        offset, info = struct.unpack_from('<II', b, rel[4] + 8)
        struct.pack_into('<II', b, rel[4] + 8, offset, (info & ~255) | 4)
    run('jump_relocation_into_data', ref, obj, 'use', 2, ranges(*GOOD), p=p, mutate=jal, error='R_MIPS_26')


PICK = '''	.text
	.align	2
	.globl	pick
	.ent	pick
pick:
	.set	noreorder
	lui	$3,%hi(msg)
	addiu	$3,$3,%lo(msg)
	lui	$4,%hi($LC9)
	addiu	$4,$4,%lo($LC9)
	sll	$5,$5,2
	addu	$4,$4,$5
	lw	$4,0($4)
	jr	$4
	nop
$L5:
	jr	$31
	nop
$L6:
	jr	$31
	nop
	.set	reorder
	.end	pick
'''
MSG = '\t.align\t3\n\t.type\tmsg,@object\n\t.size\tmsg,8\nmsg:\n\t.ascii\t"abcdefg\000"\n'
TABLE9 = '\t.align\t4\n$LC9:\n\t.word\t$L5\n\t.word\t$L6\n'
# Candidate: msg (0, .align 3), table (0x10, .align 4); the section is 16-aligned.
PICK_CANDIDATE = PICK + '\t.rdata\n' + MSG + TABLE9
# Original: 8 bytes of other data first, so msg is at 0x300008 and the table at 0x300010.
# (msg is global there: the legacy assembler misorders a local .type/.size symbol for GNU ld.)
PICK_ORIGINAL = PICK + '\t.rdata\n\t.align\t4\n' + OTHER % (0x11111111, 0x22222222) + '\t.globl\tmsg\n' + MSG + TABLE9
PICK_RANGES = [dict(offset=0, size=8, address='0x300008'), dict(offset=0x10, size=8, address='0x300010')]


def part3(p):
    obj = assemble(p, 'pick', PICK_CANDIDATE)
    original = assemble(p, 'pick_original', PICK_ORIGINAL)
    (p / 'link.ld').write_text(LINK)
    ref = p / 'pick_original.elf'
    subprocess.run(BINUTILS + ['ld', '-T', str(p / 'link.ld'), str(original), '-o', str(ref)], check=True)
    o = Elf(obj)
    assert o.sections[section(o, '.rodata')][8] == 16 and o.section_bytes(section(o, '.rodata'))[:8] == b'abcdefg\0'
    asm = p / 'pick.s'
    run('asm:symbol_range_without_asm', ref, obj, 'pick', 2, ranges(*PICK_RANGES),
        error='range 0x0 at 0x300008 breaks the section alignment 16')
    result = run('asm:symbol_range_with_asm', ref, obj, 'pick', 0, ranges(*PICK_RANGES), asm=asm)
    assert [(d['range_offset'], d['original_address'], d['status']) for d in result['owned_data']] == [
        ('0x0', '0x300008', 'MATCH'), ('0x10', '0x300010', 'MATCH')], result['owned_data']
    wide = p / 'pick_align4.s'
    wide.write_text(PICK_CANDIDATE.replace('\t.align\t3\n\t.type\tmsg', '\t.align\t4\n\t.type\tmsg'))
    run('asm:symbol_aligned_16', ref, obj, 'pick', 2, ranges(*PICK_RANGES), asm=wide,
        error='breaks the symbol alignment 16')
    # One range over msg and the unnamed table: the table's target lies in no named symbol.
    run('asm:unnamed_target_in_range', ref, obj, 'pick', 2,
        ranges(dict(offset=0, size=0x18, address='0x300008')), asm=asm, error='breaks the section alignment 16')


BOBJCONT = {'section_ranges': {'.rodata': [
    {'offset': '0x0', 'size': '0x10', 'address': '0x3aee40'},
    {'offset': '0x10', 'size': '0x14', 'address': '0x3aee70'}]}}


def compile_unit(p, source, out):
    unit = json.loads((ROOT / source).with_suffix('').with_suffix('.unit.json').read_text())
    obj = p / out
    subprocess.run([sys.executable, str(ROOT / 'tools/cc.py'), str(ROOT / source), '-o', str(obj)] + unit['compile'],
                   check=True, cwd=str(p), env=dict(os.environ, DW2_EE_TOOLCHAIN=str(LEGACY)))
    return obj


def part2(p):
    obj = compile_unit(p, 'src/game_c/060_briefing/set_sh_moji.c', 'set_sh_moji.o')
    bindings_path = ROOT / 'src/game_c/060_briefing/set_sh_moji.bindings.json'
    bindings = json.loads(bindings_path.read_text())
    result = run('game:set_sh_moji', ORIGINAL, obj, 'set_sh_moji', 0, bindings)
    assert sorted((d['original_address'], d['status']) for d in result['owned_data']) == [
        ('0x3bc2a0', 'MATCH'), ('0x3bc350', 'MATCH'), ('0x3bc368', 'MATCH')], result['owned_data']
    del bindings['sections']['.sdata.eof']
    run('game:set_sh_moji_unbound_EOF', ORIGINAL, obj, 'set_sh_moji', 2, bindings,
        error='local section requires explicit binding: .sdata.eof')
    obj = compile_unit(p, 'src/game_c/058_mobcon/BobjCont.c', 'BobjCont.o')
    try:
        code, result = compare(ORIGINAL, obj, 'BobjCont', None, relocate=True, bindings=BOBJCONT)
    except ValueError as exc:
        raise AssertionError(exc)
    assert code in (0, 1) and [(d['original_address'], d['status']) for d in result['owned_data']] == [
        ('0x3aee40', 'MATCH'), ('0x3aee70', 'MATCH')], result
    passed.append('game:BobjCont: %s, both .rodata ranges MATCH' % result['status'])


with tempfile.TemporaryDirectory(prefix='dw2-section-ranges-') as temporary:
    part1(Path(temporary))
    part2(Path(temporary))
    part3(Path(temporary))
print(json.dumps({'passed': len(passed), 'tests': passed}, indent=1))
