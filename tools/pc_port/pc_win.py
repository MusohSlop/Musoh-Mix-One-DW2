#!/usr/bin/env python3
"""PC port, native plan Step 14.4: the game's objects for the native Windows program (build guest, MinGW-w64 i686).

    python3 tools/pc_port/pc_win.py LINK_DIR [--jobs 6]

LINK_DIR is a tools/pc_port/pc_link.py --out directory. Its win_plan.json lists every object of the Linux program in
the link's order with what pc_link's stages 2 to 3 did to it (renames, local and global names, the alignment of the
data, weakened definitions). This compiles each unit again with i686-w64-mingw32-gcc / g++ into a COFF object
(LINK_DIR/obj_win), does the same to it, compiles port/src and pc_link's generated sources the same way (port/src
with DW2_HOST_WINDOWS), and writes for port/host_windows/build.sh, which links them with the host into
dw2-<region>.exe:

    objects_win.txt   the objects, in the Linux link's order
    win_link.ld       the MinGW linker script with pc_link's aliases and the names the port takes from the link
    win_undef.txt     the names the objects use and none defines: the C library's, MinGW's, and the host's

Every game and port object is compiled with
    -fno-leading-underscore       a C name is its assembler name, as in the ELF objects: stage 2's names, the
                                  generated sources' __asm__ names and the linker script's aliases mean the same
                                  (the C library's names, `_memcpy` and so on, are reached through build.sh's
                                  aliases; the host's own code keeps MinGW's names)
    -mabi=sysv                    member functions take `this` on the stack as GCC 2.9's and the hand-written C
                                  callers have it (MinGW's default for them is thiscall)
    -mno-ms-bitfields             GCC's structure layout, the PS2's (MinGW's default is Microsoft's)
    -mincoming-stack-boundary=2   Windows starts threads and calls back with a 4-byte aligned stack

Weak definitions: on ELF a weakened definition gives way to a strong one, or the first of several weak ones wins. A
COFF weak definition binds the references of its own object to itself (seen: two copies of a variable), so instead
the winner is chosen as the ELF link would (the first strong definition, else the first weak one in the link's
order) and every other definition of the name becomes an undefined reference in its object (its bytes stay, unused).

Constructors: an ELF program runs them by priority, those of one priority in link order; MinGW's start-up walks a
list sorted by section name backwards. Each object's .ctors sections are renamed so that the walk keeps the ELF
order (.ctors.PRIO.!K and .ctors.!K, K counting down with the object's place in the link).
"""
import argparse, collections, concurrent.futures as cf, json, os, re, shutil, struct, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_link  # noqa: E402

PREFIX = 'i686-w64-mingw32-'
CC, CXX, OBJCOPY = PREFIX + 'gcc', PREFIX + 'g++', PREFIX + 'objcopy'
WIN_FLAGS = ['-fno-leading-underscore', '-mabi=sysv', '-mno-ms-bitfields', '-mincoming-stack-boundary=2']
MARCH = '-m32'
MACHINES = (0x14c,)


def target(m64):
    """The 64-bit program (pc_link.py --m64: win_plan.json says so) is MinGW-w64 x86-64's: Microsoft x64's calling
    rules everywhere (one convention: `this` is the first argument, as GCC 2.9's and the hand-written C callers pass
    it, so no -mabi=sysv), a 16-byte aligned stack, and no leading underscore anyway."""
    global PREFIX, CC, CXX, OBJCOPY, WIN_FLAGS, MARCH, MACHINES
    if not m64:
        return
    PREFIX = 'x86_64-w64-mingw32-'
    CC, CXX, OBJCOPY = PREFIX + 'gcc', PREFIX + 'g++', PREFIX + 'objcopy'
    WIN_FLAGS = ['-fno-leading-underscore', '-mno-ms-bitfields']
    MARCH = '-m64'
    MACHINES = (0x8664,)
    pc_link.M64, pc_link.PIE = True, False      # (-m64; a PE image is relocated by its base relocations: no -fpie)


# MinGW x86-64's size_t is `unsigned long long`: the allocation operators' names there, as the ELF objects name them
# (stage 2 renamed the ELF names; win_plan.json's renames are in those)
SIZE_T_NAMES64 = {'_Znwy': '_Znwm', '_Znay': '_Znam', '_ZnwyPv': '_ZnwmPv', '_ZnayPv': '_ZnamPv'}

# ---------------------------------------------------------------- COFF objects

C_EXT, C_STAT, C_NT_WEAK, C_WEAKEXT = 2, 3, 105, 127
SCN_LNK_COMDAT = 0x1000


class Coff:
    """A COFF object's sections and symbols (the fields pc_win needs), and in-place patches of its symbol table."""

    def __init__(self, path):
        self.path = Path(path)
        self.b = bytearray(self.path.read_bytes())
        b = self.b
        machine, nsec, _, self.symptr, self.nsyms, optsize, _ = struct.unpack_from('<HHIIIHH', b, 0)
        if machine not in MACHINES:
            raise RuntimeError('%s: not a COFF object of the target (machine %#x)' % (path, machine))
        self.amd64 = machine == 0x8664
        self.strtab = self.symptr + 18 * self.nsyms
        self.sections = []                   # [(name, characteristics)], numbered from 1
        self.raw = []                        # [(data offset, relocations offset, relocation count)]
        for k in range(nsec):
            at = 20 + optsize + 40 * k
            raw = bytes(b[at:at + 8])
            name = raw.rstrip(b'\0').decode('latin1')
            if name.startswith('/'):
                name = self._str(int(name[1:]))
            chars = struct.unpack_from('<I', b, at + 36)[0]
            self.sections.append((name, chars))
            data, rel = struct.unpack_from('<II', b, at + 20)
            nrel = struct.unpack_from('<H', b, at + 32)[0]
            if chars & 0x01000000 and nrel == 0xffff:          # IMAGE_SCN_LNK_NRELOC_OVFL: the count is the first
                nrel = struct.unpack_from('<I', b, rel)[0]     # relocation's address, and it counts itself
                rel, nrel = rel + 10, nrel - 1
            self.raw.append((data, rel, nrel))
        self.symbols = []                    # dicts: index, name, value, sec, type, scl, naux
        i = 0
        while i < self.nsyms:
            at = self.symptr + 18 * i
            raw = bytes(b[at:at + 8])
            if raw[:4] == b'\0\0\0\0':
                name = self._str(struct.unpack_from('<I', raw, 4)[0])
            else:
                name = raw.rstrip(b'\0').decode('latin1')
            value, sec, typ, scl, naux = struct.unpack_from('<IhHBB', b, at + 8)
            self.symbols.append(dict(index=i, name=name, value=value, sec=sec, type=typ, scl=scl, naux=naux))
            i += 1 + naux

    def _str(self, off):
        end = self.b.index(b'\0', self.strtab + off)
        return bytes(self.b[self.strtab + off:end]).decode('latin1')

    def section_name(self, sec):
        return self.sections[sec - 1][0] if 0 < sec <= len(self.sections) else None

    def defined_globals(self):
        """{name: symbol} of the global definitions (not section symbols, not COMMON)"""
        return {s['name']: s for s in self.symbols
                if s['scl'] in (C_EXT, C_NT_WEAK, C_WEAKEXT) and s['sec'] > 0}

    def undefined(self):
        return {s['name'] for s in self.symbols if s['scl'] == C_EXT and s['sec'] == 0}

    def make_undefined(self, sym):
        """The definition becomes a reference: the symbol undefined, and the object's own references to it moved
        onto the symbol. (On PE the assembler binds a reference to a global defined in the same object to that
        object's section, not to the symbol: g_scene00's constructor built the object's own copy while the scene
        table pointed at the data unit's, and the opening crashed on a null vtable.) A relocation against the
        definition's section that lands in [the symbol, the next symbol of that section) is moved onto the symbol,
        its addend less the symbol's offset; debug sections keep theirs."""
        sec, value = sym['sec'], sym['value']
        if sec > 0:
            secsym = [s['index'] for s in self.symbols if s['sec'] == sec and s['scl'] == C_STAT and
                      s['name'] == self.sections[sec - 1][0] and s['value'] == 0]
            later = sorted(s['value'] for s in self.symbols if s['sec'] == sec and s['value'] > value and
                           s['name'] != self.sections[sec - 1][0])
            end = later[0] if later else 1 << 32
            for k, (name, chars) in enumerate(self.sections):
                if name.startswith('.debug') or not secsym:
                    continue
                data, rel, nrel = self.raw[k]
                for r in range(nrel):
                    at = rel + 10 * r
                    va, si, typ = struct.unpack_from('<IIH', self.b, at)
                    if self.amd64:
                        # ADDR64 (an 8-byte addend), ADDR32, ADDR32NB, REL32 and REL32_1..5 (from the field's end
                        # and 1..5 bytes more)
                        if si not in secsym or typ not in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09):
                            continue
                        fmt = '<q' if typ == 0x01 else '<i'
                        rel32 = typ >= 0x04
                        bias = typ if rel32 else 0
                    else:
                        if si not in secsym or typ not in (0x06, 0x07, 0x14):   # DIR32, DIR32NB, REL32
                            continue
                        fmt, rel32, bias = '<i', typ == 0x14, 4 if typ == 0x14 else 0
                    addend = struct.unpack_from(fmt, self.b, data + va)[0]
                    target = addend + bias                               # (REL32: the addend is from the field's end)
                    if not value <= target < end and not (value == 0 and target < end and rel32):
                        continue
                    struct.pack_into('<I', self.b, at + 4, sym['index'])
                    struct.pack_into(fmt, self.b, data + va, addend - value)
        at = self.symptr + 18 * sym['index'] + 8
        struct.pack_into('<IhHBB', self.b, at, 0, 0, sym['type'], C_EXT, sym['naux'])

    def save(self):
        self.path.write_bytes(bytes(self.b))


def objcopy(obj, args):
    r = subprocess.run([OBJCOPY] + args + [str(obj)], capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError('%s %s: %s' % (OBJCOPY, ' '.join(args[:3]), r.stderr[-400:]))


def replay(obj, ops):
    """Do to a COFF object what pc_link did to the ELF one (pc_link.WIN_OPS); returns the names it weakened (as they
    are named at the end)."""
    weak = set()
    if MARCH == '-m64':
        have = {s['name'] for s in Coff(obj).symbols} & set(SIZE_T_NAMES64)
        if have:
            f = Path(str(obj) + '.ren64')
            f.write_text(''.join('%s %s\n' % (n, SIZE_T_NAMES64[n]) for n in sorted(have)))
            objcopy(obj, ['--redefine-syms=' + str(f)])
    for op in ops:
        if 'align' in op:
            coff = Coff(obj)
            syms = {s['name']: s for s in coff.symbols if s['sec'] > 0}
            args = []
            for name, al in op['align'].items():
                s = syms.get(name)
                sec = coff.section_name(s['sec']) if s else None
                if sec:
                    args.append('--set-section-alignment=%s=%d' % (sec, al))
            if args:
                objcopy(obj, args)
            continue
        args = []
        ren = op.get('renames') or {}
        if ren:
            f = Path(str(obj) + '.ren')
            f.write_text(''.join('%s %s\n' % kv for kv in ren.items()))
            args.append('--redefine-syms=' + str(f))
            weak = {ren.get(n, n) for n in weak}
        args += ['--localize-symbol=' + n for n in op.get('localize') or ()]
        if args:
            objcopy(obj, args)
        weak |= set(op.get('weaken') or ())
        if op.get('globalize'):
            g = Path(str(obj) + '.glob')
            g.write_text(''.join(n + '\n' for n in op['globalize']))
            objcopy(obj, ['--globalize-symbols=' + str(g)])
    if MARCH == '-m64' and 'main' in {s['name'] for s in Coff(obj).symbols}:
        # (MinGW x86-64 names have no leading underscore: the game's main and the host's would be one name; the
        # host calls the game's as dw2_game_main, host_main.c)
        objcopy(obj, ['--redefine-sym=main=dw2_game_main'])
    return weak


def elf_names(path):
    """({defined global names}, {undefined names}) of an ELF object, as the Linux program links it"""
    out = subprocess.run(['nm', str(path)], capture_output=True, text=True).stdout
    d, u = set(), set()
    for l in out.splitlines():
        p = l.split()
        if len(p) == 2 and p[0] == 'U':
            u.add(p[1])
        elif len(p) == 3 and p[1].isupper():
            d.add(p[2])
    return d, u


def order_ctors(obj, k):
    """rename the object's constructor sections so MinGW's start-up runs them in the ELF program's order (above)"""
    coff = Coff(obj)
    args = []
    for name, flags in coff.sections:
        if name == '.ctors':
            args.append('--rename-section=.ctors=.ctors.!%05d' % (99999 - k))
        elif re.fullmatch(r'\.ctors\.\d{5}', name):
            args.append('--rename-section=%s=%s.!%05d' % (name, name, 99999 - k))
    if args:
        objcopy(obj, sorted(set(args)))
    return len(args)


# ---------------------------------------------------------------- compiling

def compile_c(src, obj, flags):
    r = subprocess.run([CC, MARCH] + flags + WIN_FLAGS + ['-c', str(src), '-o', str(obj)], capture_output=True, text=True)
    return None if r.returncode == 0 else r.stderr[-800:]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('link', help='a pc_link.py --out directory')
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--keep-going', action='store_true', help='build the 64-bit program although '
                    'abi_report_win64.json lists calls (not a program to run)')
    ap.add_argument('--port-only', action='store_true', help='keep the game\'s objects of the last run; compile only '
                    'port/src and the stubs again (a change to port/ alone)')
    a = ap.parse_args()
    out = Path(a.link).resolve()
    plan = json.loads((out / 'win_plan.json').read_text())
    target(plan.get('m64'))
    if plan.get('m64') and not a.keep_going:
        report = out / 'abi_report_win64.json'
        calls = json.loads(report.read_text()) if report.exists() else []
        if calls:
            sys.exit('pc_win: %d calls disagree with their definition under Microsoft x64\x27s rules (%s): the 64-bit '
                     'Windows program would pass them wrongly (--keep-going builds it anyway)' % (len(calls), report))
    objdir = out / 'obj_win'
    if a.port_only and (out / 'objects_win.txt').exists():
        return port_only(a, out, plan, objdir)
    if objdir.exists():
        shutil.rmtree(objdir)
    objdir.mkdir()
    tmp = out / 'tmp_win'                    # (pc_syntax's copies of SDK-assisted units: here, and deleted after)
    tmp.mkdir(exist_ok=True)
    os.environ['TMPDIR'] = str(tmp)
    tempfile.tempdir = str(tmp)

    # the game's units, as pc_link compiled them, with MinGW
    args = argparse.Namespace(cc=CC, cxx=CXX, region=plan['region'], pal=plan['pal'], model=True,
                              static_binds=plan['static_binds'], more_flags=WIN_FLAGS)
    units = plan['units']

    def build(k_u):
        k, u = k_u
        if 'generated' in u:
            src = Path(u['generated'])
            obj = objdir / (src.stem + '.o')
            flags = ['-O1', '-g', '-fno-pie', '-w', '-fno-omit-frame-pointer', '-fno-optimize-sibling-calls'] + pc_link.PC_FP
            e = compile_c(src, obj, flags)
            return dict(object=str(obj) if not e else None, error=e)
        item = dict(unit=dict(u['unit'], source=Path(u['unit']['source'])), group=u['group'])
        a2 = args
        if any(op.get('globalize') for op in u['ops']):
            # a static function stage 2 makes global: keep its symbol (the COFF assembler drops local names that
            # begin with L, and with -fno-leading-underscore LoadBankData is one)
            a2 = argparse.Namespace(**dict(vars(args), more_flags=WIN_FLAGS + ['-Wa,-L']))
        r = pc_link.compile_unit(item, a2, objdir)
        return dict(object=r['object'], error=r['error'])

    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(build, enumerate(units)))
    bad = [(u['id'], r['error']) for u, r in zip(units, res) if not r['object']]
    print('pc_win: compiled %d of %d units with %s; %d failed' % (len(units) - len(bad), len(units), CC, len(bad)))
    for uid, e in bad[:20]:
        print('  FAIL', uid, (e or '')[-300:].replace('\n', ' | '))
    if bad:
        (out / 'win_failed.json').write_text(json.dumps([dict(unit=u, error=e) for u, e in bad], indent=1) + '\n')
        sys.exit(1)

    # what stages 2 to 3 did to each object
    weak = {}

    def redo(k):
        return replay(res[k]['object'], units[k]['ops'])
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for k, w in enumerate(ex.map(redo, range(len(units)))):
            weak[res[k]['object']] = w
    print('pc_win: stage 2 to 3 decisions done again on %d objects' % sum(1 for u in units if u['ops']))
    finish(a, out, plan, objdir, [r['object'] for r in res], weak)
    shutil.rmtree(tmp, ignore_errors=True)


def port_only(a, out, plan, objdir):
    """port/src and the stubs again, with the game's objects of the last run (their decisions are done)"""
    n = len(plan['units'])
    unit_objs = (out / 'objects_win.txt').read_text().split()[:n]
    finish(a, out, plan, objdir, unit_objs, {})


def finish(a, out, plan, objdir, unit_objs, weak):
    """the port and the stubs; then the definitions, the constructors and the link's files over all objects"""
    units = plan['units']
    port_objs = []
    pflags = ['-g', '-O2', '-fno-pie', '-w'] + pc_link.PC_FP + [
        '-nostdinc', '-I', str(ROOT / 'port/include'), '-I', str(ROOT / 'include'), '-D', 'DW2_PLATFORM=1',
        '-D', pc_link.region_define(plan['region']), '-D', 'DW2_HOST_WINDOWS'] + (['-D', 'DW2_PAL=1'] if plan['pal'] else [])
    pdir = objdir / 'port'
    pdir.mkdir(exist_ok=True)
    work = [(ROOT / p, pdir / (Path(p).stem + '.o')) for p in plan['port']]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        errs = list(ex.map(lambda w: compile_c(w[0], w[1], pflags), work))
    for (src, o), e in zip(work, errs):
        if e:
            sys.exit('pc_win: port compile failed: %s\n%s' % (src, e))
        port_objs.append(str(o))
    so = objdir / 'stubs.o'
    e = compile_c(plan['stubs'], so, ['-g', '-fno-pie', '-w'])
    if e:
        sys.exit('pc_win: stub compile failed:\n' + e)
    objs = list(unit_objs) + port_objs + [str(so)]

    # Definitions a COFF object has and its ELF twin does not: the linkonce copies of inline functions MinGW emits
    # where Linux's `#pragma interface` kept them out (above, pc_syntax), and any other copy of a function the ELF
    # object only calls. Stage 2 gave them the program's names, so each would be a second definition of a function
    # the program has (or one that is not the game's): each becomes a reference to the program's own.
    elf_objs = [u['object'] for u in units] + [str(out / 'port' / (Path(p).stem + '.o')) for p in plan['port']] + \
               [str(out / 'port' / 'stubs.o')]
    # (A copy whose name no other object defines stays: the only definition, of an inline function the Linux
    # compile inlined everywhere it was called; the same code, called.)
    coffs = [Coff(o) for o in objs]
    elf = [elf_names(p) for p in elf_objs]
    where = collections.defaultdict(set)
    for k, c in enumerate(coffs):
        for n in c.defined_globals():
            if n in elf[k][0]:
                where[n].add(k)
    extra, extra_kept = 0, []
    for k, c in enumerate(coffs):
        d, u_ = elf[k]
        hit = False
        for n, s in c.defined_globals().items():
            if n in d:
                continue
            if where[n] - {k}:
                c.make_undefined(s)
                hit = True
                extra += 1
            else:
                extra_kept.append(n)
        if hit:
            c.save()
    print('pc_win: %d definitions the ELF objects do not have made references to the program\'s own%s'
          % (extra, (' (kept, the only copy: %d, e.g. %s)' % (len(extra_kept), extra_kept[:4])) if extra_kept else ''))

    # weak definitions: the ELF link's winner keeps its definition, every other copy becomes a reference
    coffs = [Coff(o) for o in objs]
    defs = collections.defaultdict(list)
    for k, c in enumerate(coffs):
        w = weak.get(objs[k], set())
        for n, s in c.defined_globals().items():
            defs[n].append((k, n in w, s))
    lost, kept_comdat = 0, []
    changed = set()
    for n, ds in defs.items():
        if len(ds) < 2 or not any(w for k, w, s in ds):
            continue
        strong = [d for d in ds if not d[1]]
        win = strong[0] if strong else ds[0]
        for d in ds:
            if d is win:
                continue
            k, w, s = d
            if coffs[k].sections[s['sec'] - 1][1] & SCN_LNK_COMDAT:
                kept_comdat.append(n)       # (a linkonce copy: the linker keeps one itself)
                continue
            coffs[k].make_undefined(s)
            changed.add(k)
            lost += 1
    for k in changed:
        coffs[k].save()
    print('pc_win: weakened definitions: %d copies made references to the copy the ELF link keeps%s'
          % (lost, (' (linkonce, left: %s)' % kept_comdat[:5]) if kept_comdat else ''))

    # constructors in the ELF program's order
    nc = sum(order_ctors(o, k) for k, o in enumerate(objs))
    print('pc_win: constructor sections ordered as in the ELF program:', nc)

    # the linker script: MinGW's own, with pc_link's aliases (an address inside an object is assigned inside an
    # output section, so it is relative to the image and moves with it) and the names the port takes from the link
    (out / 'objects_win.txt').write_text('\n'.join(objs) + '\n')
    (out / 'win_link.ld').write_text(link_script(plan))
    undef, defined = set(), set()
    for o in objs:
        c = Coff(o)
        undef |= c.undefined()
        defined |= set(c.defined_globals())
        defined |= {s['name'] for s in c.symbols if s['scl'] == C_EXT and s['sec'] == 0 and s['value']}   # COMMON
    aliases = set()
    for f in (plan['aliases'], plan['aliases_inner']):
        for l in Path(f).read_text().splitlines():
            if ' = ' in l:
                aliases.add(l.split(' = ')[0].strip())
    need = sorted(undef - defined - aliases - set(LINK_NAMES))
    (out / 'win_undef.txt').write_text(''.join(n + '\n' for n in need))
    print('pc_win: %d objects -> %s; %d names for the host and the C library (win_undef.txt)'
          % (len(objs), out / 'objects_win.txt', len(need)))


# the link's own names the port uses (heap.c, runtime.c): what they are in the Windows program (win_link.ld)
LINK_NAMES = ('__executable_start', 'etext', '_end', '__dw2_data_start', '__dw2_code_start', '__dw2_code_end')


def link_script(plan):
    r = subprocess.run([PREFIX + 'ld', '--verbose'], capture_output=True, text=True)
    lines = r.stdout.split('\n')
    marks = [i for i, l in enumerate(lines) if l.startswith('=====')]
    if len(marks) < 2:
        raise RuntimeError('no default linker script from %sld' % PREFIX)
    s = '\n'.join(lines[marks[0] + 1:marks[1]])
    inner = Path(plan['aliases_inner']).read_text()
    absolute, funcs = [], []
    for l in Path(plan['aliases']).read_text().splitlines():
        m = re.match(r'\s*(\S+) = (\S+);', l)
        if not m:
            continue
        (absolute if re.fullmatch(r'0x[0-9a-fA-F]+|\d+', m.group(2)) else funcs).append('    %s = %s;\n' % m.groups())

    def into(s, section, text):
        m = re.search(r'\n  %s\s+[^\n]*:\s*\n  \{\n' % re.escape(section), s)
        if not m:
            raise RuntimeError('no %s output section in MinGW\'s linker script' % section)
        return s[:m.end()] + text + s[m.end():]
    # the port's names for the program's own range: its code (.text: __dw2_code_start to etext) and its data (from
    # .data to _end: .data, .rdata, .bss; MinGW's script has its _end in an empty section the link discards)
    s = into(s, '.text', '    PROVIDE (__executable_start = .);\n    PROVIDE (__dw2_code_start = .);\n' + ''.join(funcs))
    s = into(s, '.data', '    PROVIDE (__dw2_data_start = .);\n' + inner)
    # the sections the game's sources name themselves (ELF names: .rodata.loading, .sdata.eof, ...): in the data
    # and read-only data, not each in an output section of its own
    s = into(s, '.data', '    *(.sdata)\n    *(SORT(.sdata.*))\n    *(.sbss)\n    *(SORT(.sbss.*))\n'
                         '    *(SORT(.strings.*))\n    *(.trace_newline)\n')
    s = into(s, '.rdata', '    *(.rodata)\n    *(SORT(.rodata.*))\n')
    for need in ('    PROVIDE (etext = .);\n', 'PROVIDE ( _end = .);', '__bss_end__ = . ;'):
        if need not in s:
            raise RuntimeError('MinGW\'s linker script has no %r' % need.strip())
    s = s.replace('    PROVIDE (etext = .);\n', '    PROVIDE (etext = .);\n    PROVIDE (__dw2_code_end = .);\n', 1)
    s = s.replace('PROVIDE ( _end = .);', '', 1)
    s = s.replace('__bss_end__ = . ;', '__bss_end__ = . ;\n    _end = . ;', 1)
    return ('/* GENERATED by tools/pc_port/pc_win.py: MinGW\'s linker script with tools/pc_port/pc_link.py\'s aliases. */\n'
            + s + '\n' + ''.join(absolute))


if __name__ == '__main__':
    main()
