#!/usr/bin/env python3
"""PC port phase 0: static scans of the US executable (read-only, stdlib only).

Writes the summaries for BUILD_PLAN.md phase 0 steps 2, 3, 5 and 6:
  docs/pc_port/sdk_boundary.md / .json     game code -> library calls and address uses
  docs/pc_port/cop2_forms.md / .json       every COP2 / VU0 macro instruction form in game code
  docs/pc_port/hardware_touch.md / .json   fixed addresses, kernel/cache/sync ops, 128-bit and 64-bit ops
  docs/pc_port/data_owners.md / .json      owning unit of every data address the cheat inventory names,
                                           and of every pointer word in .data/.rodata
Run: python -I tools/pc_port/phase0_scan.py [--root DIR]
The scan is static: lui/lo pairs are followed within a function in address order, so a
register reused across a branch can occasionally pair wrongly; indirect calls through
function pointers are listed separately (address taken), not resolved per call.
"""
import argparse, bisect, collections, csv, json, re, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import mdebug  # noqa: E402

REG = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
       's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']

LOADS = {0x20: 'lb', 0x21: 'lh', 0x22: 'lwl', 0x23: 'lw', 0x24: 'lbu', 0x25: 'lhu', 0x26: 'lwr', 0x27: 'lwu',
         0x1a: 'ldl', 0x1b: 'ldr', 0x37: 'ld', 0x31: 'lwc1', 0x1e: 'lq', 0x36: 'lqc2'}
STORES = {0x28: 'sb', 0x29: 'sh', 0x2a: 'swl', 0x2b: 'sw', 0x2e: 'swr', 0x2c: 'sdl', 0x2d: 'sdr', 0x3f: 'sd',
          0x39: 'swc1', 0x1f: 'sq', 0x3e: 'sqc2'}

# VU0 macro mode (COP2 with CO bit). Special1 by funct; special2 by ((funct >> 6 field) << 2 | funct & 3).
BC = 'xyzw'
SP1 = {}
for base, name in ((0x00, 'vadd'), (0x04, 'vsub'), (0x08, 'vmadd'), (0x0c, 'vmsub'), (0x10, 'vmax'),
                   (0x14, 'vmini'), (0x18, 'vmul')):
    for i in range(4):
        SP1[base + i] = name + BC[i]
SP1.update({0x1c: 'vmulq', 0x1d: 'vmaxi', 0x1e: 'vmuli', 0x1f: 'vminii', 0x20: 'vaddq', 0x21: 'vmaddq',
            0x22: 'vaddi', 0x23: 'vmaddi', 0x24: 'vsubq', 0x25: 'vmsubq', 0x26: 'vsubi', 0x27: 'vmsubi',
            0x28: 'vadd', 0x29: 'vmadd', 0x2a: 'vmul', 0x2b: 'vmax', 0x2c: 'vsub', 0x2d: 'vmsub',
            0x2e: 'vopmsub', 0x2f: 'vmini', 0x30: 'viadd', 0x31: 'visub', 0x32: 'viaddi', 0x34: 'viand',
            0x35: 'vior', 0x38: 'vcallms', 0x39: 'vcallmsr'})
SP2 = {}
for base, name in ((0x00, 'vadda'), (0x04, 'vsuba'), (0x08, 'vmadda'), (0x0c, 'vmsuba'), (0x18, 'vmula')):
    for i in range(4):
        SP2[base + i] = name + BC[i]
SP2.update({0x10: 'vitof0', 0x11: 'vitof4', 0x12: 'vitof12', 0x13: 'vitof15', 0x14: 'vftoi0', 0x15: 'vftoi4',
            0x16: 'vftoi12', 0x17: 'vftoi15', 0x1c: 'vmulaq', 0x1d: 'vabs', 0x1e: 'vmulai', 0x1f: 'vclipw',
            0x20: 'vaddaq', 0x21: 'vmaddaq', 0x22: 'vaddai', 0x23: 'vmaddai', 0x24: 'vsubaq', 0x25: 'vmsubaq',
            0x26: 'vsubai', 0x27: 'vmsubai', 0x28: 'vadda', 0x29: 'vmadda', 0x2a: 'vmula', 0x2c: 'vsuba',
            0x2d: 'vmsuba', 0x2e: 'vopmula', 0x2f: 'vnop', 0x30: 'vmove', 0x31: 'vmr32', 0x34: 'vlqi',
            0x35: 'vsqi', 0x36: 'vlqd', 0x37: 'vsqd', 0x38: 'vdiv', 0x39: 'vsqrt', 0x3a: 'vrsqrt',
            0x3b: 'vwaitq', 0x3c: 'vmtir', 0x3d: 'vmfir', 0x3e: 'vilwr', 0x3f: 'viswr', 0x40: 'vrnext',
            0x41: 'vrget', 0x42: 'vrinit', 0x43: 'vrxor'})
NO_DEST = {'vdiv', 'vsqrt', 'vrsqrt', 'vwaitq', 'vnop', 'vclipw', 'viadd', 'visub', 'viaddi', 'viand', 'vior',
           'vcallms', 'vcallmsr', 'vmtir', 'vrinit', 'vrxor'}

# EE physical/kseg regions touched by fixed addresses.
HW = [(0x10000000, 0x10002000, 'EE timers'), (0x10002000, 0x10003000, 'IPU registers'),
      (0x10003000, 0x10003800, 'GIF registers'), (0x10003800, 0x10003c00, 'VIF0 registers'),
      (0x10003c00, 0x10004000, 'VIF1 registers'), (0x10004000, 0x10008000, 'VIF/GIF/IPU FIFOs'),
      (0x10008000, 0x1000e000, 'DMA channels'), (0x1000e000, 0x1000f000, 'DMAC control'),
      (0x1000f000, 0x1000f200, 'INTC'), (0x1000f200, 0x1000f400, 'SIF'), (0x1000f400, 0x10010000, 'DMAC enable/misc'),
      (0x11000000, 0x11004000, 'VU0 micro memory'), (0x11004000, 0x11008000, 'VU0 data memory'),
      (0x11008000, 0x1100c000, 'VU1 micro memory'), (0x1100c000, 0x11010000, 'VU1 data memory'),
      (0x12000000, 0x12002000, 'GS privileged registers'), (0x70000000, 0x70004000, 'scratchpad'),
      (0x1fc00000, 0x20000000, 'BIOS ROM'), (0x20000000, 0x30000000, 'uncached RAM mirror'),
      (0x30000000, 0x40000000, 'uncached-accelerated RAM mirror'), (0x80000000, 0xc0000000, 'kernel segment')]


def hw_region(a):
    for lo, hi, name in HW:
        if lo <= a < hi:
            return name
    return None


class Elf:
    def __init__(self, path):
        self.data = e = path.read_bytes()
        shoff, = struct.unpack_from('<I', e, 0x20)
        n, si = struct.unpack_from('<HH', e, 0x30)
        raw = [struct.unpack_from('<10I', e, shoff + 40 * i) for i in range(n)]
        names = raw[si]
        def s(tab, o):
            return e[tab + o:e.index(b'\0', tab + o)].decode('latin1')
        self.sections = {}
        for r in raw:
            self.sections[s(names[4], r[0])] = dict(type=r[1], addr=r[3], off=r[4], size=r[5], link=r[6])
        st = self.sections['.symtab']
        strtab = raw[st['link']]
        self.symbols = []
        for i in range(st['size'] // 16):
            name, value, size, info, other, shndx = struct.unpack_from('<IIIBBH', e, st['off'] + 16 * i)
            if name:
                self.symbols.append(dict(name=s(strtab[4], name), value=value, size=size, type=info & 15,
                                         bind=info >> 4, shndx=shndx))
        self.gp = next(x['value'] for x in self.symbols if x['name'] == '_gp')

    def section_of(self, a):
        for name, x in self.sections.items():
            if x['addr'] and x['type'] in (1, 8) and x['addr'] <= a < x['addr'] + x['size'] and not name.startswith('.DVP'):
                return name
        return None

    def word(self, a):
        for x in self.sections.values():
            if x['type'] == 1 and x['addr'] and x['addr'] <= a < x['addr'] + x['size']:
                return struct.unpack_from('<I', self.data, x['off'] + a - x['addr'])[0]
        return None


def data_only_unit(path):
    """A file descriptor that owns data but no code (data-only C files, headers with statics)."""
    name = path.split('/')[-1] or '?'
    return ('data-only ' + name, mdebug.group(path, 0) if path else 'unknown')


def load(root):
    elf = Elf(root / 'inputs/extracted/SLUS_200.79')
    funcs = []
    for r in csv.DictReader((root / 'config/regions/us/functions.csv').open()):
        funcs.append(dict(name=r['name'], addr=int(r['address'], 0), size=int(r['size']), tu=r['tu'], group=r['group']))
    funcs.sort(key=lambda f: f['addr'])
    by_addr = {f['addr']: f for f in funcs}
    starts = [f['addr'] for f in funcs]
    def func_at(a):
        i = bisect.bisect_right(starts, a) - 1
        if i >= 0 and a < funcs[i]['addr'] + funcs[i]['size']:
            return funcs[i]
        return None
    # Data owners from the US .mdebug: unit = the file descriptor's code unit (by first procedure address).
    files = mdebug.decode(elf.data)
    fd_unit = {}
    for f in files:
        for p in f['procs']:
            fn = by_addr.get(p['address'])
            if fn:
                fd_unit[f['fd']] = (fn['tu'], fn['group'])
                break
    data_syms = []
    for f in files:
        unit = fd_unit.get(f['fd']) or data_only_unit(f['file'])
        for d in f['data']:
            data_syms.append(dict(name=d['name'], addr=d['address'], cls=d['class'], tu=unit[0], group=unit[1], file=f['file']))
    # External (global) symbols: .mdebug EXTR records carry the defining file descriptor.
    off, _ = mdebug.section(elf.data, '.mdebug')
    h = dict(zip(mdebug.HDR, struct.unpack_from('<HH23I', elf.data, off)))
    fdname = {f['fd']: f['file'] for f in files}
    for i in range(h['iextMax']):
        _, ifd, iss, value, b = struct.unpack_from('<HhiII', elf.data, h['cbExtOffset'] + 16 * i)
        st, sc = b & 63, (b >> 6) & 31
        if mdebug.SC.get(sc) not in ('data', 'bss', 'sdata', 'sbss', 'rdata', 'common', 'scommon') or ifd < 0:
            continue
        o = h['cbSsExtOffset'] + iss
        name = elf.data[o:elf.data.index(b'\0', o)].decode('latin1')
        unit = fd_unit.get(ifd) or data_only_unit(fdname.get(ifd, ''))
        data_syms.append(dict(name=name, addr=value, cls=mdebug.SC[sc], tu=unit[0], group=unit[1], file=fdname.get(ifd, '')))
    # Global object symbols with sizes from .symtab (mdebug often lists globals only in the defining file).
    sizes = {}
    for s in elf.symbols:
        if s['type'] == 1 and s['size']:
            sizes.setdefault(s['value'], (s['name'], s['size']))
    seen = {}
    for d in data_syms:
        seen.setdefault(d['addr'], d)
    data_syms = sorted(seen.values(), key=lambda d: d['addr'])
    for d in data_syms:
        if d['addr'] in sizes:
            d['size'] = sizes[d['addr']][1]
    return elf, funcs, by_addr, func_at, data_syms


def data_owner(data_syms, starts, a, elf):
    """Symbol covering address a: exact size from .symtab where known, else the nearest preceding symbol in the
    same section (marked approximate)."""
    i = bisect.bisect_right(starts, a) - 1
    if i < 0:
        return None
    d = data_syms[i]
    off = a - d['addr']
    if elf.section_of(d['addr']) != elf.section_of(a):
        return None
    exact = 'size' in d and off < d['size']
    if 'size' in d and off >= d['size']:
        return dict(d, offset=off, approx=True, beyond_size=True)
    return dict(d, offset=off, approx=not exact)


def decode_cop2(w):
    op = w >> 26
    if op == 0x36:
        return 'lqc2'
    if op == 0x3e:
        return 'sqc2'
    if op != 0x12:
        return None
    rs = (w >> 21) & 31
    if w & (1 << 25):
        f = w & 63
        if f >= 0x3c:
            name = SP2.get((((w >> 6) & 31) << 2) | (f & 3), 'cop2?%08x' % w)
        else:
            name = SP1.get(f, 'cop2?%08x' % w)
        if name not in NO_DEST and not name.startswith('cop2?'):
            dest = ''.join(c for c, b in zip('xyzw', (24, 23, 22, 21)) if w >> b & 1)
            name += '.' + dest
        return name
    base = {1: 'qmfc2', 2: 'cfc2', 5: 'qmtc2', 6: 'ctc2', 8: 'bc2'}.get(rs, 'cop2?%08x' % w)
    if base in ('qmfc2', 'qmtc2', 'cfc2', 'ctc2'):
        base += '.i' if w & 1 else '.ni'
    if base == 'bc2':
        base = ['bc2f', 'bc2t', 'bc2fl', 'bc2tl'][(w >> 16) & 3]
    return base


def scan(root):
    elf, funcs, by_addr, func_at, data_syms = load(root)
    dstarts = [d['addr'] for d in data_syms]
    lib_names = {f['name'] for f in funcs if f['group'] == 'library'}
    text = elf.sections['.text']
    calls = collections.defaultdict(lambda: collections.defaultdict(set))      # lib fn -> kind -> callers
    lib_data = collections.defaultdict(set)                                     # (sym, tu) -> callers
    cop2 = collections.defaultdict(lambda: collections.Counter())                 # form -> unit counter
    cop2_funcs = collections.defaultdict(set)
    hw = collections.defaultdict(lambda: collections.defaultdict(set))          # region -> unit -> functions
    ops = collections.defaultdict(lambda: collections.defaultdict(set))         # op -> unit -> functions
    hwc = collections.defaultdict(lambda: collections.defaultdict(set))         # address-like constants only
    for f in funcs:
        if f['group'] == 'library':
            continue
        hi = {}
        for a in range(f['addr'], f['addr'] + f['size'], 4):
            w = struct.unpack_from('<I', elf.data, text['off'] + a - text['addr'])[0]
            op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
            imm = w & 0xffff
            simm = imm - 0x10000 if imm & 0x8000 else imm
            who = (f['tu'], f['name'])
            if op in (2, 3):
                t = ((a + 4) & 0xf0000000) | ((w & 0x3ffffff) << 2)
                g = by_addr.get(t)
                if g and g['group'] == 'library':
                    calls[(g['name'], g['tu'])]['call' if op == 3 else 'tail jump'].add(who)
                continue
            if op == 0x0f:
                hi[rt] = imm << 16
                continue
            target = None
            if op in (0x09, 0x0d) and rs in hi:          # addiu / ori with a lui
                target = (hi[rs] + (simm if op == 9 else imm)) & 0xffffffff
            elif (op in LOADS or op in STORES) and rs in hi:
                target = (hi[rs] + simm) & 0xffffffff
            elif (op in LOADS or op in STORES or op == 0x09) and rs == 28:
                target = (elf.gp + simm) & 0xffffffff
            if target is not None:
                g = by_addr.get(target)
                if g and g['group'] == 'library':
                    calls[(g['name'], g['tu'])]['address taken'].add(who)
                region = hw_region(target)
                if region and (op in LOADS or op in STORES):
                    hw[region][f['tu']].add(f['name'])
                elif region:
                    hwc[region][f['tu']].add(f['name'])
                sec = elf.section_of(target)
                if sec in ('.data', '.rodata', '.sdata', '.sbss', '.bss', '.lit4'):
                    d = data_owner(data_syms, dstarts, target, elf)
                    if d and d['group'] == 'library':
                        lib_data[(d['name'], d['tu'])].add(who)
            # register writes that end a lui pairing (rt for I-type, rd for R-type)
            if op == 0:
                rd = (w >> 11) & 31
                hi.pop(rd, None)
            elif op in (0x09, 0x0d) and target is not None and rs != 28:
                hi[rt] = target          # full address now in rt; later loads/stores may add an offset
            elif op not in STORES and op not in (0x04, 0x05, 0x14, 0x15, 0x01, 0x2f):
                hi.pop(rt, None)
            c = decode_cop2(w)
            if c:
                cop2[c][f['tu']] += 1
                cop2_funcs[c].add(who)
            # special ops
            if op == 0x10:
                fn = w & 63
                name = {0x38: 'ei', 0x39: 'di', 0x18: 'eret'}.get(fn) if rs == 0x10 else {0: 'mfc0', 4: 'mtc0'}.get(rs)
                if name:
                    ops[name][f['tu']].add(f['name'])
            elif op == 0 and (w & 63) == 0x0f:
                ops['sync'][f['tu']].add(f['name'])
            elif op == 0 and (w & 63) == 0x0c:
                ops['syscall'][f['tu']].add(f['name'])
            elif op == 0x2f:
                ops['cache'][f['tu']].add(f['name'])
            elif op in (0x1e, 0x1f):
                ops['lq/sq (128-bit GPR)'][f['tu']].add(f['name'])
            elif op in (0x37, 0x3f, 0x1a, 0x1b, 0x2c, 0x2d):
                ops['ld/sd (64-bit memory)'][f['tu']].add(f['name'])
            elif op == 0x1c:
                ops['MMI (EE multimedia)'][f['tu']].add(f['name'])
            elif op == 0 and (w & 63) in (0x14, 0x16, 0x17, 0x2c, 0x2d, 0x2e, 0x2f, 0x38, 0x3a, 0x3b, 0x3c, 0x3e, 0x3f):
                ops['64-bit ALU/shift (dadd/dsll/...)'][f['tu']].add(f['name'])
            elif op in (0x18, 0x19):
                ops['64-bit ALU/shift (dadd/dsll/...)'][f['tu']].add(f['name'])
    return elf, funcs, data_syms, dstarts, calls, lib_data, cop2, cop2_funcs, (hw, hwc), ops, func_at


SERVICE = [
    (('crt0', 'klib', 'thread', 'intr', 'glue', 'deci2', 'tty', 'kprintf', 'defhandler', 'init.c'), 'Kernel, threads, interrupts'),
    (('sif', 'iopheap', 'eeloadfile', 'iopreset', 'filestub'), 'SIF / IOP control'),
    (('eecdvd',), 'Disc'),
    (('graphdev', 'libdma', 'devvu', 'devvif', 'libgifpk', 'libvifpk'), 'Graphics (GS, DMA, VIF, VU1 device)'),
    (('libvu0',), 'VU0 maths'),
    (('kessound', 'koeiads'), 'Sound (EE side, talks to IOP by SIF RPC)'),
    (('playmov', 'read.c', 'readbuf', 'audiodec', 'videodec', 'vobuf', 'disp.c', 'vibuf', 'mpeg', 'mpc', 'csc', 'bit.c', 'libipu', 'ipuinit', 'pack.c'), 'Movies (MPEG / IPU)'),
    (('libpad',), 'Pad'),
    (('libmc',), 'Memory card'),
    (('sf_', 'wf_', 'ef_', 'kf_', 's_matherr', 's_rint', 's_isinf', 's_isnan'), 'C maths (newlib libm)'),
    (('libgcc2', 'dp-bit', 'fp-bit', 'exception', 'frame.c', 'new', 'tinfo'), 'Compiler runtime (libgcc, C++ support)'),
]


def service(tu):
    for keys, name in SERVICE:
        if any(k in tu for k in keys):
            return name
    return 'C library (newlib)'


def write_sdk(root, funcs, calls, lib_data):
    by_service = collections.defaultdict(list)
    for (name, tu), kinds in calls.items():
        callers = set().union(*kinds.values())
        by_service[service(tu)].append(dict(name=name, unit=tu, kinds={k: len(v) for k, v in kinds.items()},
                                            caller_functions=len(callers),
                                            caller_units=sorted({c[0] for c in callers})))
    lib_total = sum(1 for f in funcs if f['group'] == 'library')
    out = dict(source='inputs/extracted/SLUS_200.79 + config/regions/us/functions.csv',
               library_functions=lib_total, boundary_functions=len(calls),
               services={k: sorted(v, key=lambda x: x['name']) for k, v in sorted(by_service.items())},
               library_data_used_by_game=[dict(name=n, unit=t, caller_functions=len(c)) for (n, t), c in sorted(lib_data.items())])
    (root / 'docs/pc_port/sdk_boundary.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
    L = ['# DW2 PC port: SDK boundary (phase 0 step 2)', '',
         'Generated by `tools/pc_port/phase0_scan.py` from the US executable (`SLUS_200.79`) and',
         '`config/regions/us/functions.csv`. *Measured*, static scan: direct `jal`/`j` from game code',
         '(`game_c`, `game_cpp`) to a library function, plus library function addresses loaded by',
         'game code (callbacks, handler tables built in code). Calls from library code to library code are',
         'not listed: those functions are not compiled on PC, so only this surface needs a `port/` version.', '',
         f'**{len(calls)} of {lib_total} library functions** are reached from game code.', '',
         '| Service | Functions | Called from units |', '|---|---|---|']
    for svc, rows in sorted(by_service.items(), key=lambda kv: -len(kv[1])):
        units = sorted({u for r in rows for u in r['caller_units']})
        L.append(f'| {svc} | {len(rows)} | {len(units)} |')
    L.append('')
    for svc, rows in sorted(by_service.items(), key=lambda kv: -len(kv[1])):
        L += [f'## {svc}', '', '| Function | Library unit | Calls / tail jumps / address uses | Caller functions | Caller units (first 6) |', '|---|---|---|---|---|']
        for r in sorted(rows, key=lambda x: (-x['caller_functions'], x['name'])):
            k = r['kinds']
            more = '' if len(r['caller_units']) <= 6 else f' +{len(r["caller_units"]) - 6}'
            L.append(f"| `{r['name']}` | {r['unit']} | {k.get('call', 0)} / {k.get('tail jump', 0)} / {k.get('address taken', 0)} | "
                     f"{r['caller_functions']} | {', '.join(r['caller_units'][:6])}{more} |")
        L.append('')
    L += ['## Library data read or written directly by game code', '',
          'Globals owned by library units that game code addresses directly (so `port/` must define them too).', '',
          '| Symbol | Library unit | Game functions |', '|---|---|---|']
    for (n, t), c in sorted(lib_data.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        L.append(f'| `{n}` | {t} | {len(c)} |')
    L += ['', '## Notes for the port', '',
          '* The Koei sound libraries `258_kessound.c` and `259_koeiads.c` are in the library group. Plan section 8 keeps',
          '  "all game sound code unchanged" by re-implementing at the SIF RPC boundary; with these two units outside',
          '  the PC compile, the cheaper boundary is their public functions listed above (their RPC command layouts',
          '  are still the reference for what each call does).',
          '* Calls through function pointers stored in data (vtables, callback tables in `.data`) are not visible',
          '  to this scan unless the pointer is built in code; `data_owners.md` lists every pointer word in data',
          '  that targets a library function.']
    (root / 'docs/pc_port/sdk_boundary.md').write_text('\n'.join(L) + '\n', newline='\n')
    return len(calls)


def write_cop2(root, cop2, cop2_funcs):
    total = sum(sum(c.values()) for c in cop2.values())
    bases = collections.Counter()
    for form, c in cop2.items():
        bases[form.split('.')[0]] += sum(c.values())
    out = dict(source='inputs/extracted/SLUS_200.79 game_c + game_cpp functions', total_instructions=total,
               forms={k: dict(count=sum(v.values()), functions=len(cop2_funcs[k]), units=dict(v.most_common()))
                      for k, v in sorted(cop2.items())})
    (root / 'docs/pc_port/cop2_forms.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
    L = ['# DW2 PC port: COP2 / VU0 macro instruction forms in game code (phase 0 step 3)', '',
         'Generated by `tools/pc_port/phase0_scan.py` from the US executable. *Measured*: every COP2',
         'instruction (VU0 macro mode, `qmfc2`/`qmtc2`/`cfc2`/`ctc2`, `bc2*`) and every `lqc2`/`sqc2` in',
         '`game_c` and `game_cpp` functions. A form is the mnemonic with its destination mask; `port/vu0` needs',
         'one C implementation per row. Library code (`libvu0`, 35 functions) is re-written separately.', '',
         f'**{total} instructions, {len(cop2)} forms, {len(bases)} mnemonics.**', '',
         '## By mnemonic', '', '| Mnemonic | Count |', '|---|---|']
    for b, n in bases.most_common():
        L.append(f'| `{b}` | {n} |')
    L += ['', '## By form', '', '| Form | Count | Functions | Top units |', '|---|---|---|---|']
    for form, c in sorted(cop2.items(), key=lambda kv: -sum(kv[1].values())):
        top = ', '.join(f'{u} ({n})' for u, n in c.most_common(3))
        L.append(f'| `{form}` | {sum(c.values())} | {len(cop2_funcs[form])} | {top} |')
    units = collections.Counter()
    for c in cop2.values():
        units.update(c)
    L += ['', '## By unit', '', '| Unit | COP2 instructions |', '|---|---|']
    for u, n in units.most_common():
        L.append(f'| {u} | {n} |')
    (root / 'docs/pc_port/cop2_forms.md').write_text('\n'.join(L) + '\n', newline='\n')
    return total, len(cop2)


def src_grep(root):
    """Source-level hazards in game units: `long` types, asm, fixed-address casts."""
    pats = {'`long` / `u_long` (64-bit on EE)': re.compile(r'\b(?:unsigned\s+long|long\s+long|u_long|long)\b(?!128)'),
            '`u_long128` / `long128`': re.compile(r'\b(?:u_)?long128\b'),
            '`__asm__` / `asm(`': re.compile(r'\b(?:__asm__|asm)\s*(?:volatile\s*|__volatile__\s*)?\('),
            'literal 0x7000xxxx (scratchpad)': re.compile(r'0x70{2}[0-9a-fA-F]{4}\b'),
            'literal 0x1000xxxx / 0x1100xxxx / 0x1200xxxx (EE/VU/GS registers)': re.compile(r'0x1[012]00[0-9a-fA-F]{4}\b'),
            'uncached pointer (| 0x20000000 / 0x30000000)': re.compile(r'0x[23]0000000\b'),
            'FlushCache / iFlushCache / SyncDCache': re.compile(r'\b(?:i?FlushCache|i?SyncDCache|InvalidDCache)\s*\(')}
    res = {k: collections.Counter() for k in pats}
    for grp in ('game_c', 'game_cpp'):
        for p in sorted((root / 'src' / grp).rglob('*')):
            if p.suffix not in ('.c', '.cc', '.cpp', '.h', '.inc'):
                continue
            t = p.read_text('latin1')
            t = re.sub(r'/\*.*?\*/', '', t, flags=re.S)
            t = re.sub(r'//[^\n]*', '', t)
            unit = p.relative_to(root / 'src' / grp).parts[0]
            for k, rx in pats.items():
                n = len(rx.findall(t))
                if n:
                    res[k][unit] += n
    inc = collections.Counter()
    for p in sorted((root / 'include').rglob('*.h')):
        t = p.read_text('latin1')
        for k, rx in pats.items():
            n = len(rx.findall(t))
            if n:
                inc[(k, p.name)] += n
    return res, inc


def write_hw(root, hws, ops, res, inc):
    hw, hwc = hws
    out = dict(address_constants={r: {u: sorted(fs) for u, fs in v.items()} for r, v in hwc.items()},
               fixed_address_regions={r: {u: sorted(fs) for u, fs in v.items()} for r, v in hw.items()},
               instructions={o: {u: sorted(fs) for u, fs in v.items()} for o, v in ops.items()},
               source_patterns={k: dict(v) for k, v in res.items()},
               include_patterns={f'{k} @ {h}': n for (k, h), n in inc.items()})
    (root / 'docs/pc_port/hardware_touch.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
    L = ['# DW2 PC port: hardware touch list (phase 0 step 5)', '',
         'Generated by `tools/pc_port/phase0_scan.py`. *Measured* on the US executable (`game_c` and `game_cpp`',
         'functions only; library units are replaced whole) and on `src/game_c`, `src/game_cpp`, `include/`.', '',
         '## Fixed addresses used by game code', '',
         'Loads and stores in game functions whose address (`lui` base + offset) falls in a hardware region.', '',
         '| Region | Units | Functions | Units (functions) |', '|---|---|---|---|']
    for lo, hi_, name in HW:
        if name not in hw:
            continue
        v = hw[name]
        nf = sum(len(x) for x in v.values())
        detail = '; '.join(f'{u} ({", ".join(sorted(fs)[:4])}{" ..." if len(fs) > 4 else ""})' for u, fs in sorted(v.items()))
        L.append(f'| {name} `{lo:#010x}` | {len(v)} | {nf} | {detail} |')
    L += ['', '### Address-like constants (built with `lui`, never used as a load/store base)', '',
          'Mostly DMA tag IDs (`0x10000000` cnt, `0x20000000` next, `0x30000000` ref, `0x70000000` end), GIF tag',
          'bits and uncached/kseg pointer conversions put into packets. They become plain constants or',
          'packet-interpreter input on PC; the uncached pointer conversions need a PC macro that is the identity.', '',
          '| Region the value falls in | Units | Functions |', '|---|---|---|']
    for lo, hi_, name in HW:
        if name in hwc:
            v = hwc[name]
            L.append(f'| {name} `{lo:#010x}` | {len(v)} | {sum(len(x) for x in v.values())} |')
    L += ['', '## Privileged, cache and 128/64-bit instructions in game code', '',
          '| Instruction class | Units | Functions | Units (function count) |', '|---|---|---|---|']
    for o, v in sorted(ops.items(), key=lambda kv: -sum(len(x) for x in kv[1].values())):
        nf = sum(len(x) for x in v.values())
        detail = ', '.join(f'{u} ({len(fs)})' for u, fs in sorted(v.items(), key=lambda kv: -len(kv[1]))[:12])
        more = '' if len(v) <= 12 else f', +{len(v) - 12} more'
        L.append(f'| {o} | {len(v)} | {nf} | {detail}{more} |')
    L += ['', '## Source patterns in game units (comments stripped)', '',
          '| Pattern | Units | Occurrences | Top units |', '|---|---|---|---|']
    for k, v in res.items():
        top = ', '.join(f'{u} ({n})' for u, n in v.most_common(6))
        L.append(f'| {k} | {len(v)} | {sum(v.values())} | {top} |')
    L += ['', '## Same patterns in `include/`', '', '| Pattern | Header | Occurrences |', '|---|---|---|']
    for (k, h), n in sorted(inc.items(), key=lambda kv: (kv[0][0], -kv[1])):
        L.append(f'| {k} | `{h}` | {n} |')
    L += ['', '## Reading this list', '',
          '* `lq`/`sq` in game code are mostly 16-byte struct copies (`ee_copy16` and friends in `include/ee_macros.h`);',
          '  on PC they become `memcpy` of 16 bytes or an aligned 128-bit type.',
          '* `ld`/`sd` and 64-bit ALU ops come from `long` (64-bit on EE) and from 8-byte struct moves; the `long`',
          '  count above is the list the `ps2types.h` typedef work in phase 2 has to cover.',
          '* `syscall` sites in game code are kernel calls inlined or wrapped in game units; they map to `port/platform`.',
          '* Scratchpad users become a static 16 KB buffer (plan section 5.6).']
    (root / 'docs/pc_port/hardware_touch.md').write_text('\n'.join(L) + '\n', newline='\n')


def write_data(root, elf, funcs, func_at, data_syms, dstarts):
    by_addr = {f['addr']: f for f in funcs}
    inv = json.loads((root / 'docs/pc_port/cheat_inventory.json').read_text())
    text_lo, text_hi = elf.sections['.text']['addr'], elf.sections['.text']['addr'] + elf.sections['.text']['size']
    addrs = collections.defaultdict(set)
    rx = re.compile(r'\b0x0*([23][0-9a-f]{5})\b', re.I)
    def walk(o, i):
        if isinstance(o, dict):
            for k, v in o.items():
                if k in ('ea', 'addr', 'address') and isinstance(v, int):
                    note(v, i)
                else:
                    walk(v, i)
        elif isinstance(o, list):
            for v in o:
                walk(v, i)
        elif isinstance(o, str):
            for m in rx.finditer(o):
                note(int(m.group(1), 16), i)
    def note(a, i):
        a &= 0x01ffffff          # PCSX2 codes carry the write width in the top nibble
        if not text_lo <= a < text_hi and elf.section_of(a):
            addrs[a].add(i)
    for i, e in enumerate(inv):
        walk(e, i)
    rows, missing = [], []
    for a in sorted(addrs):
        d = data_owner(data_syms, dstarts, a, elf)
        sec = elf.section_of(a)
        if d is None:
            missing.append(a)
        rows.append(dict(address='%#x' % a, section=sec, cheats=sorted(addrs[a]),
                         symbol=d and d['name'], offset=d and d['offset'], unit=d and d['tu'], group=d and d['group'],
                         approx=bool(d and d['approx'])))
    # Pointer words in initialised data that point into the image (code or data).
    ptr = collections.defaultdict(lambda: collections.Counter())
    ptr_rows = []
    img_lo, img_hi = 0x200000, elf.sections['.bss']['addr'] + elf.sections['.bss']['size']
    for sec in ('.data', '.rodata', '.sdata'):
        x = elf.sections[sec]
        for o in range(0, x['size'] - 3, 4):
            v = struct.unpack_from('<I', elf.data, x['off'] + o)[0]
            if not img_lo <= v < img_hi or v & 3 and not elf.section_of(v) in ('.rodata', '.data', '.sdata'):
                continue
            tsec = elf.section_of(v)
            if tsec is None:
                continue
            a = x['addr'] + o
            label_of = None
            if tsec == '.text' and v not in by_addr:
                kind = 'code label'
                label_of = func_at(v)
            elif tsec == '.text':
                kind = 'function (%s)' % by_addr[v]['group']
            else:
                kind = 'data ' + tsec
            d = data_owner(data_syms, dstarts, a, elf)
            unit = d['tu'] if d else '?'
            if (d is None or d.get('beyond_size')) and label_of:
                unit = label_of['tu'] + ' (jump table of %s)' % label_of['name']
                d = None
            ptr[sec][kind] += 1
            ptr_rows.append(dict(address='%#x' % a, section=sec, target='%#x' % v, kind=kind, unit=unit,
                                 symbol=d and d['name']))
    jt = [r for r in ptr_rows if 'jump table' in r['unit']]
    real = [r for r in ptr_rows if 'jump table' not in r['unit']]
    unit_ptr = collections.Counter(r['unit'] for r in real)
    sym_ptr = collections.Counter((r['symbol'], r['unit']) for r in real)
    real_by_sec = collections.Counter(r['section'] for r in real)
    out = dict(cheat_data_addresses=rows, unowned=['%#x' % a for a in missing],
               pointer_words={s: dict(c) for s, c in ptr.items()}, pointer_words_total=len(ptr_rows),
               pointer_words_by_unit=dict(unit_ptr.most_common()), pointer_words_list=ptr_rows)
    (root / 'docs/pc_port/data_owners.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
    L = ['# DW2 PC port: owners of global data (phase 0 step 6)', '',
         'Generated by `tools/pc_port/phase0_scan.py` from the US executable\'s `.mdebug` (per-file data symbols)',
         'and `.symtab` (sizes). *Measured*. "approx" means the address lies past the start of the nearest',
         'preceding symbol and that symbol has no size, so it is the most likely owner, not a proven one.', '',
         f'## Data addresses named by the cheat inventory ({len(rows)} addresses; {len(missing)} without an owner)', '',
         'Grouped by owning symbol; the per-address list is in `data_owners.json`. Cheat numbers are the `#`',
         'column of `cheat_inventory.md` (0-based entry index).', '',
         '| Symbol | Unit | Group | Section | Addresses | Offsets | Cheats (#) |', '|---|---|---|---|---|---|---|']
    groups = collections.OrderedDict()
    for r in rows:
        groups.setdefault((r['symbol'], r['unit'], r['group'], r['section']), []).append(r)
    for (s, u, g, sec), rs in groups.items():
        offs = [x['offset'] for x in rs]
        approx = any(x['approx'] for x in rs)
        sym = f'`{s}`' + (' (approx)' if approx else '') if s else '(none)'
        span = rs[0]['address'] if len(rs) == 1 else f"{rs[0]['address']}-{rs[-1]['address']}"
        ch = sorted({c for x in rs for c in x['cheats']})
        chs = ', '.join(str(c) for c in ch[:10]) + (' ...' if len(ch) > 10 else '')
        L.append(f'| {sym} | {u} | {g} | {sec} | {span} ({len(rs)}) | {min(offs):#x}-{max(offs):#x} | {chs} |')
    L += ['', f'## Pointer words in initialised data ({len(ptr_rows)})', '',
          'Every aligned word in `.data`, `.rodata` and `.sdata` whose value is an address inside the image and',
          'lands in a section. A few may be integers that happen to look like addresses; phase 1 confirms each',
          'when it types the table.', '',
          f'* **{len(jt)} are switch jump tables** (code labels inside one function, in `.rodata`). The PC compiler',
          '  makes its own; they need no source work. Phase 1 must still emit them for the PS2 link.',
          f'* **{len(real)} are data pointers** that need typed definitions with symbol references: '
          + ', '.join(f'{n} in `{k}`' for k, n in real_by_sec.most_common()) + '.', '',
          '| Section | Points to | Words (all) |', '|---|---|---|']
    for s, c in ptr.items():
        for k, n in c.most_common():
            L.append(f'| {s} | {k} | {n} |')
    L += ['', '### Units owning the most data pointers (jump tables excluded)', '', '| Unit | Words |', '|---|---|']
    for u, n in unit_ptr.most_common(40):
        L.append(f'| {u} | {n} |')
    L += ['', '### Largest pointer tables (by owning symbol, jump tables excluded)', '', '| Symbol | Unit | Words |', '|---|---|---|']
    for (s, u), n in sym_ptr.most_common(40):
        L.append(f'| `{s}` | {u} | {n} |')
    (root / 'docs/pc_port/data_owners.md').write_text('\n'.join(L) + '\n', newline='\n')
    return len(rows), missing, len(ptr_rows)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=ROOT)
    a = ap.parse_args()
    elf, funcs, data_syms, dstarts, calls, lib_data, cop2, cop2_funcs, hw, ops, func_at = scan(a.root)
    n = write_sdk(a.root, funcs, calls, lib_data)
    t, forms = write_cop2(a.root, cop2, cop2_funcs)
    res, inc = src_grep(a.root)
    write_hw(a.root, hw, ops, res, inc)
    nd, missing, nptr = write_data(a.root, elf, funcs, func_at, data_syms, dstarts)
    print(f'sdk boundary: {n} library functions; cop2: {t} instructions in {forms} forms; '
          f'cheat data addresses: {nd} ({len(missing)} unowned); pointer words: {nptr}')
    if missing:
        print('unowned:', ' '.join('%#x' % m for m in missing))


if __name__ == '__main__':
    main()
