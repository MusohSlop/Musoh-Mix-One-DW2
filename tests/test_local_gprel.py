#!/usr/bin/env python3
"""Local-static GPREL16 (nonzero input GP) against real GNU ld, plus negatives.

Part 1 assembles a synthetic fixture with the legacy EE assemblers (991111 and
2.10-ee-001003-1; both bias local GP-relative addends by input GP 0x4000), links
it with modern GNU ld and requires the checker's relocated bytes and owned
.sdata/.sbss data to equal the linked result. Local statics are bound through
the section-base derivation, both with explicit symbol bindings and, without
bindings, through the .mdebug that ld merges into the fixture ELF; with that
.mdebug unusable, unbound statics must fail closed.

Part 2 uses the unchanged original ELF: a plain-C function-local static in
StartActuator binds to padfunc.c's aui8OneShot.153 through the original .mdebug,
and renamed, resized or wrongly-initialised statics fail closed.
No game bytes are written to fixtures.
"""
from pathlib import Path
import json, struct, subprocess, sys, tempfile
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf, compare
from mips_reloc import relocate_function, RelocationError, section_name
from data_verify import verify_owned_data

ORIGINAL = ROOT / 'inputs/extracted/SLPM_620.05'
LEGACY = ROOT / 'tools/ee-gcc'
RUN = [str(LEGACY / 'qemu-i386'), str(LEGACY / 'runtime/usr/lib32/ld-linux.so.2'), '--library-path', str(LEGACY / 'runtime/usr/lib32')]
ASSEMBLERS = {'991111': LEGACY / 'ee/bin/as', '2.10-ee-001003-1': ROOT / 'tools/ee-gcc-variants/ee-gcc2.96/ee/bin/as'}
BINUTILS = [sys.executable, str(ROOT / 'tools/mips-binutils/run.py')]
ASM = '''	.sdata
	.align	2
	.type	counter.4,@object
	.size	counter.4,4
counter.4:
	.word	5
	.type	other.9,@object
	.size	other.9,4
other.9:
	.word	7
	.lcomm	buf.7,8
	.text
	.align	2
	.globl	use_statics
	.ent	use_statics
use_statics:
	.set	noreorder
	lw	$2,counter.4
	lw	$6,other.9
	la	$3,buf.7
	sb	$4,buf.7+1
	lw	$5,g_value
	jr	$31
	nop
	.set	reorder
	.end	use_statics
'''
LINK = ('SECTIONS { . = 0x200000; .text : { *(.text) } . = 0x3bb000; .sdata : { *(.sdata) } '
        '.sbss : { *(.sbss) *(.scommon) } _gp = 0x3c1c70; g_value = 0x3bb800; }\n')
BIND = {'symbols': {'counter.4': 'counter.4', 'other.9': 'other.9', 'buf.7': 'buf.7'}}
passed = []


def expect_invalid(label, fn):
    try:
        fn()
    except (RelocationError, ValueError) as exc:
        passed.append('%s rejected (%s)' % (label, exc))
    else:
        raise AssertionError(label + ' unexpectedly accepted')


def linked_fixture(p, variant):
    s = p / ('fixture_%s.s' % variant); s.write_text(ASM)
    o = p / ('fixture_%s.o' % variant); e = p / ('fixture_%s.elf' % variant)
    subprocess.run(RUN + [str(ASSEMBLERS[variant]), '-G', '8', '-o', str(o), str(s)], check=True)
    (p / 'link.ld').write_text(LINK)
    # Modern ld rejects the legacy assemblers' .symtab sh_info (it counts only
    # section symbols). Link a copy whose sh_info is the first non-local index;
    # the checker always reads the unmodified object.
    raw = bytearray(o.read_bytes()); obj = Elf(o)
    index = next(i for i, s in enumerate(obj.sections) if s[1] == 2)
    binds = [raw[obj.sections[index][4] + 16 * j + 12] >> 4 for j in range(obj.sections[index][5] // 16)]
    first_global = next(j for j, b in enumerate(binds) if b)
    assert all(binds[first_global:]), 'locals must precede globals'
    struct.pack_into('<I', raw, obj.shoff + 40 * index + 28, first_global)
    link_copy = p / ('fixture_%s_link.o' % variant); link_copy.write_bytes(raw)
    subprocess.run(BINUTILS + ['ld', '-T', str(p / 'link.ld'), str(link_copy), '-o', str(e)], check=True)
    return o, e


def part1(p):
    for variant in ASSEMBLERS:
        o, e = linked_fixture(p, variant)
        obj, ref = Elf(o), Elf(e)
        reginfo = next(s for s in obj.sections if s[1] == 0x70000006)
        assert struct.unpack_from('<I', obj.data, reginfo[4] + 20)[0] == 0x4000
        cand, target = obj.symbol('use_statics'), ref.symbol('use_statics')
        data, details = relocate_function(ref, obj, target, cand, 'use_statics', BIND)
        assert data == target['data'], (variant, data.hex(), target['data'].hex())
        local = [d for d in details if d['binding'].startswith('derived_section')]
        assert len(local) == 4 and all(d['type'] == 'R_MIPS_GPREL16' for d in local), details
        owned = verify_owned_data(ref, obj, target, cand, 'use_statics', BIND)
        assert sorted((r['section'], r['status']) for r in owned) == [('.sbss', 'MATCH'), ('.sdata', 'MATCH')], owned
        code, result = compare(e, o, 'use_statics', None, relocate=True, bindings=BIND)
        assert code == 0, result
        passed.append(variant + ': input GP 0x4000 local .sdata/.sbss GPREL16 equal real ld; owned data MATCH')

        def mutated(change, name):
            raw = bytearray(obj.data); change(raw)
            path = p / name; path.write_bytes(raw); return path
        textpos = obj.sections[cand['section']][4] + cand['offset']
        sdata = next(s for i, s in enumerate(obj.sections) if section_name(obj, i) == '.sdata')
        # Data content difference is a real MISMATCH, never hidden by the binding.
        path = mutated(lambda b: b.__setitem__(sdata[4], b[sdata[4]] ^ 1), 'data.o')
        code, result = compare(e, path, 'use_statics', None, relocate=True, bindings=BIND)
        assert code == 1 and any(r['status'] == 'MISMATCH' for r in result['owned_data']), result
        passed.append(variant + ': mutated static initialiser gives owned-data MISMATCH')
        run = lambda path, bindings=BIND: compare(e, path, 'use_statics', None, relocate=True, bindings=bindings)
        # Without bindings, the statics bind through the linked ELF's merged .mdebug
        # (file descriptor owning use_statics), giving the same linked bytes.
        code, result = run(o, None)
        assert code == 0 and all(r['binding'] != 'derived_section:.sdata' or r['symbol_address'] in ('0x3bb000', '0x3bb004')
                                 for r in result['relocations']), result
        passed.append(variant + ': unbound statics resolved through linked .mdebug equal real ld')
        def no_mdebug(b):
            index = next(i for i in range(len(ref.sections)) if section_name(ref, i) == '.mdebug')
            struct.pack_into('<H', b, ref.sections[index][4], 0)
        bad_ref = p / 'bad_mdebug.elf'; raw = bytearray(ref.data); no_mdebug(raw); bad_ref.write_bytes(raw)
        expect_invalid(variant + ': unbound statics with unusable .mdebug',
                       lambda: compare(bad_ref, o, 'use_statics', None, relocate=True))
        expect_invalid(variant + ': swapped inconsistent bindings',
                       lambda: run(o, {'symbols': {'counter.4': 'other.9', 'other.9': 'counter.4', 'buf.7': 'buf.7'}}))
        expect_invalid(variant + ': .sbss static bound to an .sdata symbol',
                       lambda: run(o, {'symbols': {'counter.4': 'counter.4', 'other.9': 'other.9', 'buf.7': 'counter.4'}}))
        expect_invalid(variant + ': one static left unbound (unusable .mdebug)',
                       lambda: compare(bad_ref, o, 'use_statics', None, relocate=True,
                                       bindings={'symbols': {'counter.4': 'counter.4', 'buf.7': 'buf.7'}}))

        def imm(b, value):
            word = struct.unpack_from('<I', b, textpos)[0]
            struct.pack_into('<I', b, textpos, (word & 0xffff0000) | value)
        expect_invalid(variant + ': biased addend outside object section', lambda: run(mutated(lambda b: imm(b, 0xc100), 'far.o')))
        expect_invalid(variant + ': wrong input GP', lambda: run(mutated(lambda b: struct.pack_into('<I', b, reginfo[4] + 20, 0x5000), 'gp.o')))


START = r'''struct Act{int active;unsigned duration,start,unused;unsigned char*data;};
struct Pad{unsigned pad0,initialized,pad1[2],count;unsigned char pad2[10],direct[6];struct Act act[2];};
extern struct Pad g_aPadInfo[2];
extern unsigned g_ui32PadVTimer;
extern void scePadSetActDirect(unsigned,int,unsigned char*);
void StartActuator(unsigned port,unsigned index,unsigned char level){
 static unsigned char NAME[SIZE] INIT;
 if(port<2){
  struct Pad*p=&g_aPadInfo[port];
  if(p->initialized&&index<p->count){
   struct Act*a=&p->act[index];
   p->direct[index]=level;
   a->active=1;
   a->duration=0x7fffffff;
   a->start=g_ui32PadVTimer;
   a->data=NAME;
   NAME[0]=level;
   scePadSetActDirect(port,0,p->direct);
  }
 }
}
'''


def part2(p):
    def build(label, name='aui8OneShot', size='2', init='={0,0}'):
        c = p / (label + '.c'); o = p / (label + '.o')
        c.write_text(START.replace('NAME', name).replace('SIZE', size).replace('INIT', init))
        subprocess.run([sys.executable, str(ROOT / 'tools/ee-gcc/compile.py'), str(c), '-o', str(o),
                        '--compiler-version', '2.9-ee-990721', '--small-data', '8'], check=True)
        try:
            return compare(ORIGINAL, o, 'StartActuator', None, relocate=True)
        except ValueError as exc:
            return 2, {'status': 'INVALID', 'error': str(exc)}
    code, result = build('faithful')
    assert code in (0, 1), result
    local = [r for r in result['relocations'] if r['binding'] == 'derived_section:.sdata']
    assert len(local) == 2 and all(r['symbol_address'] == '0x3bb788' and r['resolved'] == '-0x64e8' for r in local), result
    assert result['owned_data'] == [{'original_address': '0x3bb788', 'relocation_count': 0, 'section': '.sdata', 'size': 2, 'status': 'MATCH'}], result
    passed.append('StartActuator local static binds via .mdebug to aui8OneShot.153 (%s, first difference %s)'
                  % (result['status'], result.get('first_difference_offset')))
    for label, kw, error in [('renamed', {'name': 'oneShotBuffer'}, 'no original file static'),
                             ('resized', {'size': '4', 'init': '={0,0,0,0}'}, 'size differs'),
                             ('uninitialised', {'init': ''}, 'is sdata')]:
        code, result = build(label, **kw)
        assert code == 2 and error in result.get('error', ''), (label, result)
        passed.append('StartActuator %s static rejected (%s)' % (label, result['error']))


with tempfile.TemporaryDirectory(prefix='dw2-local-gprel-') as folder:
    part1(Path(folder))
    if ORIGINAL.is_file():
        part2(Path(folder))
print(json.dumps({'passed': len(passed), 'tests': passed}))
