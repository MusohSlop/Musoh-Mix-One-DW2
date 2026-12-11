#!/usr/bin/env python3
"""PC port phase 3: build the game's PC objects and link them (build guest, 32-bit Linux first).

    python3 tools/pc_port/pc_link.py --out DIR --evidence LINKRUN/build/link [--region us] [--jobs 12] [--stage N]

Stage 1 (now): compile every built game unit (the units the PS2 link selects) and every data unit with the PC
data model (pc_syntax / pc_model) to a 32-bit x86 object in DIR/obj, then report the symbol picture: which
names are defined by more than one object and which references nothing defines, grouped by kind.

The evidence directory is a verified `link_build.py --data` run of the same region (its objects.json: each
function's EE object symbol and address, and every relocation's symbol and resolved original address).
"""
import argparse, collections, concurrent.futures as cf, csv, hashlib, json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_syntax  # noqa: E402
import pc_model  # noqa: E402
import gcc2_demangle  # noqa: E402
import abi_shims  # noqa: E402

# SSE arithmetic: single-precision floats stay single (x87 would keep 80-bit intermediates; the EE does not).
PC_FP = ['-msse2', '-mfpmath=sse']
# Frame pointers and no sibling calls: backtraces walk through game code. (Until 2026-12-01 an ABI shim also read
# the calling function's own arguments from its frame; the shims are gone, native plan 10.3.)
# -fkeep-static-functions: a ledger function whose source writes it `static` and calls it from no other function
# of the file (045_msnd's LoadBankData) is still the function other units call; it is made global in stage 2.
# -ftrivial-auto-var-init=zero: some game functions read locals they never set (check_move hands
# CollisionDetectCobjUnit a vector whose height is whatever the stack held). On the PS2 such a word is a stale PS2
# address, about 1e-38 as a float; the PC build used to keep the game's stack in PS2 RAM for that reason. Every
# local starts at zero instead (native plan Step 9.4). (The stack stays in PS2 RAM for the renderer's names: runtime.c.)
PC_EXTRA = ['-fno-pie', '-fcommon', '-g', '-ffunction-sections', '-fdata-sections',
            '-fno-omit-frame-pointer', '-fno-optimize-sibling-calls', '-fkeep-static-functions',
            '-ftrivial-auto-var-init=zero'] + PC_FP

# The target (--m64, native plan section 13 "64-bit"): the 32-bit program (i386, the default, built exactly as before
# the switch) or the 64-bit one (x86-64). Every compile and link of this script takes march() and pic(); the hosts'
# build scripts read the choice from the link directory (width.txt). On x86-64 a relocatable image needs position-
# independent code: the absolute 32-bit addresses of -fno-pie code (R_X86_64_32S) cannot be relocated above 4 GB,
# so -z notext, which lets the 32-bit image keep them as text relocations, does not apply there.
M64 = False
PIE = True


def march():
    return '-m64' if M64 else '-m32'


def pic():
    return '-fpie' if M64 and PIE else '-fno-pie'


def target_flags(cmd):
    """a compile command of the 32-bit program (pc_syntax.command, PC_EXTRA) made for the chosen target"""
    if not M64:
        return cmd
    return [march() if x == '-m32' else pic() if x == '-fno-pie' else x for x in cmd]


# The host's C runtime, libm and libstdc++ (their names are never stubbed; the link takes libstdc++ by path)
HOST_LIBS32 = ('/usr/lib32/libstdc++.so.6', '/lib32/libc.so.6', '/usr/lib32/libc.so.6', '/usr/lib32/libm.so.6',
               '/lib32/libm.so.6')
HOST_LIBS64 = ('/usr/lib/x86_64-linux-gnu/libstdc++.so.6', '/lib/x86_64-linux-gnu/libc.so.6',
               '/usr/lib/x86_64-linux-gnu/libc.so.6', '/usr/lib/x86_64-linux-gnu/libm.so.6',
               '/lib/x86_64-linux-gnu/libm.so.6')


def host_libs():
    return HOST_LIBS64 if M64 else HOST_LIBS32

# SDK library units compiled for the PC from their matched source: pure C that builds structures and packets, or
# wrote registers (no register page is mapped since native plan Step 9.1). Anything that waits on hardware the PC never changes, the
# kernel, the C runtime and the SIF RPC services stay with port/. Where port/src defines the same function, the
# port's wins (stage 3 weakens the library copy).
# (graphdev left on 2026-12-02: the game calls the renderer's display and image calls instead, port/src/display.c)
# (The VIF and VU device units 216-219, devvu0, devvu1, devvif0 and devvif1, left with their last game callers: lane
# native-libs, 2026-12-02. The packet libraries libgifpk and libvifpk left when port/src stopped writing the frame's
# lists and the natives' jobs into packets: lane native-lists, 2026-12-02.)
PC_LIBRARY_TUS = ()
PC_LIBRARY_KEEP = set()


def pc_library_tu(tu):
    return any(k in tu for k in PC_LIBRARY_TUS)


def safe(uid):
    import hashlib     # a stable name (Python's hash() changes per run, which left stale objects behind)
    return re.sub(r'[^A-Za-z0-9_.+-]+', '_', uid)[-90:] + '_' + hashlib.sha1(uid.encode()).hexdigest()[:8]


def link_items(region):
    """Every unit the PC link compiles: the built game units, the SDK libraries built for PC, and the data units."""
    # 'unmapped': two CMatrix functions the European releases place outside any translation unit's range
    items = pc_syntax.units_for(['game_c', 'game_cpp', 'unmapped'], region)
    items += [it for it in pc_syntax.units_for(['library'], region, pc_library_tu)
              if set(it['functions']) & PC_LIBRARY_KEEP]
    for p in sorted((ROOT / 'src').rglob('_data.c')):
        if 'src/library/' in p.as_posix() and not pc_library_tu(p.parent.name):
            continue   # the SDK/C library is replaced by port/, its data with it (except the libraries built for PC)
        side = json.loads(p.with_name('_data.unit.json').read_text())
        items.append(dict(unit=dict(id='data:' + str(p.relative_to(ROOT)), source=p,
                                    build=dict(tool='cc', args=side.get('compile', []))), group='data'))
    return items


def function_rows(region):
    """The functions of a release: address, name, size (Japan's are in config/tu_map.json, the others' in their
    config/regions/<region>/functions.csv)."""
    if region == 'jp':
        return [dict(address=f['address'] if f['address'].startswith('0x') else '0x' + f['address'], name=f['name'],
                     size=f['size'], tu=u['tu'], group=u['group'])
                for u in json.loads((ROOT / 'config/tu_map.json').read_text())['units'] for f in u['functions']]
    return list(csv.DictReader((ROOT / f'config/regions/{region}/functions.csv').open()))


def compile_unit(item, args, objdir):
    unit = item['unit']
    src = pc_syntax.sdk_copy(unit)
    if src != Path(unit['source']):
        unit = dict(unit, source=src, build=dict(unit['build'], include=list(unit['build'].get('include', [])) +
                                                 [str(Path(item['unit']['source']).parent)]))
    a = argparse.Namespace(**vars(args))
    a.compile, a.extra_flag = True, list(PC_EXTRA) + list(getattr(args, 'more_flags', []))
    if getattr(args, 'pal', False):
        a.extra_flag += ['-D', 'DW2_PAL=1']     # a European release as on the PS2: 50 ticks (include/region.h)
    elif item['group'] == 'game_cpp' and getattr(args, 'region', 'us') in ('eu', 'fr', 'de'):
        # The attract opening (all of game_cpp) is the one part of a European release that keeps its own timing on
        # the PC: its motions and camera paths on the disc are made for 50 steps a second, so its code is built as
        # it is on the PS2 and RunOpening steps it 50 times a second (PC guard there).
        a.extra_flag += ['-D', 'DW2_PAL=1']
    if item['group'] == 'data':
        # A data unit holds only file-scope definitions, and nothing in it uses them: the PC compiler would drop the
        # static ones. Defining `static` away keeps every definition as a global (renamed canonically in stage 2).
        a.extra_flag.append('-Dstatic=')
        # each object in a section of its own (not COMMON), so stage 2 can give it its original alignment
        a.extra_flag.append('-fno-common')
    cmd, cxx = pc_syntax.command(unit, a)
    cmd = target_flags(cmd)
    obj = objdir / (safe(item['unit']['id']) + '.o')
    cmd = [str(obj) if x == '/dev/null' else x for x in cmd]
    binds = getattr(args, 'static_binds', {}).get(item['unit']['id']) if item['group'] != 'data' else None
    r = pc_syntax.compile_with_model(cmd, cxx, pc_model.compiler_of(unit['build'].get('args')),
                                     statics=set(binds) if binds else None)
    ok = r.returncode == 0 and obj.exists()
    return dict(unit=item['unit']['id'], group=item['group'], object=str(obj) if ok else None,
                statics=sorted(getattr(r, 'statics', ())),
                error=None if ok else (r.stderr or r.stdout)[-400:])


def nm(obj):
    out = subprocess.run(['nm', '--defined-only', '-g', obj], capture_output=True, text=True).stdout
    undef = subprocess.run(['nm', '-u', obj], capture_output=True, text=True).stdout
    defined = [(l.split()[1], l.split()[2]) for l in out.splitlines() if len(l.split()) == 3]
    return defined, [l.split()[-1] for l in undef.splitlines() if l.strip()]


# ---------------------------------------------------------------- stage 2: canonical symbols

class Canon:
    """One name per original address: the executable's own name where it is unique, else name__<addr>."""

    def __init__(self, region):
        rows = []
        for r in function_rows(region):
            rows.append((int(r['address'], 0), r['name'], 'func', int(r['size'])))
        inv_path = ROOT / ('config/data_inventory.json' if region == 'jp' else f'config/regions/{region}/data_inventory.json')
        self.data = json.loads(inv_path.read_text())['symbols']
        for s in self.data:
            if s['section']:
                rows.append((int(s['address'], 16), s['name'], 'data', s['size']))
        count = collections.Counter(n for a, n, k, z in rows)
        self.by_addr = {}
        self.starts = []
        for a, n, k, z in sorted(rows):
            name = n if count[n] == 1 else '%s__%x' % (n, a)
            if a not in self.by_addr or k == 'func':
                self.by_addr[a] = (name, k, z)
        self.starts = sorted(self.by_addr)
        self.aliases = {}

    def name(self, address):
        """Canonical symbol for an address: a symbol's own name at its start, else an alias base+offset."""
        if address in self.by_addr:
            return self.by_addr[address][0]
        import bisect
        i = bisect.bisect_right(self.starts, address) - 1
        if i >= 0:
            base = self.starts[i]
            n, k, z = self.by_addr[base]
            if address < base + max(z, 1):
                alias = 'dw2_at_%x' % address
                self.aliases[alias] = (n, address - base)
                return alias
        alias = 'dw2_abs_%x' % address
        # an address the PS2 image has no symbol at (the VU programs' in .vutext/.vudata, which the old packet path
        # names: plain numbers since native plan 9.6, nothing is loaded there; docs/pc_port/native/memory/port.md)
        self.aliases[alias] = (None, address)
        return alias


WRITABLE = ('.bss', '.sbss', '.data', '.sdata')

def static_binds(evidence):
    """{unit id: {name: address}}: the unit's file-local variables in a writable section that the PS2 link bound
    to an address (the section's base from the link evidence, the variable's offset from the PS2 object). They are
    the storage other units name there: tools/pc_port/pc_statics.py makes them declarations, stage 2 binds them."""
    out = {}
    for o in json.loads((Path(evidence) / 'objects.json').read_text()):
        if o.get('error') or not o.get('object'):
            continue
        secs = {}
        for f in o['functions']:
            for r in f['checker'].get('relocations', []):
                kind, _, what = r['binding'].partition(':')
                if kind in ('derived_section', 'explicit_section') and what in WRITABLE:
                    secs[what] = int(r['symbol_address'], 16)
        if not secs:
            continue
        obj = Path(o['object'])
        if not obj.is_absolute():
            obj = Path(evidence) / obj
        text = subprocess.run(['readelf', '-sSW', str(obj)], capture_output=True, text=True).stdout
        index, binds = {}, {}
        for l in text.splitlines():
            p = l.replace('[ ', '[').split()
            if len(p) > 2 and p[0].startswith('[') and p[0].endswith(']') and p[1] in secs:
                index[p[0][1:-1]] = p[1]
            if (len(p) >= 8 and p[0].rstrip(':').isdigit() and p[3] in ('OBJECT', 'NOTYPE') and p[4] == 'LOCAL'
                    and p[6] in index and re.fullmatch(r'[A-Za-z_]\w*', p[7]) and not p[7].startswith('gcc2_')):
                binds[p[7]] = secs[index[p[6]]] + int(p[1], 16)
        if binds:
            out[o['id']] = binds
    return out


def evidence_units(evidence):
    """{unit id: (EE object path, [ledger functions (symbol, address)], [(symbol, address) references])}."""
    out = {}
    for o in json.loads((Path(evidence) / 'objects.json').read_text()):
        if o.get('error'):
            continue
        funcs, refs = [], []
        for f in o['functions']:
            c = f['checker']
            if f.get('tier') == 'inline-copy':
                continue
            funcs.append((c.get('object_symbol') or f['symbol'], f['address']))
            for r in c.get('relocations', []):
                kind = r['binding'].split(':')[0]
                if r.get('symbol') and kind in ('reference_symbol', 'explicit_symbol', 'common_symbol'):
                    refs.append((r['symbol'], int(r['symbol_address'], 16)))
        out[o['id']] = (o.get('object'), funcs, refs)
    return out


# What stages 2, 2b and 3 did to each object, in order: tools/pc_port/pc_win.py does the same to the objects it
# compiles for Windows (win_plan.json), so both programs are linked from the same decisions.
WIN_OPS = collections.defaultdict(list)


def objcopy(obj, renames, localize=(), weaken=(), globalize=()):
    WIN_OPS[str(obj)].append(dict(renames=dict(renames), localize=list(localize), weaken=list(weaken),
                                  globalize=list(globalize)))
    args = []
    if renames:
        f = Path(str(obj) + '.ren')
        f.write_text(''.join('%s %s\n' % kv for kv in renames.items()))
        args += ['--redefine-syms=' + str(f)]
    for n in localize:
        args += ['--localize-symbol=' + n]
    for n in weaken:
        args += ['--weaken-symbol=' + n]
    if args:
        r = subprocess.run(['objcopy'] + args + [str(obj)], capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError('objcopy: ' + r.stderr[-300:])
    if globalize:
        g = Path(str(obj) + '.glob')
        g.write_text(''.join(n + '\n' for n in globalize))
        r = subprocess.run(['objcopy', '--globalize-symbols=' + str(g), str(obj)], capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError('objcopy: ' + r.stderr[-300:])


def section_of(obj):
    """{symbol: section name} for the symbols an object defines in a section (COMMON and absolute ones left out)."""
    secs = {}
    for l in subprocess.run(['readelf', '-SW', obj], capture_output=True, text=True).stdout.splitlines():
        m = re.match(r'\s*\[\s*(\d+)\]\s+(\S+)', l)
        if m:
            secs[m.group(1)] = m.group(2)
    out = {}
    for l in subprocess.run(['readelf', '-sW', obj], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) >= 8 and p[0].rstrip(':').isdigit() and p[6].isdigit():
            out[p[7]] = secs.get(p[6])
    return out


def symbols(obj):
    """[(name, bind, type, defined)] from readelf -s (locals included)."""
    out = subprocess.run(['readelf', '-sW', obj], capture_output=True, text=True).stdout
    res = []
    for l in out.splitlines():
        p = l.split()
        if len(p) >= 8 and p[0].rstrip(':').isdigit():
            res.append((p[7], p[4], p[3], p[6] != 'UND'))
    return res


def stage2(built, a, out):
    canon = Canon(a.region)
    ev = evidence_units(a.evidence)
    # the statics made declarations (pc_statics.py): references to the object at their PS2 address
    nbound = 0
    for b in built:
        binds = getattr(a, 'static_binds', {}).get(b['unit'], {})
        if b.get('statics') and b['unit'] in ev:
            ev[b['unit']][2].extend((n, binds[n]) for n in b['statics'])
            nbound += len(b['statics'])
    print('stage 2: shared statics bound to their PS2 address:', nbound,
          sorted({n for b in built for n in b.get('statics') or ()}))
    owned_funcs = {}
    for uid, (eo, funcs, refs) in ev.items():
        for sym, addr in funcs:
            owned_funcs[canon.name(addr)] = uid
    # data units: TU -> {symbol name: address}
    data_by_tu = collections.defaultdict(dict)
    for s in canon.data:
        if s['section']:
            data_by_tu[s['tu']][s['name']] = int(s['address'], 16)
    stats = collections.Counter()
    # C++: pair the PC (Itanium) names with the executable's GCC 2.9 names by demangled signature.
    cache = {b['object']: symbols(b['object']) for b in built if b['object']}
    itanium = sorted({n for syms in cache.values() for n, bind, t, d in syms if n.startswith('_Z')})
    filt = subprocess.run(['c++filt'], input='\n'.join(itanium), capture_output=True, text=True).stdout.splitlines()
    pc_sig = {n: gcc2_demangle.normalize(d) for n, d in zip(itanium, filt)}
    by_sig, by_qual = {}, collections.defaultdict(set)
    for addr, (name, kind, size) in canon.by_addr.items():
        base = re.sub(r'__[0-9a-f]+$', '', name) if name not in canon.by_addr else name
        dm = gcc2_demangle.demangle(name) or gcc2_demangle.demangle(re.sub(r'__[0-9a-f]+$', '', name))
        if not dm:
            continue
        sig = gcc2_demangle.normalize(dm)
        by_sig.setdefault(sig, name)
        by_qual[re.sub(r'\(.*$', '', sig).replace('void ', '', 1)].add(name)
    # The allocation operators have names of their own in GCC 2.9 (no signature to pair by; before this map
    # `operator new(unsigned)` paired with the only "operator new" it found, the placement one).
    runtime = {'_Znwj': '__builtin_new', '_Znaj': '__builtin_vec_new', '_ZdlPv': '__builtin_delete',
               '_ZdaPv': '__builtin_vec_delete', '_ZnwjPv': '__nw__FUiPv', '_ZnajPv': '__vn__FUiPv'}
    if M64:     # (size_t is unsigned long on x86-64: operator new(unsigned long))
        runtime.update({'_Znwm': '__builtin_new', '_Znam': '__builtin_vec_new', '_ZnwmPv': '__nw__FUiPv',
                        '_ZnamPv': '__vn__FUiPv'})
    def cxx_target(n):
        if n in runtime:
            return runtime[n]
        sig = pc_sig.get(n)
        if not sig:
            return None
        if sig in by_sig:
            return by_sig[sig]
        q = by_qual.get(re.sub(r'\(.*$', '', sig).replace('void ', '', 1))
        if q and len(q) == 1:
            return next(iter(q))
        return None
    dtor_shims, dtor_wraps = {}, {}
    for b in built:
        if not b['object']:
            continue
        obj = b['object']
        syms = cache[obj]
        names = {n for n, bind, t, d in syms}
        if b['group'] == 'data':
            tu = json.loads(Path(b['unit'][len('data:'):]).with_name('_data.unit.json').read_text())['tu']
            ren, glob = {}, []
            for n, bind, t, d in syms:
                base = n.split('.')[0] if n not in data_by_tu[tu] else n
                if d and t == 'OBJECT' and n in data_by_tu[tu]:
                    target = canon.name(data_by_tu[tu][n])
                    if target in ren.values():      # two original names at one address: keep the second apart
                        target = '%s__%x' % (n, data_by_tu[tu][n])
                    ren[n] = target
                    if bind == 'LOCAL':
                        glob.append(ren[n])
            objcopy(obj, ren, globalize=glob)
            b['ren'] = ren
            stats['data symbols renamed'] += len(ren)
            # The definitions are untyped byte arrays: give each object's section the alignment of its original
            # address (VU0 and DMA code reads 16-byte vectors with aligned instructions), capped at 64.
            align = {}
            secmap = section_of(obj)
            for n, addr in data_by_tu[tu].items():
                sec = secmap.get(ren.get(n, n))
                if sec and sec.startswith('.'):
                    al = min(addr & -addr, 64) if addr else 64
                    if al > 4:
                        align[sec] = max(al, align.get(sec, 0))
                        WIN_OPS[str(obj)].append(dict(align={ren.get(n, n): al}))   # (pc_win.py: by symbol)
            if align:
                r = subprocess.run(['objcopy'] + ['--set-section-alignment=%s=%d' % kv for kv in sorted(align.items())]
                                   + [obj], capture_output=True, text=True)
                if r.returncode:
                    raise RuntimeError('objcopy: ' + r.stderr[-300:])
                stats['data sections aligned'] += len(align)
            continue
        e = ev.get(b['unit'])
        if not e:
            stats['units without evidence'] += 1
            continue
        eo, funcs, refs = e
        ren = {}
        mine = set()
        for sym, addr in funcs:
            if sym in names and canon.name(addr) not in ren.values():
                ren[sym] = canon.name(addr)
                mine.add(ren[sym])
            elif sym not in names:
                stats['ledger function under a C++ name (paired below)'] += 1
        for sym, addr in refs:
            if sym in names and sym not in ren:
                target = canon.name(addr)
                if target in ren.values() and ren.get(sym) != target:
                    # two names of this object bound to one address: alias the second through the linker script
                    alias = 'dw2_alias_%s_%x' % (re.sub(r'[^A-Za-z0-9_]', '_', sym), addr)
                    canon.aliases[alias] = (target, 0)
                    target = alias
                ren[sym] = target
        # Complete-object constructor/destructor variants (C1, D1) first: they take the GCC 2.9 name (which has a
        # single constructor and destructor); C2/D0/D2 keep their Itanium names.
        order = sorted(syms, key=lambda x: (0 if re.search(r'(C1|D1)E', x[0]) else 1, x[0]))
        for n, bind, t, d in order:
            if n.startswith('_Z') and n not in ren:
                target = cxx_target(n)
                if target and target in ren.values():
                    continue
                if target:
                    ren[n] = target
                    stats['C++ names mapped'] += 1
                    if d and any(target == canon.name(addr) for sym, addr in funcs):
                        mine.add(target)
        # Destructors. GCC 2.9's take a second argument, `__in_chrg`: bit 0 says "and free the object". The hand-
        # written units pass and read it; a modern compiler's calls pass nothing there (it calls operator delete
        # itself) and its destructors read nothing. So a call from here to a GCC 2.9 destructor goes through a shim
        # that passes 0 (3 for the deleting variant, D0), and a destructor this unit owns gets a wrapper under the
        # GCC 2.9 name that frees when asked. (Without this a member's destructor read whatever was on the stack:
        # CTexture's freed half of the texture it was part of, and the heap's free list became a ring.)
        for n, bind, t, d in syms:
            m = re.fullmatch(r'_ZN.*D([012])Ev', n)
            if not m:
                continue
            target = ren.get(n) or cxx_target(n)
            if not target or not target.startswith(('_$_', '_._')):
                continue
            tag = re.sub(r'\W', '_', target)
            if not d:
                flags = 3 if m.group(1) == '0' else 0
                ren[n] = 'dw2_dtor%d_%s' % (flags, tag)
                dtor_shims[ren[n]] = (target, flags)
            elif ren.get(n) == target and target in mine and bind == 'GLOBAL':
                ren[n] = 'dw2_dtorbody_' + tag
                dtor_wraps[target] = ren[n]
                mine.discard(target)
                mine.add(ren[n])
            elif ren.get(n) == target and bind == 'WEAK' and m.group(1) == '1':
                # A template's destructor (CU::CPtrArray<T, N>, _CVector<T>): weak, and every unit that
                # instantiates it has a copy. Each copy takes the same body name, so they still fold into one,
                # and the one wrapper under the GCC 2.9 name frees when asked, as GCC 2.9's own does:
                # `_$_9CVector3N(p, 3)` (a C unit) hands its argument on to `_CVector<CVector>`'s.
                ren[n] = 'dw2_dtorbody_' + tag
                dtor_wraps[target] = ren[n]
        # Helpers this unit defines but does not own: local if another unit owns them, else weak.
        localize, weaken = [], []
        for n, bind, t, d in syms:
            if not d or bind != 'GLOBAL':
                continue
            final = ren.get(n, n)
            if final in mine:
                continue
            if t == 'FUNC':
                (localize if final in owned_funcs or n.startswith('_Z') else weaken).append(final)
            elif t == 'OBJECT':
                weaken.append(final)
        # A ledger function written `static` in its source (045_msnd's LoadBankData, called from LoadBankSet) is a
        # local symbol: the PS2 link places it by address, but other PC objects can only bind to a global one.
        glob = sorted({ren[n] for n, bind, t, d in syms if d and bind == 'LOCAL' and t == 'FUNC' and ren.get(n) in mine})
        objcopy(obj, ren, globalize=glob)
        objcopy(obj, {}, localize=localize, weaken=weaken)
        stats['static ledger functions made global'] += len(glob)
        b['ren'] = ren
        stats['references renamed'] += len(ren)
        stats['helpers localized'] += len(localize)
        stats['definitions weakened'] += len(weaken)
    text = ['/* GENERATED by tools/pc_port/pc_link.py: GCC 2.9 destructors and a modern compiler (see stage 2). */',
            'void __builtin_delete(void *);']
    cname = {}
    for k, (target, body) in enumerate(sorted(dtor_wraps.items())):
        cname[target] = 'dw2_w%d' % k
        text += ['void dw2_b%d(void *) __asm__("%s");' % (k, body),
                 'void dw2_w%d(void *self, int flags) __asm__("%s");' % (k, target),
                 'void dw2_w%d(void *self, int flags) { dw2_b%d(self); if (flags & 1) __builtin_delete(self); }' % (k, k)]
    for k, (shim, (target, flags)) in enumerate(sorted(dtor_shims.items())):
        if target not in cname:
            cname[target] = 'dw2_t%d' % k
            text.append('void dw2_t%d(void *self, int flags) __asm__("%s");' % (k, target))
        text.append('void %s(void *self) { %s(self, %d); }' % (shim, cname[target], flags))
    (out / 'dtor_shims.c').write_text('\n'.join(text) + '\n')
    r = subprocess.run([a.cc, march(), '-O1', '-g', pic(), '-w', '-fno-omit-frame-pointer', '-fno-optimize-sibling-calls',
                        '-c', str(out / 'dtor_shims.c'), '-o', str(out / 'dtor_shims.o')], capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError('destructor shim compile failed: ' + r.stderr[-800:])
    built.append(dict(unit='dtor_shims', group='abi', object=str(out / 'dtor_shims.o'), error=None))
    print('stage 2: destructors: %d calls into GCC 2.9 destructors shimmed, %d owned destructors wrapped'
          % (len(dtor_shims), len(dtor_wraps)))
    lines = ['/* Aliases for references into the middle of an object or to absolute addresses. */']
    # An address inside an object (symbol + offset) is assigned inside an output section: at the top level of a
    # script ld makes `sym + n` an absolute symbol, which a relocatable image (PIE, the default since native plan
    # Step 9.6) does not relocate: the reference then reads the link-time address (seen: pad_bit_mapping, gstatus +
    # 256, read as zeros, and START did nothing). An absolute address (dw2_abs_*: the VU programs' EE addresses,
    # names only) stays a plain number.
    for alias, (base, off) in sorted(canon.aliases.items()):
        if not base:
            lines.append('%s = 0x%x;' % (alias, off))
    (out / 'aliases.ld').write_text('\n'.join(lines) + '\n')
    # (link_script puts these in the program's .data output section)
    (out / 'aliases_inner.ld').write_text(''.join('    %s = %s + %d;\n' % (alias, base, off)
                                                  for alias, (base, off) in sorted(canon.aliases.items()) if base))
    print('stage 2:', dict(stats), ' aliases:', len(canon.aliases))


# ---------------------------------------------------------------- stage 2b: the calls' prototypes

def abi_stage(built, a, out):
    """Check that every call's declaration agrees with the definition on i386 (tools/pc_port/abi_shims.py).

    Until 2026-12-01 a call whose declaration disagreed was sent through a generated shim with the caller's
    prototype, and port/src/passthrough.c held four functions that forwarded their caller's registers. The
    declarations are now corrected in the sources under the PC guard (native plan, Step 10.3), so a disagreement
    stops the link: abi_report.json lists it, and its declaration is to be corrected the same way."""
    code = [b for b in built if b['object'] and b['group'] != 'data']
    abi_shims.CLASSIFY64 = M64          # (x86-64: structures by value by their eight-byte classes)
    abi = 'sysv64' if M64 else 'i386'
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        sigs = list(ex.map(lambda b: abi_shims.object_sigs(b['object']), code))
    defs = collections.defaultdict(collections.Counter)
    for b, (d, c) in zip(code, sigs):
        ren = b.get('ren', {})
        for n, sig in d.items():
            defs[ren.get(n, n)][repr(sig)] += 1
    report, kinds_count = [], collections.Counter()
    win64 = []          # --m64: the same calls with the Windows program's rules (Microsoft x64)
    classes = set()
    unproto = []        # (unit, name in the source, final name, parameters of the definition): unprototyped calls
    for b, (d, c) in zip(code, sigs):
        ren = b.get('ren', {})
        for n, csig in c.items():
            final = ren.get(n, n)
            if final not in defs:
                # (a call the compiler made itself, a structure copy's memcpy, has a declaration without parameters)
                if M64 and final in abi_shims.LIBC64 and csig[3] and csig[1]:
                    # a call into the C library: its size_t is 8 bytes (a unit's own `unsigned int` passes 4)
                    dsig = abi_shims.LIBC64[final]
                    kinds = abi_shims.compare(dsig, csig, abi)
                    if kinds:
                        for k in kinds:
                            kinds_count[k] += 1
                        report.append(dict(kind=sorted(kinds), callee=final + ' (C library)', unit=b['unit'],
                                           definition=dsig, caller=csig))
                continue
            dsig = eval(defs[final].most_common(1)[0][0])
            if not csig[3]:
                if any(p[0] in 'fsv' or p in ('i8s', 'i8u') for p in dsig[1]):
                    report.append(dict(kind=['unprototyped'], callee=final, unit=b['unit'], definition=dsig,
                                       caller=csig))
                    kinds_count['unprototyped'] += 1
                if dsig[1] and not dsig[2]:
                    unproto.append((b, n, final, len(dsig[1])))
                continue
            if M64:
                wk = abi_shims.compare(dsig, csig, 'win64')
                if wk:
                    win64.append(dict(kind=sorted(wk), callee=final, unit=b['unit'], definition=dsig, caller=csig))
            kinds = abi_shims.compare(dsig, csig, abi)
            if not kinds:
                continue
            for k in kinds:
                kinds_count[k] += 1
            report.append(dict(kind=sorted(kinds), callee=final, unit=b['unit'], definition=dsig, caller=csig))
    (out / 'abi_report.json').write_text(json.dumps(report, indent=1) + '\n')
    a.abi_calls = [(b, {ren_n: csig for ren_n, csig in ((b.get('ren', {}).get(n, n), cs) for n, cs in c.items())})
                   for b, (d, c) in zip(code, sigs)]
    a.abi_defs = set(defs)
    if M64:
        # (not a stop for the Linux program; pc_win.py refuses a 64-bit Windows program while it lists a call)
        (out / 'abi_report_win64.json').write_text(json.dumps(win64, indent=1) + '\n')
        print('stage 2b: %d calls disagree with their definition under the Windows program\'s rules (Microsoft x64, '
              'abi_report_win64.json)' % len(win64))
    def stop(text):
        # (--keep-going: link anyway, to see what else the program needs; such a program is not one to run)
        if not getattr(a, 'keep_going', False):
            raise RuntimeError(text)
        print('stage 2b: NOT RUNNABLE, linked for the record only (--keep-going):', text.split('\n')[0])
    if report:
        stop('%d calls whose declaration disagrees with the definition on %s (%s; %s): correct '
             'the declaration under the PC guard (native plan, 10.3)\n  ' % (
                 len(report), abi, dict(kinds_count), out / 'abi_report.json') +
             '\n  '.join('%s calls %s: %s' % (r['unit'].split('@')[0], r['callee'], ','.join(r['kind']))
                         for r in report[:40]))
    else:
        print('stage 2b: every call agrees with its definition on %s (abi_report.json is empty)' % abi)
    text = ['/* GENERATED by tools/pc_port/pc_link.py (abi_shims.py): the narrow returns below. */']
    # Unprototyped calls with too few arguments (abi_shims.py, the module text): none may reach the link.
    sources = {}
    def source_of(obj):
        if obj not in sources:
            name = abi_shims.cu_source(obj)
            path = (Path(name) if Path(name).is_absolute() else ROOT / name) if name else None
            sources[obj] = path.read_text(encoding='latin1') if path and path.suffix == '.c' and path.exists() else None
        return sources[obj]
    short = []
    for b, n, final, want in unproto:
        src = source_of(b['object'])
        if src is None:
            continue                    # C++ (always prototyped: its DWARF just does not say so), or generated
        for line, passed in abi_shims.short_calls(src, n, want):
            short.append('%s: line %d: %s is called with %d argument%s and takes %d'
                         % (b['unit'], line, n, passed, '' if passed == 1 else 's', want))
    if short:
        stop('unprototyped calls that pass fewer arguments than the function takes (on the PC the '
             'callee reads stack words nobody wrote; give the call its arguments under a PC guard):\n  '
             + '\n  '.join(sorted(set(short))))
    else:
        print('stage 2b: %d unprototyped calls checked: every one passes all the arguments its function takes'
              % len(unproto))
    # Narrow returns. A function that returns bool, char or short leaves the rest of the register as it is on
    # i386; on the EE the callee extends the value to the whole register, and the game reads such a result as an
    # int wherever a declaration says so. The shims above cover the calls made by name. A call through a vtable
    # or a function pointer has no name to redirect: the European opening's fifth scene (`bool CScene05::
    # Update()`, read as an int by RunOpening through the scene's vtable) never ended, because the upper bytes of
    # its "false" were not zero. So every such function, where exactly one unit defines it, is renamed in its own
    # object, and the name everybody else uses is a wrapper that calls it and returns the value extended.
    owners = collections.defaultdict(list)
    for b, (d, c) in zip(code, sigs):
        ren = b.get('ren', {})
        for n, sig in d.items():
            owners[ren.get(n, n)].append((b, sig))
    narrow, skipped = [], collections.Counter()
    by_obj = collections.defaultdict(dict)
    globals_of = {}
    for final in sorted(owners):
        if len(owners[final]) != 1:
            continue
        b, (ret, params, variadic, proto) = owners[final][0]
        if ret not in ('i1s', 'i1u', 'i2s', 'i2u'):
            continue
        if variadic or any(q[0] == 's' for q in params):
            skipped['variadic or a struct by value'] += 1
            continue
        if b['object'] not in globals_of:
            globals_of[b['object']] = {n for kind, n in nm(b['object'])[0] if kind == 'T'}
        if final not in globals_of[b['object']]:
            skipped['not a global function of its object'] += 1
            continue
        k = hashlib.sha1(final.encode()).hexdigest()[:10]
        real = 'dw2_nr_' + k
        by_obj[b['object']][final] = real
        proto_c = ', '.join(abi_shims.ctype(q) for q in params) or 'void'
        named = ', '.join('%s a%d' % (abi_shims.ctype(q), i) for i, q in enumerate(params)) or 'void'
        wide = 'unsigned int' if ret[-1] == 'u' else 'int'
        narrow += ['%s dw2_nrr_%s(%s) __asm__("%s");' % (abi_shims.ctype(ret), k, proto_c, real),
                   '%s dw2_nrw_%s(%s) __asm__("%s");' % (wide, k, named, final),
                   '%s dw2_nrw_%s(%s) { return dw2_nrr_%s(%s); }' % (wide, k, named, k, ', '.join('a%d' % i for i in range(len(params))))]
        classes |= set(params)
    for obj, renames in by_obj.items():
        objcopy(obj, renames)
    print('stage 2b: %d functions with a narrow return are extended for every caller%s'
          % (len(narrow) // 3, (' (not: %s)' % dict(skipped)) if skipped else ''))
    text += abi_shims.struct_decls(classes)
    text += ['/* narrow returns, extended as the EE does it (pc_link.py, abi_stage) */'] + narrow
    (out / 'abi_shims.c').write_text('\n'.join(text) + '\n')
    so = out / 'abi_shims.o'
    r = subprocess.run([a.cc, march(), '-O1', '-g', pic(), '-w', '-fno-omit-frame-pointer'] + PC_FP +
                       ['-c', str(out / 'abi_shims.c'), '-o', str(so)],
                       capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError('narrow-return wrappers: compile failed: ' + r.stderr[-800:])
    built.append(dict(unit='abi_shims', group='abi', object=str(so), error=None))


# ---------------------------------------------------------------- stage 3: runtime, stubs, link

# Where the program's code goes: outside the PS2 RAM window, between the GS registers and the uncached mirror.
CODE_BASE = 0x13000000


def link_script(cc, pie=False, inner=''):
    """The linker's default i386 script with the code (.init, .plt, .text, .fini) moved after .bss, to CODE_BASE.

    Everything the game can hand to DMA (read-only data, data, bss, and the heap after them) stays in the RAM
    window, whose DMA addresses are the low 25 bits. Code is never transferred, and outside the window it leaves the
    heap as large as on the PS2: the PC image's code is 1.5 MB, its data larger than the PS2's, and the US PS2
    heap from _end to the stack is 27 MB."""
    r = subprocess.run([cc, march(), '-Wl,--verbose', '-x', 'c', '/dev/null', '-o', '/dev/null'], capture_output=True,
                       text=True)
    text = r.stdout
    lines = text.split('\n')
    marks = [i for i, l in enumerate(lines) if l.startswith('=====')]
    if len(marks) < 2:
        raise RuntimeError('no default linker script from ' + cc)
    s = '\n'.join(lines[marks[0] + 1:marks[1]])

    def cut(s, first, last_line):
        """remove the text from `first` to the end of the line that starts with `last_line`; return both"""
        begin = s.index(first)
        end = s.index('\n', s.index(last_line, begin)) + 1
        return s[:begin] + s[end:], s[begin:end]
    # the dynamic linking tables (large: -rdynamic exports every name), the code, and the unwind tables
    s, dynamic = cut(s, '  .interp         :', '  .relr.dyn :')
    s, code = cut(s, '  .init           :', '  PROVIDE (etext = .);')
    s, unwind = cut(s, '  .eh_frame_hdr   :', '  .exception_ranges   : ONLY_IF_RO')
    at = s.index('  . = DATA_SEGMENT_END (.);') + len('  . = DATA_SEGMENT_END (.);')
    # the bounds of the data (from .rodata) and of the code, for the tick digest's canonical words (heap.c)
    s = s.replace('  .rodata         :', '  PROVIDE (__dw2_data_start = ADDR (.rodata));\n  .rodata         :', 1)
    # addresses inside objects (stage 2's aliases_inner.ld) are assigned in .data, so that they are relative to the
    # image: at the top level of a script ld makes `sym + n` absolute, which a relocatable image does not relocate
    if inner:
        if '    SORT(CONSTRUCTORS)\n  }' not in s:
            raise RuntimeError('no .data output section in the default linker script of ' + cc)
        s = s.replace('    SORT(CONSTRUCTORS)\n  }', '    SORT(CONSTRUCTORS)\n' + inner + '  }', 1)
    at = s.index('  . = DATA_SEGMENT_END (.);') + len('  . = DATA_SEGMENT_END (.);')
    # the code: at CODE_BASE in the fixed layout; in a relocatable image (--pie) on the next page, at no address
    start = '  . = ALIGN(CONSTANT (MAXPAGESIZE));' if pie else '  . = 0x%08x;' % CODE_BASE
    return (s[:at] + '\n' + start + '\n  PROVIDE (__dw2_code_start = .);\n' + dynamic +
            '  . = ALIGN(CONSTANT (MAXPAGESIZE));\n' + code + '  PROVIDE (__dw2_code_end = .);\n' +
            '  . = ALIGN(CONSTANT (MAXPAGESIZE));\n' + unwind + s[at:])


def port_abi(port_objs, a, out):
    """--m64: the game's calls into port/src (the SDK's functions the port defines, its own dw2_ entry points) with
    x86-64's rules, as stage 2b checks the calls between game units: a pointer the game passes as an int (the EE's
    4-byte pointers) is cut to its low half on x86-64. abi_report_port.json; a stop unless --keep-going."""
    defs = {}
    for o in port_objs:
        d, c = abi_shims.object_sigs(str(o))
        for n, sig in d.items():
            defs.setdefault(n, sig)
    report = []
    for b, calls in getattr(a, 'abi_calls', []):
        for n, csig in calls.items():
            if n in getattr(a, 'abi_defs', ()) or n not in defs or not csig[3]:
                continue
            if not csig[1] and defs[n][1]:
                continue        # (an implicit declaration without parameters: operator new as C++ calls it)
            kinds = abi_shims.compare(defs[n], csig, 'sysv64')
            if kinds:
                report.append(dict(kind=sorted(kinds), callee=n + ' (port)', unit=b['unit'], definition=defs[n],
                                   caller=csig))
    (out / 'abi_report_port.json').write_text(json.dumps(report, indent=1) + '\n')
    if report:
        text = ('%d calls of the game into port/src disagree with the port\'s definition on x86-64 (%s): %s'
                % (len(report), out / 'abi_report_port.json',
                   ', '.join(sorted({'%s (%s)' % (r['callee'], ','.join(r['kind'])) for r in report})[:30])))
        if not getattr(a, 'keep_going', False):
            raise RuntimeError(text)
        print('stage 3: NOT RUNNABLE (--keep-going):', text)
    else:
        print('stage 3: every call of the game into port/src agrees with its definition on x86-64')


def region_define(region):
    """DW2_REGION=<n> for the port's own sources (port/src), as the game units get it (include/region.h)."""
    return 'DW2_REGION=%d' % ('jp', 'us', 'eu', 'fr', 'de').index(region)


def stage3(built, a, out, defs, unresolved):
    """Compile port/src, stub everything still unresolved, alias inline copies, and link DIR/dw2."""
    pobj = out / 'port'
    pobj.mkdir(exist_ok=True)
    port_objs, provided = [], set()
    # (The VU1 microprograms were compiled to C here by tools/pc_port/vu_compile.py for port/src/vu.c until Step 6:
    # every VU1 program is C in port/src now, and vu.c has no VU1.)
    vuc = []

    def port_compile(src, o, extra):
        cc = a.cxx if src.suffix == '.cpp' else a.cc
        cmd = [cc, march(), '-g', '-O2', pic(), '-w'] + PC_FP + ['-nostdinc', '-I', str(ROOT / 'port/include'),
               '-I', str(ROOT / 'include'), '-D', 'DW2_PLATFORM=1', '-D', region_define(a.region)] + \
              (['-D', 'DW2_PAL=1'] if a.pal else []) + vuc + extra + ['-c', str(src), '-o', str(o)]
        # an object is kept while nothing it was made from has changed
        pre = subprocess.run(cmd[:-4] + ['-E', str(src)], capture_output=True)
        key = hashlib.sha256(' '.join(cmd).encode() + pre.stdout).hexdigest()
        stamp = Path(str(o) + '.key')
        if pre.returncode == 0 and o.exists() and stamp.exists() and stamp.read_text() == key:
            return None
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode:
            return r.stderr[-600:]
        stamp.write_text(key)
        return None

    port_srcs = sorted((ROOT / 'port/src').rglob('*.c')) + sorted((ROOT / 'port/src').rglob('*.cpp'))
    # (port/ for the Windows host, port_win/, was compiled here until native plan Step 14.4: the Windows program is
    # compiled by MinGW from win_plan.json, tools/pc_port/pc_win.py)
    work = [(src, pobj / (src.stem + '.o'), []) for src in port_srcs]
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        errs = list(ex.map(lambda w: port_compile(*w), work))
    for (src, o, extra), e in zip(work, errs):
        if e:
            raise RuntimeError('port compile failed: %s\n%s' % (src, e))
    for src in port_srcs:
        o = pobj / (src.stem + '.o')
        port_objs.append(o)
        provided |= {n for k, n in nm(str(o))[0]}
    if M64:
        port_abi(port_objs, a, out)
    canon_data = {}
    inv_path = ROOT / ('config/data_inventory.json' if a.region == 'jp' else f'config/regions/{a.region}/data_inventory.json')
    for sd in json.loads(inv_path.read_text())['symbols']:
        canon_data.setdefault(sd['name'], sd['size'])
    known = set(defs) | provided
    # Names the host C runtime, libm and libstdc++ define are left to them (never stubbed).
    host = {'_start', '__dso_handle', '_init', '_fini', 'environ', '__libc_csu_init',
            '_GLOBAL_OFFSET_TABLE_'}       # (the linker's: position-independent code, --m64)
    for lib in host_libs():
        if Path(lib).exists():
            r = subprocess.run(['nm', '-D', '--defined-only', lib], capture_output=True, text=True)
            host |= {l.split()[-1].split('@')[0] for l in r.stdout.splitlines() if l.strip()}
    aliases = []
    stubs = ['/* GENERATED by tools/pc_port/pc_link.py: every symbol nothing defines yet. A function logs its first',
             '   call and returns 0; data is zero-filled at its EE size. Replaced as port/ implements them. */',
             'void dw2_stub_report(const char *);']
    nstub = collections.Counter()
    for k, n in enumerate(sorted(unresolved)):
        if n in provided:
            continue
        m = re.match(r'(.+)__[0-9a-f]{5,}$', n)
        if m and m.group(1) in known:
            aliases.append('%s = %s;' % (n, m.group(1)))    # an inline copy: the same function
            nstub['inline copies aliased'] += 1
            continue
        if n in host:
            nstub['host C/C++ runtime'] += 1
            continue
        size = canon_data.get(n)
        if n.startswith('__ti') or (size and not n.startswith('_GLOBAL_')):
            stubs.append('unsigned char dw2_d%d[%d] __asm__("%s") __attribute__((aligned(16)));' % (k, max(size or 16, 4), n))
            nstub['data'] += 1
        else:
            stubs.append('static int dw2_h%d; int dw2_f%d() __asm__("%s");' % (k, k, n))
            stubs.append('int dw2_f%d() { if (!dw2_h%d++) dw2_stub_report("%s"); return 0; }' % (k, k, n))
            nstub['functions'] += 1
    (out / 'stubs.c').write_text('\n'.join(stubs) + '\n')
    so = pobj / 'stubs.o'
    r = subprocess.run([a.cc, march(), '-g', pic(), '-w', '-c', str(out / 'stubs.c'), '-o', str(so)], capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError('stub compile failed: ' + r.stderr[-600:])
    # The port's definitions override the library units built for PC (and any game copy): weaken those.
    for b in built:
        if b['object']:
            mine = {n for k, n in nm(b['object'])[0]} & provided
            if mine:
                objcopy(b['object'], {}, weaken=sorted(mine))
    with open(out / 'aliases.ld', 'a') as f:
        f.write('\n'.join(aliases) + '\n')
    # The PS2 program's start-up list (__CTOR_LIST__: thirteen functions, called last to first before main) is not
    # walked on the PC: a unit a modern compiler compiled runs its own start-up code. But where the matched source
    # is the start-up function itself, written out by hand under its GCC 2.9 name (`extern "C" void
    # _GLOBAL_$I$g_sprite()`), nothing called it: the opening's loading sprite kept an empty GIF tag, the effect and
    # light tables stayed zero. They are called here, in the PS2's order, before the compiler's own.
    order = []
    src001 = ROOT / 'src/library/001_ccoai8hO/_data.c'
    if src001.exists():
        m = re.search(r'__CTOR_LIST__\[\d+\]\s*=\s*\{(.*?)\};', src001.read_text(), re.S)
        if m:
            order = re.findall(r'sym__GLOBAL__I_(\w+)', m.group(1))[::-1]
    have = {}
    for b in built:
        if b['object']:
            for kind, n in nm(b['object'])[0]:
                if kind == 'T' and n.startswith('_GLOBAL_$I$'):
                    have[re.sub(r'\W', '_', n[len('_GLOBAL_$I$'):])] = n
    calls = [have.pop(k) for k in order if k in have] + sorted(have.values())
    text = ['/* GENERATED by tools/pc_port/pc_link.py: the game\'s hand-written start-up functions (see stage 3). */']
    text += ['void dw2_gc%d(void) __asm__("%s");' % (k, n) for k, n in enumerate(calls)]
    text += ['__attribute__((constructor(60000))) static void dw2_game_ctors(void)', '{']
    text += ['    dw2_gc%d();' % k for k in range(len(calls))] + ['}']
    (out / 'game_ctors.c').write_text('\n'.join(text) + '\n')
    r = subprocess.run([a.cc, march(), '-O1', '-g', pic(), '-w', '-c', str(out / 'game_ctors.c'), '-o', str(out / 'game_ctors.o')],
                       capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError('start-up list compile failed: ' + r.stderr[-600:])
    built.append(dict(unit='game_ctors', group='abi', object=str(out / 'game_ctors.o'), error=None))
    print('stage 3: hand-written start-up functions called before main:', len(calls), [n[len('_GLOBAL_$I$'):][:28] for n in calls])
    objs = [b['object'] for b in built if b['object']]
    (out / 'objects.txt').write_text('\n'.join(objs + [str(o) for o in port_objs] + [str(so)]) + '\n')
    script = out / 'pc.ld'
    script.write_text(link_script(a.cc, a.pie, (out / 'aliases_inner.ld').read_text() if (out / 'aliases_inner.ld').exists() else ''))
    # The default: a relocatable image the loader puts anywhere (address randomisation, native plan Step 9.6); the
    # game's code is built without -fpie, so its absolute addresses become text relocations (-z notext). --no-pie:
    # the old fixed layout (the data at 0x00200000, where the PS2 program starts; the code at CODE_BASE), kept for
    # comparisons with older builds. build.sh links with the same flags (link_flags.txt).
    # (x86-64: the code is position-independent, -fpie, and the image needs no text relocations.)
    layout = ['-pie', '-Wl,-z,notext'] if a.pie else ['-no-pie', '-Wl,-Ttext-segment=0x00200000']
    if M64 and a.pie:
        layout = ['-pie']
    (out / 'link_flags.txt').write_text(' '.join(layout) + '\n')
    # the target, for the hosts' build scripts (port/host_linux/build.sh, port/host_windows/build.sh, pc_win.py)
    (out / 'width.txt').write_text('64\n' if M64 else '32\n')
    cmd = [a.cc, march(), layout[0], '-o', str(out / 'dw2'), '@' + str(out / 'objects.txt'), str(out / 'aliases.ld'),
           host_libs()[0], '-lm', '-rdynamic', '-Wl,--no-warn-rwx-segments',
           '-Wl,-T,' + str(script)] + layout[1:]
    r = subprocess.run(cmd, capture_output=True, text=True)
    (out / 'link.log').write_text(r.stdout + r.stderr)
    if r.returncode == 0:
        win_plan(built, a, out, port_srcs)
    errs = [l for l in r.stderr.splitlines() if 'undefined reference' in l or 'multiple definition' in l]
    kinds = collections.Counter(re.sub(r".*?(undefined reference|multiple definition) to? ?[`'](.*?)'.*", r'\1: \2', l) for l in errs)
    print('stage 3: port objects %d, stubs %s; link %s' % (len(port_objs), dict(nstub),
          'OK -> ' + str(out / 'dw2') if r.returncode == 0 else 'FAILED (%d errors)' % len(errs)))
    for k, v in kinds.most_common(15):
        print('   %4d  %s' % (v, k))
    if r.returncode and not errs:
        print(r.stderr[-1500:])


def win_plan(built, a, out, port_srcs):
    """win_plan.json: what tools/pc_port/pc_win.py needs to build the same program for Windows (native plan Step
    14.4): every unit as compiled here, in the link's order, with what stages 2 to 3 did to its object (WIN_OPS), the
    generated sources, and the port's. pc_win.py compiles each with MinGW and does the same to it."""
    items = {it['unit']['id']: it for it in getattr(a, 'items', [])}
    gen = {'dtor_shims': 'dtor_shims.c', 'abi_shims': 'abi_shims.c', 'game_ctors': 'game_ctors.c'}
    units = []
    for b in built:
        if not b['object']:
            continue
        u = dict(id=b['unit'], group=b['group'], object=b['object'], ops=WIN_OPS.get(str(b['object']), []))
        if b['unit'] in gen:
            u['generated'] = str(out / gen[b['unit']])
        elif b['unit'] in items:
            u['unit'] = items[b['unit']]['unit']
        else:
            raise RuntimeError('win_plan: no unit for ' + b['unit'])
        units.append(u)
    plan = dict(region=a.region, pal=bool(a.pal), m64=M64, static_binds=getattr(a, 'static_binds', {}), units=units,
                port=[str(p.relative_to(ROOT)) for p in port_srcs], stubs=str(out / 'stubs.c'),
                aliases=str(out / 'aliases.ld'), aliases_inner=str(out / 'aliases_inner.ld'))
    (out / 'win_plan.json').write_text(json.dumps(plan, indent=0, default=str) + '\n')
    print('stage 3: win_plan.json: %d units for the Windows program (tools/pc_port/pc_win.py)' % len(units))


def libvu0_names(built):
    """The SDK's libvu0 is the port's C (port/src/vu0lib.c) under its own names: every object's sceVu0<Name> and
    sceVpu0Reset (the game's calls, and the game's own functions named so: CS::sceVu0ViewVolumeClip,
    sceVu0ParallelLight) become dw2m_<Name> and dw2m_Vpu0Reset (native plan section 15: no SDK name in the image)."""
    n = 0
    for b in built:
        if not b['object']:
            continue
        ren = {s: 'dw2m_' + s[len('sceVu0'):] for s, bind, t, d in symbols(b['object']) if s.startswith('sceVu0')}
        ren.update({s: 'dw2m_Vpu0Reset' for s, bind, t, d in symbols(b['object']) if s == 'sceVpu0Reset'})
        if ren:
            objcopy(b['object'], ren)
            n += len(ren)
    print('libvu0 names: %d symbols renamed to the port\'s (dw2m_)' % n)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', required=True)
    ap.add_argument('--evidence', required=True)
    ap.add_argument('--region', default='us')
    ap.add_argument('--jobs', type=int, default=12)
    ap.add_argument('--cc', default='gcc')
    ap.add_argument('--no-pie', action='store_true',
                    help='link the old fixed layout (data at 0x00200000, code at 0x13000000) instead of a relocatable '
                    'image at no fixed address (the default since native plan Step 9.6: address randomisation)')
    ap.add_argument('--cxx', default='g++')
    ap.add_argument('--pal', action='store_true', help='a European release with its PS2 timing, 50 ticks a second '
                    '(-D DW2_PAL=1); the default is the 60 ticks of the US game for every release')
    ap.add_argument('--no-rename', action='store_true', help='stage 1 only: report the symbols as compiled')
    ap.add_argument('--no-link', action='store_true', help='stop after the symbol report')
    ap.add_argument('--m64', action='store_true', help='build the 64-bit program (x86-64: -m64, position-independent '
                    'code, x86-64\'s calling rules in stage 2b); the default is the 32-bit one (i386)')
    ap.add_argument('--keep-going', action='store_true', help='link even when stage 2b lists calls whose declaration '
                    'disagrees with the definition (abi_report.json), to see what else the program needs')
    a = ap.parse_args()
    a.pie = not a.no_pie
    global M64, PIE
    M64, PIE = a.m64, a.pie
    a.model = True
    out = Path(a.out)
    objdir = out / 'obj'
    objdir.mkdir(parents=True, exist_ok=True)
    items = link_items(a.region)
    a.items = items
    # only where the object at that address has the static's own name: a data unit holds it. (A file-scope static
    # standing for a function's own static, `fmt` for the original's `fmt.438`, is that unit's alone and stays.)
    canon0 = Canon(a.region)
    a.static_binds = {}
    for uid, binds in static_binds(a.evidence).items():
        keep = {n: ad for n, ad in binds.items()
                if ad in canon0.by_addr and canon0.by_addr[ad][1] == 'data' and canon0.by_addr[ad][0] in (n, '%s__%x' % (n, ad))}
        if keep:
            a.static_binds[uid] = keep
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        built = list(ex.map(lambda i: compile_unit(i, a, objdir), items))
    bad = [b for b in built if not b['object']]
    print('compiled', len(built) - len(bad), 'of', len(built), 'units;', len(bad), 'failed')
    for b in bad[:5]:
        print('  FAIL', b['unit'], b['error'][-200:].replace('\n', ' | '))
    if bad:
        (out / 'failed.json').write_text(json.dumps(bad, indent=1) + '\n')
        if M64 and not a.keep_going:
            # (the 32-bit link takes a failed unit's object of the last build; a 64-bit one has none, and its
            # functions would be stubs: the program would not be the game)
            sys.exit('pc_link: %d units do not compile for x86-64 (failed.json); --keep-going links without them' % len(bad))
    if not a.no_rename:
        stage2(built, a, out)
        abi_stage(built, a, out)
        libvu0_names(built)
    defs = collections.defaultdict(list)
    refs = collections.defaultdict(list)
    for b in built:
        if not b['object']:
            continue
        d, u = nm(b['object'])
        for kind, name in d:
            defs[name].append((b['unit'], kind))
        for name in u:
            refs[name].append(b['unit'])
    strong = {n: v for n, v in defs.items() if any(k not in 'VWvwC' for u, k in v)}
    dup = {n: v for n, v in defs.items() if sum(1 for u, k in v if k in 'TtDdBbRr') > 1}
    aliases = set()
    for f in ('aliases.ld', 'aliases_inner.ld'):
        if (out / f).exists():
            aliases |= {l.split(' = ')[0].strip() for l in (out / f).read_text().splitlines() if ' = ' in l}
    unresolved = {n: v for n, v in refs.items() if n not in defs and n not in aliases}
    sdk = set()
    for r in function_rows(a.region):
        if r['group'] == 'library':
            sdk.add(r['name'])
    def kind(n):
        if n in sdk:
            return 'library function (port/ must provide)'
        if n.startswith('dw2_'):
            return 'port runtime'
        if n.startswith('_Z'):
            return 'C++ Itanium name (needs the GCC 2.9 name map)'
        if n.startswith('dw2_at_') or n.startswith('dw2_abs_'):
            return 'alias'
        return 'other (name differs from the definition, or data not yet defined)'
    kinds = collections.Counter(kind(n) for n in unresolved)
    report = dict(region=a.region, units=len(built), failed=[b for b in bad], defined=len(defs),
                  duplicates={n: v for n, v in sorted(dup.items())}, unresolved={n: sorted(set(v))[:5] for n, v in sorted(unresolved.items())},
                  unresolved_kinds=dict(kinds))
    (out / 'stage1.json').write_text(json.dumps(report, indent=1) + '\n')
    print('defined global names:', len(defs), ' multiply defined (strong):', len(dup))
    print('unresolved names:', len(unresolved))
    for k, v in kinds.most_common():
        print(f'  {v:5}  {k}')
    for n, v in sorted(unresolved.items(), key=lambda kv: -len(kv[1]))[:15]:
        print('   e.g.', n, len(v), 'units')
    for n, v in sorted(dup.items(), key=lambda kv: -len(kv[1]))[:10]:
        print('   dup', n, len(v))
    if not a.no_link:
        stage3(built, a, out, defs, unresolved)


if __name__ == '__main__':
    main()
