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
        # CreateViewingMatrix: the particle's billboard corners after its list node (035_particle.h VuPart,
        # slot_B_particlesend_v2's Part: matrix0 + 16), 0x10 later on x86-64
        'C342_viewing.c': [('typedef struct ViewPart342 {unsigned char prefix[0xa00];',
                            'typedef struct ViewPart342 {unsigned char prefix[8];' + _M64_HEAD
                            + 'unsigned char dw2_prefix_10[0x9f0];')],
        'C364_lensflare.c': [(' char pad0[0x160];float position[4];',
                              ' char pad0[8];' + _M64_HEAD + 'char dw2_pad0_10[0x150];float position[4];')],
        'C368_hexpoli.c': [(' char pad0[0x10];Packet packet[2];', ' char pad0[8];' + _M64_HEAD + 'Packet packet[2];')],
        'csel_poli_index.c': [('struct Sheet {char prefix[48];',
                               'struct Sheet {char prefix[8];' + _M64_HEAD + 'char dw2_prefix_10[32];')],
        'rambuwa0_tail01.c': _M64_RAMBU, 'rambuwa1_schedule07.c': _M64_RAMBU, 'rambuwa2_family.c': _M64_RAMBU,
        'rambuwa3_family.c': _M64_RAMBU,
        # the battle unit (0x250; 0x290 on x86-64: pointers at 0x70-0x88, 0x110-0x118 (its motion frame's GsCoord),
        # 0x1fc, 0x21c, 16-aligned from 0x90 and 0x120) and its group (0x14e0; 0x1730: nine units, a pointer at
        # 0x14dc), as unit_algo_one.c's Unit and UnitGroup
        'shift_same_lifetimes.c': [
            # the rider's horse is a frame (021_frame.h): its motion at 0x3c, 0x58 on x86-64 (rotate_to_target_cavarly.c)
            ('typedef struct {char p[0x3c];unsigned short action;} Mount;',
             'typedef struct {char p[sizeof(void *)==8?0x58:0x3c];unsigned short action;} Mount;'),
            (' char p2[0xc];unsigned char team;char p3[0x27];unsigned *status;',
             ' char p2[0xc];unsigned char team;char p3[0x23];void *dw2_p70;unsigned *status;'),
            (' char p4[0x10];Mount *mount;short action;char p5[6];float angle;',
             ' void *dw2_p78[4];Mount *mount;short action;char p5[2];' + _M64_A10.replace('a10', 'a90')
             + 'char dw2_p5_90[4];float angle;'),
            ('char p6[0x108];float position[4];',
             'char p6[0x110-0x98];void *dw2_p110[3];char dw2_p6_11c[4];' + _M64_A10.replace('a10', 'a120')
             + 'char dw2_p6_120[0x1a0-0x120];' + _M64_A10.replace('a10', 'a1a0') + 'float position[4];')],
        'set_damage_effects.c': [
            (' unsigned char prefix[0x24];int *flags;unsigned char gap28[0x150-0x28];Vector position;',
             ' unsigned char prefix[0x20];void *dw2_p70;int *flags;void *dw2_p78[5];unsigned char dw2_gap3c[4];'
             + _M64_A10.replace('a10', 'a40') + 'unsigned char gap28[0xc0-0x40];void *dw2_pc0[3];'
             'unsigned char dw2_gapcc[4];' + _M64_A10.replace('a10', 'ad0')
             + 'unsigned char dw2_gapd0[0x150-0xd0];Vector position;'),
            ('unsigned char gap191[0x1c0-0x191];float damage;',
             'unsigned char gap191[0x1ac-0x191];void *dw2_p1fc;unsigned char dw2_gap1b0[0x1c0-0x1b0];float damage;')],
        'player_move_pointer.c': [
            (' unsigned char prefix[0x90];',
             ' unsigned char prefix[0x70];void *dw2_p70[7];unsigned char dw2_8c[4];' + _M64_A10.replace('a10', 'a90')),
            (' unsigned char tail[0x14e0-0xb0];',
             ' unsigned char dw2_b0[0x110-0xb0];void *dw2_p110[3];unsigned char dw2_11c[4];'
             + _M64_A10.replace('a10', 'a120') + 'unsigned char dw2_120[0x1fc-0x120];'
             'void *dw2_p1fc;unsigned char dw2_200[0x1c];void *dw2_p21c;'
             'unsigned char dw2_220[0x30];\n'
             ' struct { unsigned char a[0x70];void *p70[7];unsigned char a8c[4];' + _M64_A10.replace('a10', 'a90')
             + 'unsigned char a90[0x110-0x90];void *p110[3];unsigned char a11c[4];' + _M64_A10.replace('a10', 'a120')
             + 'unsigned char a120[0x1fc-0x120];void *p1fc;unsigned char a200[0x1c];void *p21c;unsigned char a220[0x30]; }'
             ' dw2_units[8];\n'
             ' unsigned char dw2_14d0[0xc];void *dw2_p14dc;')],
        'battle_archer_direct.c': [
            ('char pad5[44];U*status;char pad6[20];short distance;char pad7[6];float desiredHeading;',
             'char pad5[40];void*dw2_p70;U*status;void*dw2_p78[5];short distance;char pad7[2];'
             + _M64_A10.replace('a10', 'a90') + 'char dw2_pad7_90[4];float desiredHeading;'),
            ('char pad8[264];float position[4];',
             'char pad8[0x110-0x98];void*dw2_p110[3];char dw2_pad8_11c[4];' + _M64_A10.replace('a10', 'a120')
             + 'char dw2_pad8_120[0x1a0-0x120];' + _M64_A10.replace('a10', 'a1a0') + 'float position[4];'),
            ('char pad11[48];float aimPitch',
             'char pad11[0xc];void*dw2_p1fc;char dw2_pad11_200[0x1c];void*dw2_p21c;float aimPitch'),
            ('typedef struct Army656{char pad[5340];Leader656*leader;}Army656;',
             'typedef struct Army656{char pad[sizeof(void *)==8?0x1720:5340];Leader656*leader;'
             'char dw2_tail[sizeof(void *)==8?8:0];}Army656;')],
}.items():
    PC_SDK_PATCH.setdefault(_name, []).extend(_pairs)

# Native plan Step 9, 64-bit (lane native-m64-types, run 4): the effect lists' objects (include/dw2_listobj.h) in the
# SDK-assisted units: every object's list node names its next and prev pointers (0x08, 0x0c) and its data starts
# 16-aligned at 0x20 in 64-bit; a cont-list object's callback is at 0x80 (12 bytes of room in 64-bit before it where
# its kind has no pointers at 0x5c/0x60); a splash sheet's pointer at 0x250 is named and the 4 unused bytes after it
# are not kept in 64-bit. The 32-bit layouts are the same (the markers and the room are empty, the pointers 4 bytes
# where the header's bytes were). A unit whose view is in an included header (slot-E's E423/E425/E432_types.h,
# slot-D's hit/mark_order_types.h) gets the header's text, so changed, in place of its #include (the PC copy only).
_M64_P64 = 'char dw2_pad64[__SIZEOF_POINTER__ == 8 ? 12 : 0];'
_M64_SPLASH_TYPES = (    # slot-E/E423_types.h
    'typedef unsigned long long EffectTexture;\n'
    'typedef struct EffectVector {float v[4];} EffectVector __attribute__((aligned(16)));\n'
    'typedef struct SplashSource {unsigned char prefix[0x30];EffectVector direction,position;} SplashSource;\n'
    'typedef struct SplashSheet {\n'
    ' unsigned char prefix[0x160];EffectVector position;\n'
    ' unsigned char gap170[0x48];float rotation;\n'
    ' unsigned char gap1bc[0x34];unsigned short state;\n'
    ' unsigned char gap1f2[10];unsigned short life,fade_count,unused200,mode;\n'
    ' unsigned short frame,start,end,delay,tick,width,height;\n'
    ' unsigned char gap212[14];EffectVector velocity,parameters,direction;\n'
    ' unsigned char gap250[8];float height_override;unsigned char gap25c[4];\n'
    ' void(*update)(struct SplashSheet*),(*draw)(struct SplashSheet*);\n'
    '} SplashSheet;\n'
    'extern SplashSheet *getList(int);\n'
    'extern void set_sheet_obj(SplashSheet*,EffectVector*,float,float,EffectTexture,unsigned short);\n'
    'extern void set_fog_sheet_obj(SplashSheet*),Setsheet_objST(SplashSheet*);\n'
    'extern void sceVu0Normalize(EffectVector*,const EffectVector*),sceVu0ScaleVector(EffectVector*,const EffectVector*,float);\n'
    'extern int rand(void);\n'
    'extern EffectTexture SMOKE1_TEX;\n'
    'extern void ExecSplashFallsSmokeRise(SplashSheet*);\n')
_M64_E425_TYPES = _M64_SPLASH_TYPES.replace(    # slot-E/E425_types.h
    ' unsigned char gap1bc[0x34];unsigned short state;\n unsigned char gap1f2[10];',
    ' unsigned char gap1bc[0x24];EffectVector scale;unsigned short state;\n'
    ' unsigned char gap1f2[4];unsigned short alpha;unsigned char gap1f8[4];')
_M64_E432_TYPES = _M64_SPLASH_TYPES.replace(    # slot-E/E432_types.h
    'typedef struct SplashSource {unsigned char prefix[0x30];EffectVector direction,position;}',
    'typedef struct SplashSource {unsigned char prefix[0x20];EffectVector base,direction,position;}').replace(
    ' unsigned char gap1f2[10];', ' unsigned short state2;unsigned char gap1f4[8];')


def _m64_splash(text):
    return (text.replace('SplashSource {unsigned char prefix[0x30];',
                         'SplashSource {unsigned char prefix[8];' + _M64_HEAD + 'unsigned char dw2_prefix10[0x20];')
            .replace('SplashSource {unsigned char prefix[0x20];',
                     'SplashSource {unsigned char prefix[8];' + _M64_HEAD + 'unsigned char dw2_prefix10[0x10];')
            .replace(' unsigned char prefix[0x160];EffectVector position;',
                     ' unsigned char prefix[8];' + _M64_HEAD + 'unsigned char dw2_prefix10[0x150];EffectVector position;')
            .replace(' unsigned char gap250[8];float height_override;',
                     ' void *dw2_p250;unsigned char dw2_gap254[__SIZEOF_POINTER__ == 8 ? 0 : 4];float height_override;'))


_M64_ORDER_TYPES = (    # slot-D/mark_order_types.h; hit_order_types.h is it with state[17], extra[14] and four lines more
    'typedef unsigned int u32;\n'
    'typedef unsigned long long u64;\n'
    'typedef unsigned int u128 __attribute__((mode(TI)));\n'
    'typedef union Vector679 {u128 bits;float v[4];} Vector679;\n'
    'struct Vertex679 {u64 st;u32 color;float q;u64 xyz;};\n'
    'struct Packet679 {u32 vif[4];u64 tag[2],prim,texture;struct Vertex679 vertex[4];};\n'
    'struct Clamp679 {u32 vif[4];u64 registers[4];};\n'
    'struct Sheet679 {\n'
    ' unsigned char header[16];\n'
    ' struct Packet679 packet[2];\n'
    ' struct Clamp679 clamp;\n'
    ' Vector679 position;\n'
    ' float corner[4][4];\n'
    ' Vector679 rotation;\n'
    ' float uv[8],scale[4];\n'
    ' unsigned short state[16];\n'
    ' unsigned char extra[16];\n'
    ' Vector679 anchor;\n'
    ' unsigned char extra2[32];\n'
    ' float phase;\n'
    ' unsigned char extra3[12];\n'
    ' void (*update)(struct Sheet679 *);\n'
    ' void (*draw)(struct Sheet679 *);\n'
    '};\n'
    'extern struct Sheet679 *getList(int);\n'
    'extern u64 PIYO_TEX;\n'
    'extern void set_sheet_obj(struct Sheet679*,const Vector679*,u64,unsigned short,float,float);\n'
    'extern void draw_sheet(struct Sheet679*),set_markpoint(struct Sheet679*),set_piyo(struct Sheet679*);\n'
    'extern void GetViewRot(Vector679*);\n'
    'extern int rand(void);\n'
    'static __inline__ void SetAlpha680(struct Sheet679 *sheet)\n'
    '{\n'
    ' unsigned int i=0;\n'
    ' struct Packet679 *packet=sheet->packet;\n'
    ' for(;i<2;i++,packet++){\n'
    '  if(packet->texture)packet->prim=636;\n'
    '  else packet->prim=620;\n'
    ' }\n'
    '}\n'
    'static __inline__ void SetPiyoUV680(struct Sheet679 *sheet)\n'
    '{\n'
    ' sheet->uv[0]=0.001953125f;sheet->uv[1]=0.126953125f;\n'
    ' sheet->uv[2]=0.001953125f;sheet->uv[3]=0.248046875f;\n'
    ' sheet->uv[4]=0.123046875f;sheet->uv[5]=0.126953125f;\n'
    ' sheet->uv[6]=0.123046875f;sheet->uv[7]=0.248046875f;\n'
    '}\n')
_M64_HIT_TYPES = _M64_ORDER_TYPES.replace(' unsigned short state[16];\n unsigned char extra[16];\n',
                                          ' unsigned short state[17];\n unsigned char extra[14];\n') + (
    'extern u64 HIT_TEX;\n'
    'extern void set_hit(struct Sheet679*);\n'
    'extern void init_hit_vu1_part(const Vector679*,Vector679*);\n'
    'extern void sceVu0Normalize(Vector679*,const Vector679*),sceVu0ScaleVector(Vector679*,const Vector679*,float);\n')
_M64_EVENT_TYPES = (    # slot-E/event_vu_types.h
    'typedef unsigned short EventU16;\n'
    'typedef struct EventSheet {\n'
    ' unsigned char prefix[0x160];float position[4];\n'
    ' unsigned char gap170[0x86];EventU16 alpha;\n'
    ' unsigned char gap1f8[4];EventU16 life,fade_start,unused200,limit;\n'
    ' unsigned char gap204[0x1c];float velocity[4];\n'
    '} EventSheet;\n'
    'extern int g_bEventNow;\n'
    'extern void UnlinkList(EventSheet*);\n')
_M64_EVENT_EXT = (    # slot-E/event_vu_extended.h (E421_types.h is it with g_IsStgEfctEvent(EventEffect*))
    'typedef struct EventVector {float v[4];} EventVector;\n'
    'typedef struct EventModel {unsigned char prefix[28];unsigned int flags;EventVector position;} EventModel;\n'
    'typedef struct EventManager {unsigned char prefix[0x6d0];int type;} EventManager;\n'
    'typedef struct EventEffect {\n'
    ' unsigned char prefix[0x160];EventVector position;\n'
    ' unsigned char gap170[0x8c];unsigned short life,fade_count,unused200,mode;\n'
    ' unsigned short frame,start,end,delay,tick,width,height;\n'
    ' unsigned char gap212[14];EventVector velocity,parameters,direction;\n'
    ' EventModel *target;\n'
    '} EventEffect;\n'
    'extern int g_bEventNow;\n'
    'extern int g_IsStgEfctEvent(void);\n'
    'extern EventManager *g_EventGetManagerPtr(void);\n'
    'extern void UnlinkList(EventEffect*),Setsheet_objST(EventEffect*);\n'
    'extern void GetViewPos(EventVector*),GetViewAtp(EventVector*);\n'
    'extern void sceVu0Normalize(EventVector*,const EventVector*);\n'
    'extern void sceVu0ScaleVector(EventVector*,const EventVector*,float);\n'
    'extern void *g_pFogStage;\n')
_M64_E421_TYPES = _M64_EVENT_EXT.replace('g_IsStgEfctEvent(void)', 'g_IsStgEfctEvent(EventEffect*)')
_M64_E422_TYPES = _M64_EVENT_EXT.replace(    # slot-E/E422_types.h
    'typedef struct EventVector {float v[4];} EventVector;',
    'typedef struct EventVector {float v[4];} EventVector __attribute__((aligned(16)));').replace(
    ' unsigned char gap170[0x8c];unsigned short life,',
    ' unsigned char gap170[0x86];unsigned short alpha;unsigned char gap1f8[4];unsigned short life,')


def _m64_event(text):
    """the event effects' sheet and its target, a game object (058_mobcon.h's Gobj: prev, next and pobj pointers,
    its flags at 0x1c and position at 0x20 at 0x28 and 0x30 on x86-64)"""
    return (text.replace('typedef struct EventModel {unsigned char prefix[28];unsigned int flags;EventVector position;}',
                         'typedef struct EventModel {void *dw2_prev,*dw2_next,*dw2_pobj;unsigned char prefix[16];'
                         'unsigned int flags;' + _M64_A10.replace('a10', 'a20') + 'EventVector position;}')
            .replace(' unsigned char prefix[0x160];EventVector position;',
                     ' unsigned char prefix[8];' + _M64_HEAD + 'unsigned char dw2_prefix10[0x150];EventVector position;')
            .replace(' unsigned char prefix[0x160];float position[4];',
                     ' unsigned char prefix[8];' + _M64_HEAD + 'unsigned char dw2_prefix10[0x150];float position[4];')
            # (the event manager, 059_evefunc.h's MotEveData: its kind at 0x7e8 on x86-64, after its pointers)
            .replace('typedef struct EventManager {unsigned char prefix[0x6d0];int type;} EventManager;',
                     'typedef struct EventManager {unsigned char prefix[__SIZEOF_POINTER__ == 8 ? 0x7e8 : 0x6d0];'
                     'int type;} EventManager;'))


_M64_SHEET679 = (' unsigned char header[16];\n struct Packet679 packet[2];',
                 ' unsigned char header[8];' + _M64_HEAD + '\n struct Packet679 packet[2];')
_M64_RAMBU_EFFECT = [(' unsigned char header[16];\n unsigned short active,variant;',
                      ' unsigned char header[8];' + _M64_HEAD + '\n unsigned short active,variant;'),
                     (' unsigned char parameters[52];\n void (*update)(struct RambuEffect *);',
                      ' unsigned char parameters[52];' + _M64_P64 + '\n void (*update)(struct RambuEffect *);')]
for _name, _pairs in {
        'E423_splashinit.c': [('#include "E423_types.h"', _m64_splash(_M64_SPLASH_TYPES))],
        'E432_fallslife.c': [('#include "E432_types.h"', _m64_splash(_M64_E432_TYPES))],
        'E425_smoke0.c': [('#include "E425_types.h"', _m64_splash(_M64_E425_TYPES))],
        'E439_riseorder.c': [('#include "E425_types.h"', _m64_splash(_M64_E425_TYPES))],
        **{name: [('#include "event_vu_types.h"', _m64_event(_M64_EVENT_TYPES))]
           for name in ('E416_dust.c', 'E417_foglife.c', 'E418_smoke.c')},
        **{name: [('#include "event_vu_extended.h"', _m64_event(_M64_EVENT_EXT))]
           for name in ('E419_fireone.c', 'E420_fogsheet.c')},
        'E421_context.c': [('#include "E421_types.h"', _m64_event(_M64_E421_TYPES))],
        'E422_blast.c': [('#include "E422_types.h"', _m64_event(_M64_E422_TYPES))],
        'hit_fields.c': [('#include "hit_order_types.h"', _M64_HIT_TYPES.replace(*_M64_SHEET679))],
        'mark_order.c': [('#include "mark_order_types.h"', _M64_ORDER_TYPES.replace(*_M64_SHEET679))],
        'piyo_order.c': [('#include "mark_order_types.h"', _M64_ORDER_TYPES.replace(*_M64_SHEET679))],
        'kiri_p1230.c': [_M64_SHEET679],
        'E444_windpointers.c': [('typedef struct WindSheet {char prefix[16];SheetPacket packets[2];',
                                 'typedef struct WindSheet {char prefix[8];' + _M64_HEAD + 'SheetPacket packets[2];')],
        'fireship_splitparams.c': [
            ('typedef struct ShipObject{unsigned char prefix[0x5c];ShipList*list;}ShipObject;',
             'typedef struct ShipObject{unsigned char prefix[8];' + _M64_HEAD
             + 'unsigned char dw2_prefix10[0x4c];ShipList*list;}ShipObject;'),
            (' unsigned char prefix[0x1b8];unsigned state;',
             ' unsigned char prefix[8];' + _M64_HEAD + 'unsigned char dw2_prefix10[0x1a8];unsigned state;')],
        'E429_stopblastscope.c': [
            ('typedef struct BlastEvent {unsigned char prefix[16];unsigned short counter,mode;unsigned char gap14[12];'
             'BlastVector position;unsigned char gap30[52];void(*update)(struct BlastEvent*,int);} BlastEvent;',
             'typedef struct BlastEvent {unsigned char prefix[8];' + _M64_HEAD + 'unsigned short counter,mode;'
             'unsigned char gap14[12];BlastVector position;unsigned char gap30[52];' + _M64_P64
             + 'void(*update)(struct BlastEvent*,int);} BlastEvent;')],
        'effect_rambu_locals.c': [
            ('typedef struct Effect {unsigned char p[16];unsigned short active,color;unsigned char p2[12];Q pos;'
             'unsigned char p3[52];void(*update)(struct Effect*);}Effect;',
             'typedef struct Effect {unsigned char p[8];' + _M64_HEAD + 'unsigned short active,color;'
             'unsigned char p2[12];Q pos;unsigned char p3[52];' + _M64_P64 + 'void(*update)(struct Effect*);}Effect;')],
        'A400_snapshot_wide.c': [   # the event robot's reference position (0x1b0) at 0x1e0 on x86-64
            ('struct SmokeObject { unsigned char prefix[16]; unsigned short timer; };',
             'struct SmokeObject { unsigned char prefix[8]; ' + _M64_HEAD + ' unsigned short timer; };'),
            ('struct EventObject { unsigned char prefix[432]; Vector position; };',
             'struct EventObject { unsigned char prefix[8]; ' + _M64_HEAD
             + ' unsigned char dw2_prefix10[0x70]; void *dw2_p80[7]; unsigned char dw2_9c[4];'
             + _M64_A10.replace('a10', 'aa0') + ' unsigned char dw2_a0[0x1b0-0xa0]; Vector position; };')],
        **{name: [('typedef struct Sheet325 {\n unsigned char prefix[0x160];',
                   'typedef struct Sheet325 {\n unsigned char prefix[8];' + _M64_HEAD
                   + 'unsigned char dw2_prefix10[0x150];')]
           for name in ('C327_smoke.c', 'C328_hit.c', 'C329_typedef.c', 'C330_sibuki_aligned.c', 'C335_chargeincrement.c',
                        'C338_partnew.c', 'C340_kiri.c', 'C341_ramsmo.c', 'C343_gurd.c', 'C344_efsmoke.c')},
        'C287_sdk.c': _M64_RAMBU_EFFECT, 'C293_light.c': _M64_RAMBU_EFFECT,
        'C288_sdk.c': _M64_RAMBU_EFFECT + [(' unsigned char header[16];\n SheetEnvironment environment[2];',
                                            ' unsigned char header[8];' + _M64_HEAD
                                            + '\n SheetEnvironment environment[2];')],
}.items():
    PC_SDK_PATCH.setdefault(_name, []).extend(_pairs)

# Native plan Step 9, 64-bit (lane native-m64-run): the weather sheet (_psSheetObj, a sheet-list object) in the snow
# and rain units: its list node's pointers named, its data 16-aligned at 0x20 on x86-64, as the units in the
# repository have it (slot_E216's _ChangeWeather, slot_D52, _SetAllSnowObjDir, ...).
for _name in ('E440_snowhelper.c', 'E441_rain.c', 'E442_heavyorder.c'):
    PC_SDK_PATCH.setdefault(_name, []).append(
        ('typedef struct SnowSheet {unsigned char prefix[0x160];',
         'typedef struct SnowSheet {unsigned char prefix[8];' + _M64_HEAD + 'unsigned char dw2_prefix10[0x150];'))

# Native plan Step 9, 64-bit (lane native-m64-run): the C library's size_t as `__SIZE_TYPE__` in the units' own
# declarations (an `unsigned int` size leaves the upper half of the register undefined on x86-64; the same type on
# i386), as tools/pc_port/m64_size_decls.py does for the units in the repository.
for _name, _pairs in {
        'E440_snowhelper.c': [('extern void *memset(void*,int,unsigned);', 'extern void *memset(void*,int,__SIZE_TYPE__);')],
        'E441_rain.c': [('extern void *memset(void*,int,unsigned);', 'extern void *memset(void*,int,__SIZE_TYPE__);')],
        'E442_heavyorder.c': [('extern void *memset(void*,int,unsigned);', 'extern void *memset(void*,int,__SIZE_TYPE__);')],
        'C344_efsmoke.c': [('extern void *memset(void *,int,unsigned int);', 'extern void *memset(void *,int,__SIZE_TYPE__);')],
        'A400_snapshot_wide.c': [('extern void *memset(void *,int,unsigned int);',
                                  'extern void *memset(void *,int,__SIZE_TYPE__);')],
        # (and a pointer the call passes as 0 where the declaration said int: get_height2's ground out-pointer)
        'E434_fragmentradius.c': [('extern float get_height2(FragmentVector*,FragmentVector*,int,int);',
                                   'extern float get_height2(FragmentVector*,FragmentVector*,void*,int);'),
                                  # (the fragment's Gobject: its three pointers, alpha at 0x26, attr at 0x28)
                                  ('typedef struct FragmentModel {unsigned char prefix[26],alpha,pad1b;',
                                   'typedef struct FragmentModel {void *dw2_p0[3];unsigned char prefix[14],alpha,pad1b;')],
        # (a coordinate node, 009_gsfunc.h's GsCoord: its two world-matrix pointers and its parent 8 bytes, the node
        # 0xa0 bytes and 16-aligned on x86-64; the display model's pointers 0x10/0x14 before its unit at 0x18)
        **{name: [('char pad80[8];struct Coord *parent;unsigned char dirty;char tail[3];} Coord;',
                   'void *dw2_workm[2];struct Coord *parent;unsigned char dirty;char tail[3];'
                   'char dw2_tail[__SIZEOF_POINTER__ == 8 ? 4 : 0];} '
                   '__attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 4))) Coord;')]
           for name in ('C381_coordmatrix.c', 'C382_supermatrix.c')},
        'check_hit_part_frame.c': [
            ('typedef struct Part {unsigned char prefix[128];Matrix*matrix[2];unsigned char tail[8];}Part;',
             'typedef struct Part {unsigned char prefix[128];Matrix*matrix[2];void *dw2_parent;unsigned char tail[4];'
             'char dw2_tail[__SIZEOF_POINTER__ == 8 ? 4 : 0];} __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 4)))'
             'Part;')],
        'revise_motion_final.c': [
            ('typedef struct {char pad0[16];float x,y,z;char pad1[112];unsigned char dirty;} Bone;',
             'typedef struct {char pad0[16];float x,y,z;char pad1[112 + (__SIZEOF_POINTER__ == 8 ? 12 : 0)];'
             'unsigned char dirty;} __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 4))) Bone;'),
            ('typedef struct {char pad0[12];Bone *bone;char pad1[8];Unit *unit;} Object;',
             'typedef struct {char pad0[12];Bone *bone;void *dw2_p10[2];Unit *unit;} Object;'),
            # (the display model's actor, 021_frame.h Frame: its angle at 0x64 and position at 0x70 on x86-64, after
            # the pointers 0x20-0x38; 0x50 is the rider/horse pointer there)
            ('typedef struct {char pad0[0x44];float heading;char pad1[8];float x,y,z;} Unit;',
             'typedef struct {char pad0[__SIZEOF_POINTER__ == 8 ? 0x64 : 0x44];float heading;char pad1[8];float x,y,z;}'
             ' Unit;')],
        # (the horse, 034_horse.h's HorseInfo, a frame (021_frame.h Frame): its pointers at 0x20-0x38, 0x1ac and
        # its GsCoord's at 0xc0-0xc8 8 bytes, 16-aligned at 0x40 and 0xd0 on x86-64)
        'horse_normal_explicit_defaults.c': [
            ('char p2[4];unsigned *status;char p3[8];Motion *motion;\n'
             ' char p4[8];short action;char p5[6];float heading;char p6[8];float position[4];\n'
             ' char p7[240];',
             'void *dw2_p20;unsigned *status;char p3[0];void *dw2_p28[2];Motion *motion;\n'
             ' void *dw2_p34;void *dw2_p38;short action;char p5[2];' + _M64_A10.replace('a10', 'a40')
             + 'char dw2_p5_40[4];float heading;char p6[8];float position[4];\n'
             ' char p7[0xc0-0x60];void *dw2_pc0[3];char dw2_p7_cc[4];' + _M64_A10.replace('a10', 'ad0')
             + 'char dw2_p7_d0[0x150-0xd0];'),
            (' char p9[36];float desired;', ' char p9[20];void *dw2_p1ac;char dw2_p9_1b0[12];float desired;')],
        # (the cube's vertex addresses summed in a pointer-sized integer: m64_audit.py casts)
        'E430_normaloffset.c': [
            ('*a=(CrystalVector *)((unsigned int)(face->vertex[0] << 4)+(unsigned int)vertices);',
             '*a=(CrystalVector *)((unsigned int)(face->vertex[0] << 4)+(__UINTPTR_TYPE__)vertices);'),
            ('*b=(CrystalVector *)((unsigned int)(face->vertex[1] << 4)+(unsigned int)vertices);',
             '*b=(CrystalVector *)((unsigned int)(face->vertex[1] << 4)+(__UINTPTR_TYPE__)vertices);'),
            ('*c=(CrystalVector *)((unsigned int)(face->vertex[2] << 4)+(unsigned int)vertices);',
             '*c=(CrystalVector *)((unsigned int)(face->vertex[2] << 4)+(__UINTPTR_TYPE__)vertices);')],
        # (a field cell, fieldObj's element: eight pointers, 64 bytes on x86-64)
        'line_bounds_expr4.c': [
            ('typedef struct Cell {unsigned char prefix[24];LineHeader *lines;unsigned int other;} Cell;',
             'typedef struct Cell {void *prefix[6];LineHeader *lines;void *other;} Cell;')],
        # (views of the moving map objects under other names, found by tools/pc_port/m64_roots.py: a Mobj's three
        # cobj pointers at 0x50/0x58/0x60 and its index at 0x68, a Cobject's position at 0x40 (link at 0x18), a
        # Gobject's position at 0x30 (cells at 0x20))
        'E426_mobjsnapshot.c': [
            ('typedef struct InnerMobj {unsigned char prefix[0x20];MobjVector position;',
             'typedef struct InnerMobj {void *dw2_p0[3];unsigned char prefix_c[0x14];MobjVector position;'),
            ('typedef struct WrappedMobj {unsigned char prefix[12];InnerMobj *inner;unsigned char gap10[16];',
             'typedef struct WrappedMobj {void *dw2_p0[3];InnerMobj *inner;void *dw2_p10;unsigned char gap14[12];'),
            ('unsigned char gap4c[8],id,unused55,enabled;} MovingMobj;',
             'void *dw2_link[2];unsigned char id,unused55,enabled;} MovingMobj;')],
        'E433_mobjlist.c': [
            ('typedef struct WrappedMobj {unsigned char prefix[0x20];MobjVector position;} WrappedMobj;',
             'typedef struct WrappedMobj {void *dw2_p0[5];unsigned char prefix14[12];MobjVector position;} WrappedMobj;'),
            ('unsigned char gap4c[8],id,type,state;} MovingMobj;',
             'void *dw2_link[2];unsigned char id,type,state;} MovingMobj;')],
        'C305_sdk.c': [
            ('typedef struct {char pad0[0x14];unsigned char cell_x,cell_z,part_x,part_z;char gap18[8];float position[4];',
             'typedef struct {void *dw2_p0[3];char pad0c[8];unsigned char cell_x,cell_z,part_x,part_z;char gap18[8];'
             'char dw2_a20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float position[4];')],
        # (the player's frame, 021_frame.h Frame: controls at 0x1c4, the ground pointer at 0x1ac, input_direction
        # at 0x1f4 on x86-64)
        'pad_poll.c': [
            ('struct PadModel {unsigned char pad0[404];unsigned controls;unsigned other;short inputX,inputZ;'
             'unsigned char pad416[28];float direction;};',
             'struct PadModel {unsigned char pad0[__SIZEOF_POINTER__ == 8 ? 0x1c4 : 404];unsigned controls;'
             'unsigned other;short inputX,inputZ;unsigned char pad416[12];void *dw2_p1ac;unsigned char dw2_pad1b0[12];'
             'float direction;};')],
        # (a Mobj's Cobject and that Cobject's Gobject, one view for both on the PS2: their vectors sit apart on
        # x86-64, so one view each)
        'connected_order.c': [
            ('struct ConnectedObject {\n unsigned char pad0[12];struct ConnectedObject *geometry;\n'
             ' unsigned char pad16[20];float height;unsigned char pad40[8];float angle,orientation;\n'
             ' unsigned char pad56[8];float extent[7];\n};',
             'struct ConnectedGeometry {void *dw2_p0[3];unsigned char pad0c[0x14];'
             'char dw2_a20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));'
             'float pos_x,height,pos_z,pos_w;float angle,orientation;};\n'
             'struct ConnectedObject {void *dw2_p0[3];struct ConnectedGeometry *geometry;void *dw2_p10;'
             'unsigned char pad14[12];char dw2_a20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));'
             'float pos_x,height,pos_z,pos_w;float angle,orientation,rot_z,rot_w;float extent[7];};'),
            (' unsigned char pad0[4];float initialHeight;unsigned char pad8[64];\n',
             ' unsigned char pad0[4];float initialHeight;unsigned char pad8[56];void *dw2_p40[2];\n'),
            ('extern void ResetGobjAndCobj(struct ConnectedObject*,struct ConnectedObject*,int);',
             'extern void ResetGobjAndCobj(struct ConnectedGeometry*,struct ConnectedObject*,int);'),
            (' struct ConnectedObject *object,*geometry;',
             ' struct ConnectedObject *object;struct ConnectedGeometry *geometry;')],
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


def compile_preprocessed(command, source):
    """Reuse only the pre-binding compiler result within a unified build.

    At this point region conditionals, native ABI rewrites and static symbol
    bindings are in the input. Paths of the temporary input and output are
    the only compiler arguments that can differ on a cache hit. Always copy
    the object: each region's subsequent link edits its own symbol table.
    """
    import hashlib
    import os
    import shutil
    import tempfile

    cache = os.environ.get('DW2_BUILD_CACHE')
    if not cache or '-c' not in command or '-o' not in command:
        return subprocess.run(command, capture_output=True, text=True, cwd=str(ROOT))

    flags = command[:-1]
    output = Path(flags[flags.index('-o') + 1])
    if str(output) == os.devnull:
        return subprocess.run(command, capture_output=True, text=True, cwd=str(ROOT))
    flags[flags.index('-o') + 1] = ''
    digest = hashlib.sha256(json.dumps(flags).encode())
    digest.update(source.encode('latin1'))
    saved = Path(cache) / (digest.hexdigest() + '.o')
    if saved.is_file():
        shutil.copyfile(saved, output)
        return subprocess.CompletedProcess(command, 0, stdout='', stderr='')

    result = subprocess.run(command, capture_output=True, text=True, cwd=str(ROOT))
    if not result.returncode:
        with tempfile.NamedTemporaryFile(dir=cache, delete=False) as tmp:
            tmp.write(output.read_bytes())
        os.replace(tmp.name, saved)
    return result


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
    try:
        r2 = compile_preprocessed(comp, text)
    finally:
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
