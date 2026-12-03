#!/usr/bin/env python3
"""PC port phase 2: syntax-only compile of every built game unit with a host compiler.

    python3 tools/pc_port/pc_syntax.py --out DIR [--jobs 12] [--cc gcc] [--cxx g++] [--region jp]
        [--group game_c --group game_cpp] [--data] [--extra-flag FLAG ...]

Selects the units the link builds (config/units.json legacy units, src/**/<name>.unit.json, SDK-assisted
units; the ledger's exact rows of the chosen groups), plus every src/**/_data.c with --data, and runs each
source through the host compiler with -fsyntax-only for a 32-bit target (-m32), with the PS2 project's
include path and defines and -D DW2_PLATFORM=DW2_PLATFORM_PC. Nothing is built or linked; no project
file is written. DIR/summary.json gets per-unit status and the first diagnostics; the console gets the
counts and the most common error kinds.
"""
import argparse, collections, concurrent.futures as cf, json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import verify_all  # noqa: E402
sys.path.insert(0, str(ROOT / 'tools/pc_port'))

PC_DEFINES = ['-D', 'TI=V4SI']
C_FLAGS = ['-std=gnu89', '-fno-strict-aliasing', '-fwrapv', '-fno-delete-null-pointer-checks', '-fsigned-char']
# (-fno-exceptions: the game's C++ was built so, and nothing in it throws. With exceptions on, a constructor got a
# clean-up path that names the destructors of its bases and members, three of which no unit defines.)
CXX_FLAGS = ['-std=gnu++98', '-fpermissive', '-fno-strict-aliasing', '-fwrapv', '-fno-delete-null-pointer-checks',
             '-fsigned-char', '-fno-exceptions']


def units_for(groups, region, tus=None):
    """tus: optional predicate on the ledger row's translation unit (to take part of a group)."""
    inventory = {}
    units, _ = verify_all.load_legacy(ROOT / 'config/units.json', None)
    wave, _ = verify_all.load_wave(ROOT, inventory, None if region == 'jp' else region)
    sdk, _ = verify_all.load_sdk(ROOT / 'build/sdk_rebuild/results.json')
    by_id = {u['id'].replace('\\', '/'): u for u in units + wave + sdk}
    ledger_path = ROOT / ('status/ledger.json' if region == 'jp' else f'status/{region}/ledger.json')
    rows = json.loads(ledger_path.read_text())['functions']
    chosen = collections.OrderedDict()
    for r in rows:
        if r['state'] in verify_all.TIER_RANK and r['group'] in groups and r['unit'] in by_id and (tus is None or tus(r['tu'])):
            chosen.setdefault(r['unit'], dict(unit=by_id[r['unit']], group=r['group'], functions=[]))['functions'].append(r['symbol'])
    return list(chosen.values())


def command(unit, args):
    b = unit['build']
    src = Path(unit['source'])
    flags = b.get('args', [])
    cxx = src.suffix in ('.cpp', '.cc', '.cxx') or 'c++' in flags or '--language=c++' in flags
    mode = ['-c', '-O1', '-o', '/dev/null'] if getattr(args, 'compile', False) else ['-fsyntax-only']
    cmd = [args.cxx if cxx else args.cc, '-m32'] + mode + ['-w', '-nostdinc', '-x', 'c++' if cxx else 'c']
    cmd += CXX_FLAGS if cxx else C_FLAGS
    cmd += ['-I', str(ROOT / 'include'), '-I', str(ROOT / 'port/include'), '-I', str(src.parent), '-D', 'DW2_PLATFORM=1']
    # The EE's 128-bit integer (`__attribute__((mode(TI)))`, u_long128 and its many local names) has no
    # 32-bit x86 equivalent. Mapping the mode to V4SI makes every such typedef a 16-byte, 16-aligned vector
    # of four ints on the PC with no source change: copies and sizeof work; a zero store is written
    # `(u128){0}`, which the EE compilers compile to the same code as `= 0`.
    cmd += PC_DEFINES
    for d in b.get('include', []):
        cmd += ['-I', d]
    for d in b.get('defines', []):
        cmd += ['-D', d]
    if args.region != 'jp':
        cfg = json.loads((ROOT / f'config/regions/{args.region}/region.json').read_text())
        cmd += ['-D', cfg['define']]
    cmd += args.extra_flag or []
    cmd.append(str(src))
    return cmd, cxx


KIND = [(re.compile(p), k) for p, k in [
    (r"impossible constraint|invalid 'asm'|unknown register name|asm operand|no such instruction|Error:|unsupported .* register|invalid instruction suffix|bad register name|too many memory references|junk", 'inline asm (MIPS)'),
    (r'unknown type name|does not name a type|has not been declared|not declared in this scope', 'undeclared type/name'),
    (r'implicit declaration', 'implicit declaration'),
    (r'conflicting types|redefinition|redeclar|previous declaration', 'conflicting/redeclared'),
    (r'invalid conversion|cannot convert|incompatible|invalid cast', 'type conversion'),
    (r'expected', 'parse error'),
    (r'size of array|narrowing|constant expression|initializer', 'initializer/constant'),
    (r'No such file|cannot find', 'missing include'),
]]


def kind(msg):
    for rx, k in KIND:
        if rx.search(msg):
            return k
    return 'other'


# set_sheet_obj called as the PS2 definition takes it: (texture, alpha) moved before (width, height). A declaration
# with the name in parentheses is not expanded by the macro.
SSO_MACRO = '#define set_sheet_obj(s,p,w,h,t,a) (set_sheet_obj)(s,p,t,a,w,h)'
# the same for a unit whose types header declares it: the header's declaration is put under another name
SSO_HEADER = ('#define set_sheet_obj dw2_set_sheet_obj_ps2\n#include "%s"\n#undef set_sheet_obj\n'
              'extern void (set_sheet_obj)(SplashSheet*,EffectVector*,EffectTexture,unsigned short,float,float);\n'
              + SSO_MACRO)

# The Modifications (include/mods.h) at places in units whose source is not in the repository: the PC compile's
# copy of the unit gets them, the unit itself stays as it is.
PC_SDK_PATCH = {
    # AGGRESSIVE AI, battle_algo_unit_archer (0x237da0)
    'battle_archer_direct.c': [('(u->active&&u->type==6)', '(u->active&&MOD_AI_TYPE(u->type)==6)')],
    # the frame parity word (the PS2's scratchpad 0x70003ffc) is port/src/frame_parity.c's variable on the PC, as
    # include/frame_parity.h has it for the units in the repository (native plan section 15: no PS2 address in the
    # PC build's preprocessed source); in order, each text then present once
    'check_hit_part_frame.c': [
        (' int frame; if(!hit)return 0; frame=*(volatile int*)0x70003ffc;',
         ' extern int dw2_frame_parity; int frame; if(!hit)return 0; frame=*(volatile int*)&dw2_frame_parity;'),
        ('plane[1].v,part->matrix[*(volatile int*)0x70003ffc]', 'plane[1].v,part->matrix[*(volatile int*)&dw2_frame_parity]'),
        (' frame=*(volatile int*)0x70003ffc;', ' frame=*(volatile int*)&dw2_frame_parity;'),
        ('plane[3].v,part->matrix[*(volatile int*)0x70003ffc]', 'plane[3].v,part->matrix[*(volatile int*)&dw2_frame_parity]')],
    # native plan 10.3: a declaration that disagrees with the definition (abi_report.json), said as defined, the
    # call's arguments as the EE passed them (it kept integers and floats apart)
    'E434_fragmentradius.c': [('extern void effect_smoke(FragmentVector*,float,int,int,int,int);',
                               'extern void effect_smoke(FragmentVector*,unsigned short,unsigned short,unsigned short,'
                               'unsigned short,float);\n#define effect_smoke(p,s,a,b,c,d) (effect_smoke)(p,a,b,c,d,s)')],
    # set_sheet_obj takes the texture and alpha before the floats on the PC (src/game_c/029_effect/set_sheet_obj.c),
    # as most of its callers declare it; these declare the order of its PS2 definition
    **{name: [(old, new if new.startswith('#define set_sheet_obj dw2') else SSO_MACRO + '\n' + new)]
       for name, old, new in (
        ('charge_splitparams.c', 'extern void set_sheet_obj(struct Sheet*,const Vector*,float,float,u64,unsigned short);',
         'extern void (set_sheet_obj)(struct Sheet*,const Vector*,u64,unsigned short,float,float);'),
        ('charge_part_splitparams.c',
         'extern void set_sheet_obj(struct Sheet*,const Vector*,float,float,u64,unsigned short);',
         'extern void (set_sheet_obj)(struct Sheet*,const Vector*,u64,unsigned short,float,float);'),
        ('E412_splitparams.c', 'extern void set_sheet_obj(Sheet*,Vector*,float,float,u64,u16),',
         'extern void (set_sheet_obj)(Sheet*,Vector*,u64,u16,float,float),'),
        ('csel_poli_index.c', 'extern void set_sheet_obj(Sheet*,const Vec*,float,float,U64,unsigned short);',
         'extern void (set_sheet_obj)(Sheet*,const Vec*,U64,unsigned short,float,float);'),
        ('fireship_splitparams.c', 'extern void set_sheet_obj(Effect*,Vector*,float,float,U64,int),',
         'extern void (set_sheet_obj)(Effect*,Vector*,U64,int,float,float),'),
        ('E444_windpointers.c', 'extern void sceVu0ScaleVector(WindVector*,const WindVector*,float),'
         'set_sheet_obj(WindSheet*,WindVector*,float,float,WindTexture,unsigned short),',
         'extern void sceVu0ScaleVector(WindVector*,const WindVector*,float),'
         '(set_sheet_obj)(WindSheet*,WindVector*,WindTexture,unsigned short,float,float),'),
        ('E423_splashinit.c', '#include "E423_types.h"', SSO_HEADER % 'E423_types.h'),
        ('E432_fallslife.c', '#include "E432_types.h"', SSO_HEADER % 'E432_types.h'),
    )},
}

# Native plan Step 9, 64-bit (lane native-m64-types): the SDK-assisted units' views of the effect sheet (include/
# 029_effect.h's Sheet: 0x270 bytes on the PS2, 0x280 on x86-64) name the list node's next and prev pointers (0x08,
# 0x0c) and align the packets at 0x10 to 16 in 64-bit, as the views in the repository do; the 32-bit layout is the
# same (the pointers are 4 bytes where the header's bytes were, the marker 1-aligned).
_M64_A10 = 'char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));'
_M64_HEAD = 'void *dw2_p8[2];' + _M64_A10
_M64_RAMBU_TYPES = (    # slot-B/types.h, which the rambuwa units include, with its Sheet so
    'typedef unsigned char B;\n'
    'typedef unsigned long long U64;\n'
    'typedef unsigned int Quad __attribute__((mode(TI)));\n'
    'typedef union Vector{float v[4];Quad quad;}Vector;\n'
    'typedef struct DrawRecord {B prefix[32];U64 primitive,texture;B tail[96];}DrawRecord;\n'
    'typedef struct Sheet {\n'
    ' B prefix[8];' + _M64_HEAD + 'DrawRecord records[2];B unused130[64];\n'
    ' Vector vertices[4],rotation;\n'
    ' float uv[4][2];Vector scale;\n'
    ' unsigned int unused1f0;unsigned short mode;B unused1f6[4];unsigned short phase;\n'
    ' B unused1fc[100];void(*update)(struct Sheet*);void(*draw)(struct Sheet*);\n'
    '}Sheet;\n'
    'extern Sheet*getList(int);\n'
    'extern void set_sheet_obj(Sheet*,const Vector*,U64,int,float,float);\n'
    'extern void set_rambuWA(Sheet*),draw_sheet(Sheet*);\n')
_M64_CHARGE = [(' unsigned char header[16];struct Packet packet[2];',
                ' unsigned char header[8];' + _M64_HEAD + 'struct Packet packet[2];'),
               ('typedef char SheetSize[sizeof(struct Sheet)==624?1:-1];',
                'typedef char SheetSize[sizeof(struct Sheet)==(sizeof(void *)==8?0x280:624)?1:-1];')]
_M64_GURD = [(' unsigned char first[16];Env env[2];', ' unsigned char first[8];' + _M64_HEAD + 'Env env[2];')]
_M64_E410 = [(' char prefix[0x10];SheetPacket packets[2];', ' char prefix[8];' + _M64_HEAD + 'SheetPacket packets[2];')]
_M64_E412 = [(' char prefix[16];Packet packets[2];', ' char prefix[8];' + _M64_HEAD + 'Packet packets[2];')]
_M64_RAMBU = [('#include "types.h"', _M64_RAMBU_TYPES)]
for _name, _pairs in {
        'charge_splitparams.c': _M64_CHARGE, 'charge_part_splitparams.c': _M64_CHARGE,
        'A407_helper_order.c': _M64_CHARGE,
        'init_gurd.c': _M64_GURD, 'init_hajiki.c': _M64_GURD,
        'fire_smoke.c': [('typedef struct{char pad0[0x160];Vector position;',
                          'typedef struct{char pad0[8];' + _M64_HEAD + 'char dw2_pad0_10[0x150];Vector position;')],
        'E410_vertices.c': _M64_E410, 'E411_vertices.c': _M64_E410,
        'E412_splitparams.c': _M64_E412, 'E413_stores.c': _M64_E412, 'E414_natural.c': _M64_E412,
        'C364_lensflare.c': [(' char pad0[0x160];float position[4];',
                              ' char pad0[8];' + _M64_HEAD + 'char dw2_pad0_10[0x150];float position[4];')],
        'C368_hexpoli.c': [(' char pad0[0x10];Packet packet[2];', ' char pad0[8];' + _M64_HEAD + 'Packet packet[2];')],
        'csel_poli_index.c': [('struct Sheet {char prefix[48];',
                               'struct Sheet {char prefix[8];' + _M64_HEAD + 'char dw2_prefix_10[32];')],
        'rambuwa0_tail01.c': _M64_RAMBU, 'rambuwa1_schedule07.c': _M64_RAMBU, 'rambuwa2_family.c': _M64_RAMBU,
        'rambuwa3_family.c': _M64_RAMBU,
        # the battle unit (0x250; 0x280 on x86-64: pointers at 0x70-0x88, 0x1fc, 0x21c, 16-aligned from 0x90) and
        # its group (0x14e0; 0x16a0: nine units, a pointer at 0x14dc), as unit_algo_one.c's Unit and UnitGroup
        'shift_same_lifetimes.c': [
            (' char p2[0xc];unsigned char team;char p3[0x27];unsigned *status;',
             ' char p2[0xc];unsigned char team;char p3[0x23];void *dw2_p70;unsigned *status;'),
            (' char p4[0x10];Mount *mount;short action;char p5[6];float angle;',
             ' void *dw2_p78[4];Mount *mount;short action;char p5[2];' + _M64_A10.replace('a10', 'a90')
             + 'char dw2_p5_90[4];float angle;')],
        'set_damage_effects.c': [
            (' unsigned char prefix[0x24];int *flags;unsigned char gap28[0x150-0x28];Vector position;',
             ' unsigned char prefix[0x20];void *dw2_p70;int *flags;void *dw2_p78[5];unsigned char dw2_gap3c[4];'
             + _M64_A10.replace('a10', 'a40') + 'unsigned char gap28[0x150-0x40];Vector position;'),
            ('unsigned char gap191[0x1c0-0x191];float damage;',
             'unsigned char gap191[0x1ac-0x191];void *dw2_p1fc;unsigned char dw2_gap1b0[0x1c0-0x1b0];float damage;')],
        'player_move_pointer.c': [
            (' unsigned char prefix[0x90];',
             ' unsigned char prefix[0x70];void *dw2_p70[7];unsigned char dw2_8c[4];' + _M64_A10.replace('a10', 'a90')),
            (' unsigned char tail[0x14e0-0xb0];',
             ' unsigned char dw2_b0[0x1fc-0xb0];void *dw2_p1fc;unsigned char dw2_200[0x1c];void *dw2_p21c;'
             'unsigned char dw2_220[0x30];\n'
             ' struct { unsigned char a[0x70];void *p70[7];unsigned char a8c[4];' + _M64_A10.replace('a10', 'a90')
             + 'unsigned char a90[0x1fc-0x90];void *p1fc;unsigned char a200[0x1c];void *p21c;unsigned char a220[0x30]; }'
             ' dw2_units[8];\n'
             ' unsigned char dw2_14d0[0xc];void *dw2_p14dc;')],
        'battle_archer_direct.c': [
            ('char pad5[44];U*status;char pad6[20];short distance;char pad7[6];float desiredHeading;',
             'char pad5[40];void*dw2_p70;U*status;void*dw2_p78[5];short distance;char pad7[2];'
             + _M64_A10.replace('a10', 'a90') + 'char dw2_pad7_90[4];float desiredHeading;'),
            ('char pad11[48];float aimPitch',
             'char pad11[0xc];void*dw2_p1fc;char dw2_pad11_200[0x1c];void*dw2_p21c;float aimPitch'),
            ('typedef struct Army656{char pad[5340];Leader656*leader;}Army656;',
             'typedef struct Army656{char pad[sizeof(void *)==8?0x1690:5340];Leader656*leader;'
             'char dw2_tail[sizeof(void *)==8?8:0];}Army656;')],
}.items():
    PC_SDK_PATCH.setdefault(_name, []).extend(_pairs)


def sdk_copy(unit):
    """SDK-assisted units build from a copy whose sdk_*.h includes read ee_macros.h (verify_all.build);
    the PC compile does the same. Returns the path to compile (the source itself for other units)."""
    import os, tempfile
    src = Path(unit['source'])
    if unit['build'].get('tool') != 'sdk':
        return src
    lines = src.read_text(errors='replace').splitlines(keepends=True)
    out = ''.join('#include "ee_macros.h"\n' if (verify_all.SDK_INCLUDE.match(l) and
                  os.path.basename(verify_all.SDK_INCLUDE.match(l).group(1)).startswith('sdk_')) else l for l in lines)
    for name, pairs in PC_SDK_PATCH.items():
        if src.name == name:
            for old, new in pairs:
                if out.count(old) != 1:
                    raise SystemExit(f'pc_syntax: {name}: the text of a PC patch is not there once: {old[:60]}')
                out = out.replace(old, new)
            out = '#include "mods.h"\n' + out
    # One folder per unit and text, reused by every build (a fresh mkdtemp per compile left 70,000 folders on the
    # guest by 2026-12-03); written through a rename, so builds side by side never see half a file.
    import hashlib
    d = Path(tempfile.gettempdir()) / ('pc_sdk_' + hashlib.sha1((str(src) + '\0' + out).encode('utf-8', 'replace')).hexdigest()[:16])
    d.mkdir(exist_ok=True)
    p = d / src.name
    if not p.exists() or p.read_text(errors='replace') != out:
        t = d / (src.name + '.%d.tmp' % os.getpid())
        t.write_text(out)
        os.replace(t, p)
    return p


def compile_with_model(cmd, cxx, compiler='2.9-ee-991111', statics=None):
    """Preprocess with the host compiler, apply the EE data model (pc_model.rewrite: 64-bit long), then compile
    the rewritten text with -malign-double (8-byte members 8-aligned, as on the EE)."""
    import tempfile
    import pc_model
    lang = 'c++' if cxx else 'c'
    mode_end = cmd.index('-w')
    pre = cmd[:2] + ['-E'] + cmd[mode_end:]
    r = subprocess.run(pre, capture_output=True, text=True, cwd=str(ROOT))
    if r.returncode:
        return r
    with tempfile.NamedTemporaryFile('w', suffix='.ii' if cxx else '.i', delete=False, encoding='latin1') as f:
        text = pc_model.rewrite(r.stdout, compiler, cxx)
        if statics:
            import pc_statics       # `static` variables that are one shared object on the PS2
            try:
                text, got = pc_statics.rewrite(text, statics, cxx)
            except ValueError as e:
                r.returncode, r.stderr = 1, str(e)
                return r
            r.statics = got
        if cxx and 'mingw32' in cmd[0]:
            # The Windows program (tools/pc_port/pc_win.py): MinGW's g++ makes every function of a file that says
            # `#pragma interface` a linkonce copy emitted only where it is used, so a unit's own definitions
            # vanished. Without the pragma they are emitted as on Linux (the inline ones each unit may still emit
            # are linkonce copies: pc_win.py keeps the program's own definition).
            text = re.sub(r'(?m)^[ \t]*#[ \t]*pragma[ \t]+interface\b.*$', '', text)
        if cxx:
            import cxx_virtual      # GCC 2.9's object model for the units that say `virtual`
            try:
                text = cxx_virtual.rewrite(text)
            except ValueError as e:
                r.returncode, r.stderr = 1, str(e)
                return r
        f.write(text)
        name = f.name
    # (the -mabi, -mno-ms-bitfields, -mincoming-stack-boundary and -Wa flags: the Windows program's, pc_win.py)
    std = [x for x in cmd if x.startswith(('-std=', '-f', '-msse', '-mfpmath=', '-mabi=', '-mno-ms-bitfields',
                                           '-mincoming-stack-boundary=', '-Wa,')) or x == '-g']
    comp = cmd[:mode_end] + ['-w', '-malign-double', '-x', 'c++-cpp-output' if cxx else 'cpp-output'] + std + [name]
    r2 = subprocess.run(comp, capture_output=True, text=True, cwd=str(ROOT))
    Path(name).unlink()
    r2.statics = getattr(r, 'statics', set())
    return r2


def run_one(item, args):
    unit = item['unit']
    src = sdk_copy(unit)
    if src != Path(unit['source']):
        unit = dict(unit, source=src, build=dict(unit['build'], include=list(unit['build'].get('include', [])) +
                                                     [str(Path(item['unit']['source']).parent)]))
    cmd, cxx = command(unit, args)
    if getattr(args, 'model', True):
        import pc_model
        r = compile_with_model(cmd, cxx, pc_model.compiler_of(unit['build'].get('args')))
    else:
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT))
    errs = [l for l in r.stderr.splitlines() if ': error:' in l or ': fatal error:' in l]
    # Assembler diagnostics (inline MIPS assembly reaching the x86 assembler) look like "file.s:12: Error: ..."
    errs += ['asm: ' + l.split(': Error: ', 1)[1] for l in r.stderr.splitlines() if ': Error: ' in l]
    src = Path(item['unit']['source'])
    return dict(unit=item['unit']['id'], source=str(src.relative_to(ROOT)) if src.is_relative_to(ROOT) else str(src),
                group=item['group'], language='c++' if cxx else 'c', status='ok' if r.returncode == 0 else 'error',
                errors=len(errs), first=[e.split(': error: ', 1)[-1].split(': fatal error: ', 1)[-1][:200] for e in errs[:3]])


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', required=True)
    ap.add_argument('--jobs', type=int, default=12)
    ap.add_argument('--cc', default='gcc')
    ap.add_argument('--cxx', default='g++')
    ap.add_argument('--region', default='jp')
    ap.add_argument('--group', action='append')
    ap.add_argument('--data', action='store_true', help='also every src/**/_data.c')
    ap.add_argument('--extra-flag', action='append')
    ap.add_argument('--no-model', dest='model', action='store_false',
                    help='compile as the host sees the source (32-bit long, 4-aligned 8-byte members)')
    ap.add_argument('--compile', action='store_true',
                    help='compile to a discarded 32-bit x86 object (-c -O1) instead of -fsyntax-only')
    a = ap.parse_args()
    groups = a.group or ['game_c', 'game_cpp']
    items = units_for(groups, a.region)
    if a.data:
        for p in sorted((ROOT / 'src').rglob('_data.c')):
            side = json.loads(p.with_name('_data.unit.json').read_text())
            items.append(dict(unit=dict(id='data:' + str(p.relative_to(ROOT)), source=p, build=dict(args=side.get('compile', []))),
                              group='data', functions=[]))
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(lambda i: run_one(i, a), items))
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    (out / 'summary.json').write_text(json.dumps(dict(groups=groups, region=a.region, units=res), indent=1) + '\n')
    by = collections.Counter((r['group'], r['language'], r['status']) for r in res)
    print('units:', len(res))
    for k, v in sorted(by.items()):
        print(' ', k, v)
    kinds = collections.Counter()
    for r in res:
        for f in r['first'][:1]:
            kinds[kind(f)] += 1
    print('first-error kinds:', dict(kinds.most_common()))
    msgs = collections.Counter(re.sub(r"'[^']*'", "'X'", f) for r in res for f in r['first'][:1])
    for m, n in msgs.most_common(15):
        print(f'  {n:5} {m}')


if __name__ == '__main__':
    main()
