#!/usr/bin/env python3
"""The native plan's final audit (docs/pc_port/NATIVE_PLAN.md section 15), the lines a program can check (build guest).

    python3 tools/pc_port/final_audit.py source --out DIR [--regions us,jp,eu,fr,de] [--jobs 6]
    python3 tools/pc_port/final_audit.py image  --lin LIN --pc PC [--regions ...] [--win WIN] [--win-mode auto|shared|split]
    python3 tools/pc_port/final_audit.py run    --lin LIN [--regions ...] [--secs 25]
    python3 tools/pc_port/final_audit.py port

source: every game unit the PC link compiles in each release (pc_link.link_items), preprocessed as the PC build
compiles it (m64_audit.preprocess, -m32), is searched for a PS2 address constant used as a pointer (a hardware page
0x10000000-0x12ffffff or the scratchpad 0x70000000-0x70003fff right after a cast to a pointer type, with or
without an opening parenthesis and a sum in between) and for `| 0x20000000` on a line with a pointer cast (an
uncached mirror; the same bit in a sound command word is listed as a number). Macros the unit
never expands are not in the preprocessed text, so a header's register list counts only where code uses it. Other
uses of such a number (a DMA tag word, a flag) are listed apart as numbers, for reading. DIR/source.json; the
verdict line counts the pointer uses and the mirrors.

image: the files of section 1 item 8 are gone and nothing includes them; `nm` of each LIN/dw2-<r> has no symbol of
the audit's pattern; no `.vutext`/`.vudata` section; the program is position-independent; PC/pc-<r>/abi_report.json
is empty; port/host_windows/linux_abi.c and signals.c are gone; with --win, the shared WIN/dw2.exe or
each split WIN/dw2-<r>.exe is a PE whose
imports name only Windows DLLs, marked DYNAMIC_BASE and NX_COMPAT (HIGH_ENTROPY_VA too when 64-bit) with its .reloc
kept, so the loader places it at random, and the Windows host installs no handler but its crash filter.

run: each LIN/dw2-<r> started twice in its default settings (no lockstep, no digest: address randomisation as a
player has it) for --secs seconds under xvfb; at the end of each run /proc/<pid>/maps and status are read. Passes
when no mapping of the program, its heap or its anonymous blocks is at the same address in both runs (the shared
[vdso]/[vvar] pages are the kernel's and named apart), and the signals the process catches are only the crash
logger's (SIGSEGV, SIGBUS, SIGILL, SIGFPE). The SSE exception mask is a static check in the report (runtime.c
dw2_fpu_mode: MXCSR 0x1f80 | RC | FTZ | DAZ, every exception masked; only DW2_FPESITES, a diagnostic, arms them).

port: section 1 item 1, the port side: tools/pc_port/port_words.py's census of port/ (and the port's headers in
include/) for code that builds or takes apart a VIF code or a GIF tag; its VERDICT line (0 sites outside the
documented exceptions, which name a format a file carries or a number of the same shape).
"""
import argparse, collections, concurrent.futures as cf, json, os, re, subprocess, sys, time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))

REGIONS = ('us', 'jp', 'eu', 'fr', 'de')
ITEM8 = ['dmac.c', 'gs.c', 'gs_gpu.h', 'gslib.c', 'vu.c', 'ps2mem.c', 'eefpu.c', 'nanstep.c', 'ee_macros_pc.h']
NM_BAD = re.compile(r'sce(Dma|Vif|Gif|Gs|Dev|Vu0|Vpu)|dw2_vu|dw2_gs|dw2_dma|iop_|spu_|ps2mem')
ADDR = r'0[xX](?:1[012][0-9a-fA-F]{6}|7000[0-3][0-9a-fA-F]{3})[uUlL]*'
PTR_USE = re.compile(r'\*\s*\)\s*\(*\s*(?:[\w\s+*()-]*?\+\s*)?(' + ADDR + r')\b')
ANY_ADDR = re.compile(r'\b(' + ADDR + r')\b')
MIRROR = re.compile(r'\|\s*\(?\s*0[xX]0*20000000[uUlL]*\b')
LINEMARK = re.compile(r'^#\s*(\d+)\s+"([^"]*)"')
CRASH_SIGNALS = {4, 7, 8, 11}          # SIGILL, SIGBUS, SIGFPE, SIGSEGV
LIBC_SIGNALS = {32, 33}                # glibc's own (thread cancellation, set*id across threads), in every threaded program


def scan_text(text):
    """[(file, line, kind, value, text)] in preprocessed text; kind: pointer, mirror or number."""
    out, f, ln = [], '?', 0
    for raw in text.split('\n'):
        m = LINEMARK.match(raw)
        if m:
            ln, f = int(m.group(1)), m.group(2)
            continue
        if raw.strip():
            hits = set()
            for m in PTR_USE.finditer(raw):
                out.append((f, ln, 'pointer', m.group(1), raw.strip()[:200]))
                hits.add(m.start(1))
            for m in MIRROR.finditer(raw):
                # an address made uncached is cast to or from a pointer on its line (the PS2's UNCACHED macros);
                # bit 29 of a sound command word (msSeOn3DEnv's `body | 0x20000000`) is a number
                kind = 'mirror' if re.search(r'\*\s*\)', raw) else 'number'
                out.append((f, ln, kind, '0x20000000', raw.strip()[:200]))
            for m in ANY_ADDR.finditer(raw):
                if m.start(1) not in hits:
                    out.append((f, ln, 'number', m.group(1), raw.strip()[:200]))
        ln += 1
    return out


def source_one(job):
    unit, region = job
    import m64_audit
    try:
        text, _, _ = m64_audit.preprocess(unit, region, m64=False)
    except Exception as e:                               # noqa: BLE001
        return dict(source=str(unit['source']), region=region, error=str(e)[-300:], sites=[])
    return dict(source=str(unit['source']), region=region, sites=scan_text(text))


def source(a):
    import pc_link
    jobs = [(it['unit'], r) for r in a.regions for it in pc_link.link_items(r)]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(source_one, jobs))
    sites, errors = {}, [dict(source=r['source'], region=r['region'], error=r['error']) for r in res if 'error' in r]
    for r in res:
        for f, ln, kind, val, text in r['sites']:
            k = (f, ln, kind, val)
            s = sites.setdefault(k, dict(file=f, line=ln, kind=kind, value=val, text=text, units=set(), regions=set()))
            s['units'].add(os.path.relpath(r['source'], ROOT))
            s['regions'].add(r['region'])
    rows = sorted(sites.values(), key=lambda s: (s['kind'], s['file'], s['line']))
    for s in rows:
        s['units'], s['regions'] = sorted(s['units']), sorted(s['regions'])
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    (out / 'source.json').write_text(json.dumps(dict(units=len(res), errors=errors, sites=rows), indent=1) + '\n')
    c = collections.Counter(s['kind'] for s in rows)
    print('units preprocessed: %d (%d errors); sites: %s' % (len(res), len(errors), dict(c)))
    for s in rows:
        if s['kind'] != 'number':
            print('  %-7s %s:%d %s  [%s]' % (s['kind'], s['file'], s['line'], s['text'][:110], ','.join(s['regions'])))
    # `| 0x20000000` that makes no address (NATIVE_PLAN 15: the line's `| 0x20000000` is the uncached mirror of
    # section 1 item 6): named here, so the verdict never passes over one silently
    flags = [s for s in rows if s['kind'] == 'number' and s['value'] == '0x20000000']
    for s in flags:
        print('  bit 29, not an address: %s:%d %s' % (s['file'], s['line'], s['text'][:100]))
    bad = c['pointer'] + c['mirror']
    print('VERDICT source: %s (%d pointer uses of a PS2 address, %d mirrors; %d `| 0x20000000` naming no address, '
          'listed above; %d other numbers in source.json)'
          % ('PASS' if not bad and not errors else 'FAIL', c['pointer'], c['mirror'], len(flags), c['number'] - len(flags)))
    return 0 if not bad and not errors else 1


def sh(cmd):
    return subprocess.run(cmd, shell=True, capture_output=True, text=True, errors='replace').stdout


def image(a):
    ok = True

    def line(good, what):
        nonlocal ok
        ok &= bool(good)
        print('  %s %s' % ('ok  ' if good else 'FAIL', what))

    # port/tests/ref keeps the replay of the old VU0 path (ee_macros_pc.h, the interpreter) as the oracle of
    # port/tests/vu0_equal.c, the test of decision 3 (bit-identical VU0 maths); no program build reads port/tests.
    print('section 1 item 8 files (the program\'s sources; port/tests/ref is the VU0 test\'s oracle):')
    found = [str(p.relative_to(ROOT)) for n in ITEM8 for p in (ROOT / 'port').rglob(n)
             if 'tests' not in p.relative_to(ROOT / 'port').parts]
    line(not found, 'gone: %s' % (', '.join(found) or 'all nine'))
    inc = sh("grep -rnE '#\\s*include\\s*[<\"][^>\"]*(%s)[>\"]' port/src port/include port/host_linux "
             "port/host_windows src include 2>/dev/null" % '|'.join(re.escape(n) for n in ITEM8)).strip()
    line(not inc, 'nothing includes them' + ('' if not inc else ':\n' + inc[:600]))
    ref = sorted(p.name for p in (ROOT / 'port/tests/ref').glob('*')) if (ROOT / 'port/tests/ref').is_dir() else []
    if ref:
        print('  note port/tests/ref (test oracle, not built into the program): %s' % ', '.join(ref))
    for n in ('port/host_windows/linux_abi.c', 'port/host_windows/signals.c'):
        line(not (ROOT / n).exists(), '%s gone' % n)
    for r in a.regions:
        exe = Path(a.lin) / ('dw2-' + r)
        print('%s (%s):' % (r, exe))
        if not exe.exists():
            line(False, 'no program')
            continue
        syms = [l for l in sh('nm %s 2>/dev/null' % exe).splitlines() if NM_BAD.search(l)]
        line(not syms, 'nm: %d symbols of the pattern%s' % (len(syms), (': ' + ' '.join(l.split()[-1] for l in syms[:8])) if syms else ''))
        secs = re.findall(r'\.vu(?:text|data)\b', sh('readelf -SW %s' % exe))
        line(not secs, 'no .vutext/.vudata section')
        typ = re.search(r'Type:\s*(\S+)', sh('readelf -h %s' % exe))
        line(typ and typ.group(1) == 'DYN', 'position-independent (ELF type %s)' % (typ.group(1) if typ else '?'))
        rep = Path(a.pc) / ('pc-' + r) / 'abi_report.json'
        try:
            empty = json.loads(rep.read_text()) in ([], {})
        except (OSError, ValueError):
            empty = False
        line(empty, '%s empty' % rep)
    if a.win:
        # Use the same game selection as the replays. A shared image is checked
        # once, while each release still needs its own Linux and ABI checks.
        games = subprocess.run(['sh', str(ROOT / 'tools/pc_port/region_run.sh'), '--windows-games',
                                a.win, *a.regions], env=dict(os.environ, WIN_MODE=a.win_mode),
                               capture_output=True, text=True)
        if games.returncode or not games.stdout.strip():
            line(False, games.stderr.strip() or 'no Windows game selected')
        for name in games.stdout.splitlines():
            w = Path(a.win) / name
            pe = subprocess.run(['objdump', '-p', w], capture_output=True, text=True, errors='replace').stdout
            dlls = sorted(set(re.findall(r'DLL Name:\s*(\S+)', pe)))
            line(w.exists() and dlls and all(re.match(r'(?i)(kernel32|user32|gdi32|msvcrt|winmm|setupapi|ole32|advapi32|shell32|comdlg32|xinput\S*|vulkan-1)\.dll$', d) for d in dlls),
                 '%s: a PE importing %s' % (w.name, ', '.join(dlls) or 'nothing (missing?)'))
            # address randomisation on Windows: the loader moves an image marked DYNAMIC_BASE that kept its
            # relocations (.reloc); a 64-bit image also takes HIGH_ENTROPY_VA. NX_COMPAT: no executable data.
            flags = set(re.findall(r'^\s+(DYNAMIC_BASE|NX_COMPAT|HIGH_ENTROPY_VA)\s*$', pe, re.M))
            wide = 'pe-x86-64' in pe or 'PE32+' in pe
            if name == 'dw2.exe':
                line(wide, 'dw2.exe: shared x64 game')
            want = {'DYNAMIC_BASE', 'NX_COMPAT'} | ({'HIGH_ENTROPY_VA'} if wide else set())
            stripped = re.search(r'relocations stripped', pe) is not None
            sections = subprocess.run(['objdump', '-h', w], capture_output=True, text=True, errors='replace').stdout
            reloc = re.search(r'^\s*\d+\s+\.reloc\s', sections, re.M) is not None
            line(want <= flags and reloc and not stripped,
                 '%s: randomised by the loader (%s; .reloc %s)' % (w.name, ', '.join(sorted(flags)) or 'no flags',
                                                                  'kept' if reloc and not stripped else 'MISSING'))
        # the Windows program's only handler is the crash filter (host_main.c): no vectored handler, no C signal
        hw = sh("grep -rnE '\\b(SetUnhandledExceptionFilter|AddVectoredExceptionHandler|AddVectoredContinueHandler|"
                "_set_se_translator|signal)\\s*\\(' port/host_windows port/src 2>/dev/null").strip().splitlines()
        filt = [h for h in hw if 'SetUnhandledExceptionFilter' in h]
        other = [h for h in hw if 'SetUnhandledExceptionFilter' not in h and 'host_windows' in h]
        line(len(filt) == 1 and not other, 'Windows handlers: the crash filter alone (%s)%s'
             % (filt[0].split(':')[0] if filt else 'none found', ('; also: ' + ' | '.join(other)[:400]) if other else ''))
    rt = (ROOT / 'port/src/runtime.c').read_text(errors='replace')
    line('0x1f80u | (3u << 13) | (1u << 15) | (1u << 6)' in rt, 'SSE exceptions masked: runtime.c dw2_fpu_mode loads MXCSR 0x1f80|RC|FTZ|DAZ')
    print('VERDICT image: %s' % ('PASS' if ok else 'FAIL'))
    return 0 if ok else 1


def one_run(exe, secs, gamefiles):
    d = exe.parent
    env = {k: v for k, v in os.environ.items() if not k.startswith('DW2_')}
    env.update(DW2_NOMOVIE='1', DW2_RESOLUTION='1', DW2_GAMEFILES=gamefiles)
    p = subprocess.Popen(['xvfb-run', '-a', '-s', '-screen 0 1280x800x24', './' + exe.name], cwd=str(d), env=env,
                         stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)
    time.sleep(secs)
    pid = sh('pgrep -s %d -x %s' % (p.pid, exe.name[:15])).split()
    res = dict(maps=[], sigcgt=None)
    if pid:
        try:
            res['maps'] = Path('/proc/%s/maps' % pid[0]).read_text().splitlines()
            st = Path('/proc/%s/status' % pid[0]).read_text()
            res['sigcgt'] = int(re.search(r'SigCgt:\s*([0-9a-f]+)', st).group(1), 16)
        except OSError:
            pass
    os.killpg(p.pid, 9)
    p.wait()
    return res


def first_of(maps, pat):
    for l in maps:
        if re.search(pat, l):
            return l.split()[0].split('-')[0]
    return None


def run(a):
    ok = True
    aslr = Path('/proc/sys/kernel/randomize_va_space').read_text().strip()
    print('address randomisation (randomize_va_space): %s' % aslr)
    ok &= aslr == '2'
    # an mmap call that asks for MAP_FIXED (posix.c's Windows mmap names the flag only to refuse it)
    fixed = sh("grep -rnE 'mmap *\\([^;]*MAP_FIXED' port/src port/host_linux port/host_windows 2>/dev/null").strip()
    print('  %s no mmap with MAP_FIXED in the port%s' % ('ok  ' if not fixed else 'FAIL', '' if not fixed else ':\n' + fixed[:400]))
    ok &= not fixed
    for r in a.regions:
        exe = Path(a.lin) / ('dw2-' + r)
        gf = Path(a.gf) / r / 'disc.bin'                  # DW2_GAMEFILES names the disc (region_run.sh)
        if not gf.is_file():
            gf = Path.home() / 'gamefiles' / r / 'disc.bin'
        # A 32-bit program's load address has 8 bits of randomisation (256 places), so two runs coincide about one
        # time in 256: a coincidence takes more runs (up to five), and each of the image, heap and stack must be
        # seen at two places at least.
        pats = (('image', re.escape(exe.name) + r'$'), ('heap', r'\[heap\]'), ('stack', r'\[stack\]'))
        runs = [one_run(exe, a.secs, str(gf)) for _ in (1, 2)]
        while all(x['maps'] for x in runs) and len(runs) < 5 and any(
                len(set(first_of(x['maps'], p) for x in runs)) < 2 for _, p in pats):
            runs.append(one_run(exe, a.secs, str(gf)))
        if not all(x['maps'] for x in runs):
            print('%s: FAIL (the program was not running after %d s; discs from %s)' % (r, a.secs, gf))
            ok = False
            continue
        own = {k: [first_of(x['maps'], p) for x in runs] for k, p in pats}
        moved = all(all(v) and len(set(v)) >= 2 for v in own.values())
        starts = [set(l.split()[0].split('-')[0] for l in x['maps'] if not re.search(r'\[(vdso|vvar|vsyscall)\]', l))
                  for x in runs]
        same = sorted(starts[0] & starts[1])
        caught = [s for s in range(1, 65) if runs[0]['sigcgt'] >> (s - 1) & 1]
        extra = [s for s in caught if s not in CRASH_SIGNALS | LIBC_SIGNALS]
        good = moved and not extra
        ok &= good
        print('%s: %s  %d runs: image/heap/stack %s; %d of %d mappings at the same address in the first two runs (i386 '
              'mmap randomisation is 8 bits: 1 MB-aligned allocator blocks and a few libraries coincide by chance)%s; '
              'signals caught %s%s'
              % (r, 'ok  ' if good else 'FAIL', len(runs), ' '.join('%s %s' % (k, '/'.join(v)) for k, v in own.items()),
                 len(same), len(starts[0]), (' (' + ' '.join(same[:6]) + ')') if same else '', caught,
                 (' (neither the crash logger\'s nor the C library\'s: %s)' % extra) if extra else ''))
    print('VERDICT run: %s' % ('PASS' if ok else 'FAIL'))
    return 0 if ok else 1


def port(a):
    """section 1 item 1, the port side: port/ builds and reads no VIF code or GIF tag (tools/pc_port/port_words.py)"""
    r = subprocess.run([sys.executable, str(ROOT / 'tools/pc_port/port_words.py')], capture_output=True, text=True)
    lines = r.stdout.splitlines()
    for l in lines[:-1]:
        print(l)
    print(lines[-1] if lines else 'VERDICT port: FAIL (port_words.py gave nothing: %s)' % r.stderr[-300:])
    return r.returncode


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    sub.add_parser('port')
    s = sub.add_parser('source')
    s.add_argument('--out', required=True)
    s.add_argument('--jobs', type=int, default=6)
    i = sub.add_parser('image')
    i.add_argument('--lin', required=True)
    i.add_argument('--pc', required=True)
    i.add_argument('--win')
    i.add_argument('--win-mode', choices=('auto', 'shared', 'split'), default=os.getenv('WIN_MODE', 'auto'))
    r = sub.add_parser('run')
    r.add_argument('--lin', required=True)
    r.add_argument('--secs', type=int, default=25)
    r.add_argument('--gf', default='/tmp/maingf', help='GF/<r>/disc.bin is that release\'s disc (else ~/gamefiles/<r>/disc.bin)')
    for p in (s, i, r):
        p.add_argument('--regions', default=','.join(REGIONS))
    a = ap.parse_args()
    a.regions = [x for x in getattr(a, 'regions', '').split(',') if x]
    sys.exit(dict(source=source, image=image, run=run, port=port)[a.cmd](a))


if __name__ == '__main__':
    main()
