#!/usr/bin/env python3
"""Recover the source unit and exact build profile behind every accepted exact function.

Reads stored MATCH records from the legacy slot worktrees (read-only, or from a snapshot copy of
them), locates the source file that produced each record, and searches the finite build-profile
matrix (compiler x assembler x -G x relocate/bindings, plus any recorded extra flags) until a fresh
compile checked by tools/check.py reports MATCH. Writes config/units.json.

Nothing is written into the worktrees: objects go to build/recover/. Stored JSON is used only to
pick *what* to rebuild and in which order; a function is reproduced only when check.py, run as a
subprocess on a freshly compiled object, prints MATCH for it.
"""
import argparse
import collections
import concurrent.futures as cf
import csv
import datetime
import difflib
import hashlib
import json
import os
import re
import subprocess
import sys
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ORIGINAL = ROOT / 'inputs/extracted/SLPM_620.05'
COMPILE = ROOT / 'tools/ee-gcc/compile.py'
CHECK = ROOT / 'tools/check.py'
SLOTS = 'ABCDEFGH'
COMPILERS = ('2.9-ee-991111', '2.9-ee-990721', '2.9-ee-991111-01')
ASSEMBLERS = ('2.9-ee-991111', '2.9-ee-991111a', '2.9-ee-991111-01')
SMALL = (0, 8)
SRC_EXT = {'.c': 'c', '.cpp': 'c++', '.cc': 'c++', '.cxx': 'c++'}
# frontend flags that legacy units recorded explicitly (profile docs, commands, file names)
KNOWN_FLAGS = {'-fno-gcse', '-fno-exceptions', '-fno-schedule-insns', '-fno-schedule-insns2',
               '-fno-strict-aliasing', '-ffast-math', '-fno-rtti', '-fno-common', '-fno-inline',
               '-fno-delayed-branch', '-fno-builtin', '-fno-peephole', '-fno-expensive-optimizations',
               '-fno-regmove', '-fno-cse-follow-jumps', '-fno-rerun-cse-after-loop', '-fsigned-char',
               '-funsigned-char', '-fno-defer-pop', '-fno-omit-frame-pointer', '-fomit-frame-pointer',
               '-fno-force-mem', '-fno-thread-jumps', '-fno-caller-saves', '-fvolatile', '-mno-mips16'}


def log(*a):
    print(time.strftime('%H:%M:%S'), *a, file=sys.stderr, flush=True)


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_json_values(path):
    text = path.read_text()
    if path.suffix == '.jsonl':
        return [json.loads(line) for line in text.splitlines() if line.strip()]
    return [json.loads(text)]


def walk(value, ancestors=()):
    """Same MATCH-record walk as tools/checkpoint.py; also yields the enclosing dicts (nearest first)."""
    if isinstance(value, dict):
        if value.get('accepted') is False or value.get('rejected') is True:
            return
        if value.get('status') == 'MATCH' and all(k in value for k in ('original_address', 'symbol', 'compiled_size')):
            yield value, ancestors
        for child in value.values():
            yield from walk(child, (value,) + ancestors)
    elif isinstance(value, list):
        for child in value:
            yield from walk(child, ancestors)


CTX_KEYS = ('source', 'src', 'object', 'obj', 'unit', 'compiler', 'compiler_version', 'assembler', 'assembler_version',
            'flags', 'small_data', 'language', 'bindings', 'profile', 'compile_command', 'command', 'opt', 'relocate')


def record_context(ancestors):
    """Nearest-ancestor values of the keys that describe how a stored record was produced."""
    ctx = {}
    for a in ancestors:
        for k in CTX_KEYS:
            if k in a and k not in ctx and not isinstance(a[k], dict) and not (isinstance(a[k], list) and a[k] and isinstance(a[k][0], (dict, list))):
                ctx[k] = a[k]
            elif k == 'profile' and isinstance(a.get(k), dict) and k not in ctx:
                ctx[k] = a[k]
    return ctx


def parse_flag_list(flags):
    """compile.py-style or raw cc1-style flag list -> partial profile."""
    p = {}
    fl = []
    i = 0
    flags = [str(x) for x in flags]
    while i < len(flags):
        x = flags[i]
        nxt = flags[i + 1] if i + 1 < len(flags) else None
        if '=' in x and x.startswith('--') and not x.startswith(('--flag=', '--asm-flag=')):
            x, nxt = x.split('=', 1)
            i -= 1
        if x == '--compiler-version' and nxt:
            p['compiler'] = nxt; i += 2; continue
        if x == '--assembler-version' and nxt:
            p['assembler'] = nxt; i += 2; continue
        if x == '--small-data' and nxt:
            try:
                p['small_data'] = int(nxt)
            except ValueError:
                pass
            i += 2; continue
        if x == '--language' and nxt:
            p['language'] = nxt; i += 2; continue
        if x == '--opt' and nxt:
            p['opt'] = nxt; i += 2; continue
        if x.startswith('--flag='):
            fl.append(x[7:]); i += 1; continue
        if x == '--flag' and nxt:
            fl.append(nxt); i += 2; continue
        if x == '--relocate':
            p['relocate'] = True; i += 1; continue
        m = re.match(r'^-G ?(\d+)$', x)
        if m:
            p['small_data'] = int(m.group(1)); i += 1; continue
        if x == '-G' and nxt and nxt.isdigit():
            p['small_data'] = int(nxt); i += 2; continue
        if re.match(r'^-O[0-3s]?$', x):
            p['opt'] = x; i += 1; continue
        if x.startswith(('-f', '-m')):
            fl.append(x)
        i += 1
    if fl:
        p['flags'] = tuple(fl)
    return p


def ctx_profile(ctx):
    p = {}
    if any(k in ctx for k in ('flags', 'compiler', 'compiler_version', 'profile', 'compile_command', 'command', 'small_data', 'assembler_version')):
        p['given'] = True
    if isinstance(ctx.get('profile'), dict):
        p.update(profile_from_dict(ctx['profile'], None))
    elif isinstance(ctx.get('profile'), str):
        p.update({k: v for k, v in parse_flag_list(ctx['profile'].split()).items()})
    for k in ('compile_command', 'command'):
        if isinstance(ctx.get(k), list):
            parsed = parse_command(ctx[k])
            if parsed:
                p.update({kk: vv for kk, vv in parsed[1].items() if kk not in ('object',) and vv != ()})
        elif isinstance(ctx.get(k), str) and 'compile.py' in ctx[k]:
            parsed = parse_command(ctx[k].split())
            if parsed:
                p.update({kk: vv for kk, vv in parsed[1].items() if kk not in ('object',) and vv != ()})
    if isinstance(ctx.get('flags'), list):
        p.update(parse_flag_list(ctx['flags']))
    elif isinstance(ctx.get('flags'), str):
        p.update(parse_flag_list(ctx['flags'].split()))
    p.update({k: v for k, v in profile_from_dict(ctx, None).items() if k not in p or k in ('compiler', 'assembler')})
    return p


# ---------------------------------------------------------------- profiles

def profile_key(p):
    return (p['compiler'], p['assembler'], p['small_data'], p['language'], p.get('opt', '-O2'), tuple(p.get('flags', ())), tuple(p.get('asm_flags', ())))


def compile_args(p):
    args = ['--opt=' + p.get('opt', '-O2'), '--small-data', str(p['small_data']), '--language', p['language'],
            '--compiler-version', p['compiler'], '--assembler-version', p['assembler']]
    args += ['--flag=' + f for f in p.get('flags', ())]
    args += ['--asm-flag=' + f for f in p.get('asm_flags', ())]
    return args


def short(p):
    s = '%s+as%s.G%d.%s' % (p['compiler'].replace('2.9-ee-', ''), p['assembler'].replace('2.9-ee-', ''), p['small_data'], p['language'])
    if p.get('opt', '-O2') != '-O2':
        s += '.' + p['opt'].lstrip('-')
    for f in p.get('flags', ()):
        s += '.' + f.lstrip('-')
    return s


def hints_from_text(text):
    """Profile hints from a file name / path / command-ish text. Returns dict of preferred values."""
    t = text.lower().replace('2.9-ee-', '').replace('2.9_ee_', '')
    h = {'compiler': [], 'assembler': [], 'small_data': [], 'flags': [], 'opt': []}
    if re.search(r'991111[-_]?01', t):
        h['compiler'].append('2.9-ee-991111-01')
        h['assembler'].append('2.9-ee-991111-01')
    if '990721' in t:
        h['compiler'].append('2.9-ee-990721')
    if re.search(r'991111a', t):
        h['assembler'].append('2.9-ee-991111a')
    if re.search(r'(?<![a-z0-9])(g|sd|gp|small)[-_]?8(?![0-9])', t) or re.search(r'-g ?8\b', t):
        h['small_data'].append(8)
    if re.search(r'(?<![a-z0-9])(g|sd|gp)[-_]?0(?![0-9])', t) or 'nogp' in t:
        h['small_data'].append(0)
    if 'nogcse' in t or 'no-gcse' in t or 'no_gcse' in t:
        h['flags'].append(('-fno-gcse',))
    if re.search(r'nosched2|no-schedule-insns2', t):
        h['flags'].append(('-fno-schedule-insns2',))
    elif re.search(r'nosched|no-schedule-insns', t):
        h['flags'].append(('-fno-schedule-insns',))
    if 'noexcept' in t or 'no-exceptions' in t:
        h['flags'].append(('-fno-exceptions',))
    if 'no-strict-aliasing' in t or 'nostrictalias' in t or 'no_strict_aliasing' in t:
        h['flags'].append(('-fno-strict-aliasing',))
    if 'no-exceptions' in t and 'no-gcse' in t:
        h['flags'].append(('-fno-exceptions', '-fno-gcse'))
    for o in ('o1', 'o3', 'os'):
        if re.search(r'(?<![a-z0-9])' + o + r'(?![a-z0-9])', t):
            h['opt'].append('-' + o.upper() if o != 'os' else '-Os')
    return h


def profile_from_dict(d, language):
    """Profile JSON docs use several spellings; return a partial profile."""
    p = {}
    for k in ('compiler', 'compiler_version', 'frontend'):
        if isinstance(d.get(k), str):
            v = d[k] if d[k].startswith('2.9') else '2.9-ee-' + d[k]
            if v in COMPILERS:
                p['compiler'] = v
    for k in ('assembler', 'assembler_version', 'as'):
        if isinstance(d.get(k), str):
            v = d[k] if d[k].startswith('2.9') else '2.9-ee-' + d[k]
            if v in ASSEMBLERS:
                p['assembler'] = v
    for k in ('small_data', 'G', 'g', 'gp'):
        if isinstance(d.get(k), int):
            p['small_data'] = d[k]
    for k in ('optimization', 'opt'):
        if isinstance(d.get(k), str) and d[k].startswith('-O'):
            p['opt'] = d[k]
    fl = d.get('flags') or d.get('extra_flags') or d.get('compiler_flags') or d.get('frontend_flags')
    if isinstance(fl, list) and all(isinstance(x, str) for x in fl):
        p['flags'] = tuple(x for x in fl if x.startswith('-f') or x.startswith('-m'))
    if isinstance(d.get('language'), str) and d['language'] in ('c', 'c++'):
        p['language'] = d['language']
    for k in ('relocate', 'checker_relocate'):
        if isinstance(d.get(k), bool):
            p['relocate'] = d[k]
    if isinstance(d.get('bindings'), str):
        p['bindings'] = d['bindings']
    return p


def parse_command(argv):
    """Parse a recorded compile.py command line into (source, partial profile)."""
    if not isinstance(argv, list) or not any(isinstance(x, str) and x.endswith('compile.py') for x in argv):
        return None
    argv = [str(x) for x in argv]
    i = next(i for i, x in enumerate(argv) if x.endswith('compile.py'))
    rest = argv[i + 1:]
    p = {'flags': [], 'asm_flags': []}
    src = None
    j = 0
    while j < len(rest):
        x = rest[j]
        nxt = rest[j + 1] if j + 1 < len(rest) else None
        if x == '-o':
            p['object'] = nxt; j += 2; continue
        if x == '--small-data':
            p['small_data'] = int(nxt); j += 2; continue
        if x == '--compiler-version':
            p['compiler'] = nxt; j += 2; continue
        if x == '--assembler-version':
            p['assembler'] = nxt; j += 2; continue
        if x == '--language':
            p['language'] = nxt; j += 2; continue
        if x == '--opt':
            p['opt'] = nxt; j += 2; continue
        if x.startswith('--flag='):
            p['flags'].append(x[7:]); j += 1; continue
        if x == '--flag':
            p['flags'].append(nxt); j += 2; continue
        if x.startswith('--asm-flag='):
            p['asm_flags'].append(x[11:]); j += 1; continue
        if x == '--keep-asm':
            j += 1; continue
        if not x.startswith('-') and src is None:
            src = x
        j += 1
    p['flags'] = tuple(p['flags'])
    p['asm_flags'] = tuple(p['asm_flags'])
    return src, p


# ---------------------------------------------------------------- C++ name keys

def _read_names(s, i):
    """Read a g++ 2.9 class qualifier at s[i:] (<len><name> or Q<n><len><name>...)."""
    names = []
    count = 1
    if i < len(s) and s[i] == 'Q':
        if i + 1 < len(s) and s[i + 1] == '_':
            m = re.match(r'_(\d+)_', s[i + 1:])
            if not m:
                return names
            count = int(m.group(1)); i += 1 + m.end()
        elif i + 1 < len(s) and s[i + 1].isdigit():
            count = int(s[i + 1]); i += 2
    for _ in range(count):
        m = re.match(r'\d+', s[i:])
        if not m:
            break
        n = int(m.group(0)); i += m.end()
        names.append(s[i:i + n]); i += n
    return names


def mangled_keys(sym):
    """Identifiers that a source defining `sym` must contain (plus the full name, for C sources)."""
    keys = {sym}
    m = re.match(r'^_GLOBAL_\$[ID]\$(.+)$', sym)
    if m:
        # static constructor/destructor: named after the first global of its file
        rest = m.group(1)
        keys.add(rest.split('$')[-1])
        return keys | mangled_keys(rest) | set(TOKEN.findall(rest.split('$')[-1]))
    if sym.startswith('_$_'):
        names = _read_names(sym, 3)
        return keys | set(names[-1:])
    if sym.startswith('__'):
        # constructor __<class>... or operator __op..__<class>
        names = _read_names(sym, 2)
        if names and names[-1]:
            return keys | {names[-1]}
        k = sym.find('__', 2)
        if k > 0:
            names = _read_names(sym, k + 2)
            if names and names[-1]:
                return keys | {names[-1]}
        return keys
    k = sym.find('__', 1)
    if k > 0:
        keys.add(sym[:k])
    return keys


TOKEN = re.compile(r'[A-Za-z_]\w*')
TOKEN_DOLLAR = re.compile(r'[A-Za-z_$][\w$]*')


# ---------------------------------------------------------------- recovery state

class Recovery:
    def __init__(self, a):
        self.a = a
        self.trees = a.snapshot or a.worktrees
        self.work = a.work
        self.lock = threading.Lock()
        self.tls = threading.local()
        self.compile_cache = {}   # (slot, src, profile_key) -> (obj path | None, defined set)
        self.check_cache = {}     # (obj, relocate, bindings) -> {addr: status}
        self.key_locks = collections.defaultdict(threading.Lock)
        self.covered = {}         # addr -> list of unit keys
        self.units = {}           # unit key -> dict
        self.profile_success = collections.Counter()
        self.stats = collections.Counter()
        self.inventory = {int(r['address'], 0): r for r in csv.DictReader(open(ROOT / 'functions.csv'))}
        self.names = collections.defaultdict(list)
        for addr, r in self.inventory.items():
            self.names[r['name']].append(addr)
        ex = json.loads((ROOT / 'config/excluded_matches.json').read_text())
        self.excluded = {int(k, 0) for k in ex}

    # ---------------- inputs
    def slot_dirs(self):
        return [(s, self.trees / ('slot-' + s)) for s in SLOTS if (self.trees / ('slot-' + s)).is_dir()]

    def load_records(self):
        recs = collections.defaultdict(list)
        counted = {}
        disagree = []
        for slot, w in self.slot_dirs():
            for folder in ('artifacts', 'build'):
                for path in sorted((w / folder).rglob('*.json*')):
                    if path.suffix not in ('.json', '.jsonl'):
                        continue
                    try:
                        values = load_json_values(path)
                    except (ValueError, UnicodeError, OSError):
                        continue
                    rel = str(path.relative_to(w))
                    for v in values:
                        for r, anc in walk(v):
                            try:
                                addr = int(r['original_address'], 0)
                            except (TypeError, ValueError):
                                continue
                            o = self.inventory.get(addr)
                            if not o or o['name'] != r['symbol'] or int(o['size']) != r.get('original_size') or r.get('compiled_size') != r.get('original_size'):
                                disagree.append((slot, rel, r.get('symbol'), r.get('original_address')))
                                continue
                            needs = {}
                            for row in r.get('relocations', []) or []:
                                b = row.get('binding', '')
                                if b.startswith('explicit_'):
                                    needs[b] = row.get('symbol_address')
                            ctx = record_context(anc)
                            rec = dict(slot=slot, file=rel, addr=addr, symbol=r['symbol'], object_symbol=r.get('object_symbol', r['symbol']),
                                       relocate=('relocations' in r or 'relocation_count' in r), needs=needs, ctx=ctx,
                                       ctx_profile=ctx_profile(ctx))
                            for k in ('source', 'src', 'object', 'obj', 'unit', 'bindings'):
                                if isinstance(ctx.get(k), str) and ctx[k]:
                                    rec[k if k not in ('src', 'obj') else {'src': 'source', 'obj': 'object'}[k]] = ctx[k]
                            recs[addr].append(rec)
                            if addr not in self.excluded:
                                counted[addr] = rec
        self.records, self.counted, self.disagree = recs, counted, disagree

    def index_sources(self):
        self.sources = []   # dicts slot, rel, path, lang, tokens
        self.src_by_rel = {}
        self.src_by_stem = collections.defaultdict(list)
        self.idx = {}
        self.by_token = collections.defaultdict(list)
        for slot, w in self.slot_dirs():
            for path in sorted(w.rglob('*')):
                if path.suffix not in SRC_EXT or not path.is_file() or '.git' in path.parts:
                    continue
                rel = str(path.relative_to(w))
                if rel.startswith(('tools/', 'tests/')):
                    continue
                try:
                    text = path.read_text(errors='replace')
                except OSError:
                    continue
                toks = set(TOKEN.findall(text)) | set(TOKEN_DOLLAR.findall(text))
                i = len(self.sources)
                self.sources.append(dict(slot=slot, rel=rel, path=path, lang=SRC_EXT[path.suffix], tokens=toks, size=len(text), sha=hashlib.sha256(path.read_bytes()).hexdigest()))
                self.src_by_rel[(slot, rel)] = i
                self.src_by_stem[(slot, path.stem)].append(i)
                self.idx[id(self.sources[-1])] = i
                for t in toks:
                    self.by_token[t].append(i)
        log('indexed', len(self.sources), 'sources')

    def index_bindings(self):
        self.bindings = []  # dicts slot, rel, symbols, sections
        for slot, w in self.slot_dirs():
            for path in sorted(w.rglob('*.json')):
                if '.git' in path.parts or path.stat().st_size > 200000:
                    continue
                try:
                    d = json.loads(path.read_text())
                except (ValueError, UnicodeError, OSError):
                    continue
                if not isinstance(d, dict) or not d or set(d) - {'symbols', 'sections'}:
                    continue
                if not all(isinstance(d.get(k, {}), dict) for k in ('symbols', 'sections')):
                    continue
                self.bindings.append(dict(slot=slot, rel=str(path.relative_to(w)), path=path,
                                          symbols=set(d.get('symbols', {})), sections=set(d.get('sections', {}))))
        log('indexed', len(self.bindings), 'bindings files')

    def index_prose(self):
        """Claims/status prose lines per slot; units are mentioned by stem or short id (e.g. A85)."""
        self.prose = collections.defaultdict(list)
        for slot, w in self.slot_dirs():
            for path in sorted((w / 'docs').glob('*')):
                if path.suffix in ('.txt', '.md') and path.is_file():
                    for line in path.read_text(errors='replace').splitlines():
                        if line.strip():
                            self.prose[slot].append(line)
        self.prose_cache = {}

    def prose_hints(self, slot, stem):
        key = (slot, stem)
        if key in self.prose_cache:
            return self.prose_cache[key]
        ids = {stem}
        m = re.match(r'^slot_([A-H](?:_)?[A-Za-z0-9_]*)$', stem)
        if m:
            ids.add(m.group(1).lstrip('_'))
            if '_' in m.group(1)[1:2]:
                ids.add(m.group(1)[2:])
        ids = {i for i in ids if len(i) >= 3}
        pats = [re.compile(r'(?<![A-Za-z0-9_])(?:slot_)?' + re.escape(i) + r'(?![A-Za-z0-9])') for i in ids]
        out = [line[:400] for line in self.prose.get(slot, []) if any(p.search(line) for p in pats)][:12]
        self.prose_cache[key] = out
        return out

    def index_profiles(self):
        """Recorded profiles: per (slot, source stem) list of partial profiles, in preference order."""
        self.recorded = collections.defaultdict(list)
        for slot, w in self.slot_dirs():
            for path in sorted(list((w / 'docs').glob('*.json')) + list(w.glob('*profile*.json'))):
                try:
                    d = json.loads(path.read_text())
                except (ValueError, UnicodeError, OSError):
                    continue
                if not isinstance(d, dict):
                    continue
                if 'profile' in path.name and any(k in d for k in ('compiler', 'small_data', 'assembler', 'relocate', 'optimization')):
                    stem = path.name.replace('_profile.json', '').replace('.profile.json', '')
                    self.recorded[(slot, stem)].append(profile_from_dict(d, None))
                    continue
                for k, v in d.items():
                    if isinstance(v, dict) and isinstance(k, str) and Path(k).suffix in SRC_EXT:
                        self.recorded[(slot, Path(k).stem)].append(profile_from_dict(v, None))
            # recorded compile commands, and unit tables ({"source": ..., "flags"/"compiler": ...})
            for folder in ('artifacts', 'build', 'docs'):
                for path in sorted((w / folder).rglob('*.json')):
                    if path.stat().st_size > 5000000:
                        continue
                    try:
                        d = json.loads(path.read_text())
                    except (ValueError, OSError, UnicodeError):
                        continue
                    for cmd in self._commands(d):
                        parsed = parse_command(cmd)
                        if parsed and parsed[0]:
                            src, p = parsed
                            self.recorded[(slot, Path(src).stem)].append(p)
                            if p.get('object'):
                                self.recorded[(slot, 'obj:' + Path(p['object']).stem)].append(p)
                    for t in self._tables(d):
                        p = ctx_profile(t)
                        if not p:
                            continue
                        for k in ('source', 'src'):
                            if isinstance(t.get(k), str) and Path(t[k]).suffix in SRC_EXT:
                                self.recorded[(slot, Path(t[k]).stem)].append(p)
                        for k in ('object', 'obj'):
                            if isinstance(t.get(k), str) and t[k].endswith('.o'):
                                self.recorded[(slot, 'obj:' + Path(t[k]).stem)].append(p)
                        if isinstance(t.get('unit'), str):
                            self.recorded[(slot, Path(t['unit']).stem)].append(p)
        log('recorded profile hints for', len(self.recorded), 'stems')

    def _tables(self, v):
        if isinstance(v, dict):
            if any(isinstance(v.get(k), str) for k in ('source', 'src', 'object', 'obj', 'unit')):
                yield v
            for c in v.values():
                yield from self._tables(c)
        elif isinstance(v, list):
            for c in v:
                yield from self._tables(c)

    def _commands(self, v):
        if isinstance(v, list) and v and all(isinstance(x, str) for x in v) and any(x.endswith('compile.py') for x in v):
            yield v
        elif isinstance(v, dict):
            for c in v.values():
                yield from self._commands(c)
        elif isinstance(v, list):
            for c in v:
                yield from self._commands(c)

    # ---------------- build + check
    def compile(self, src, prof):
        key = (src['slot'], src['rel'], profile_key(prof))
        with self.lock:
            if key in self.compile_cache:
                return self.compile_cache[key]
            klock = self.key_locks[key]
        with klock:
            with self.lock:
                if key in self.compile_cache:
                    return self.compile_cache[key]
            h = hashlib.sha1(repr(key).encode()).hexdigest()[:16]
            obj = self.work / 'obj' / src['slot'] / (Path(src['rel']).stem[:60] + '.' + h + '.o')
            obj.parent.mkdir(parents=True, exist_ok=True)
            marker = obj.with_suffix('.status')
            if marker.exists() and marker.read_text().startswith(src['sha'] + ' '):
                ok = marker.read_text().split()[1] == 'ok'   # cached result of an earlier run
                self.stats['cached_compiles'] += 1
            else:
                cmd = [sys.executable, str(COMPILE), str(src['path']), '-o', str(obj)] + compile_args(prof)
                if obj.exists():
                    obj.unlink()
                r = subprocess.run(cmd, capture_output=True, text=True, cwd=str(self.work))
                self.stats['compiles'] += 1
                ok = r.returncode == 0 and obj.exists()
                marker.write_text(src['sha'] + (' ok\n' if ok else ' fail\n'))
            if not ok:
                res = (None, frozenset())
            else:
                res = (obj, frozenset(defined_functions(obj)))
            with self.lock:
                self.compile_cache[key] = res
            return res

    def check(self, obj, relocate, bindings_path, defined):
        key = (str(obj), relocate, str(bindings_path) if bindings_path else None)
        with self.lock:
            if key in self.check_cache:
                return self.check_cache[key]
        res = run_checks(obj, relocate, bindings_path, defined, self.names, self.work / 'maps')
        self.stats['checks'] += 1
        with self.lock:
            self.check_cache[key] = res
        return res

    # ---------------- search
    def candidate_sources(self, addrs, refs):
        keysets = {a: mangled_keys(self.inventory[a]['name']) for a in addrs}
        score = collections.Counter()
        for a, keys in keysets.items():
            hit = set()
            for k in keys:
                hit.update(self.by_token.get(k, ()))
            for i in hit:
                score[i] += 1
        ref_stems = [norm_stem(r) for r in refs]
        ref_slots = {r.split(':', 1)[0] for r in refs}
        out = []
        for i, n in score.items():
            s = self.sources[i]
            st = norm_stem(s['slot'] + ':' + s['rel'])
            sim = max((difflib.SequenceMatcher(None, st, r).ratio() for r in ref_stems), default=0)
            same_slot = s['slot'] in ref_slots
            src_dir = s['rel'].startswith('src/')
            out.append((-n, -(sim + 0.15 * same_slot + 0.1 * src_dir), s['size'], i))
        out.sort()
        return [self.sources[x[3]] for x in out]

    def profile_order(self, src, refs, hint_profiles):
        lang = src['lang']
        hints = {'compiler': [], 'assembler': [], 'small_data': [], 'flags': [], 'opt': []}
        for t in refs + [src['rel']]:
            h = hints_from_text(t.split(':', 1)[-1])
            for k in hints:
                hints[k] += h[k]
        explicit = []
        for p in hint_profiles:
            q = dict(compiler=p.get('compiler', '2.9-ee-991111'), assembler=p.get('assembler', '2.9-ee-991111'),
                     small_data=p.get('small_data', 0), language=p.get('language') or lang, opt=p.get('opt', '-O2'),
                     flags=tuple(f for f in p.get('flags', ()) if f in KNOWN_FLAGS or f.startswith('-fno-')),
                     asm_flags=tuple(p.get('asm_flags', ())))
            if q['language'] != lang or q['compiler'] not in COMPILERS or q['assembler'] not in ASSEMBLERS or q['small_data'] not in (0, 8):
                continue
            if q['opt'] not in ('-O2', '-O1', '-O3', '-Os', '-O0', '-O'):
                continue
            explicit.append(q)
            if p.get('compiler'):
                hints['compiler'].append(p['compiler'])
            if 'small_data' in p:
                hints['small_data'].append(p['small_data'])
            if p.get('assembler'):
                hints['assembler'].append(p['assembler'])
            if q['flags']:
                hints['flags'].append(q['flags'])
        flagsets = [()] + list(dict.fromkeys(tuple(f) for f in hints['flags']))
        if lang == 'c++' and ('-fno-exceptions',) not in flagsets:
            flagsets.append(('-fno-exceptions',))
        for fs in self.a.fallback_flagsets:
            fs = tuple(fs) if lang == 'c' else tuple(dict.fromkeys(('-fno-exceptions',) + tuple(fs)))
            if fs not in flagsets:
                flagsets.append(fs)
        opts = ['-O2'] + [o for o in dict.fromkeys(hints['opt']) if o != '-O2']
        matrix = []
        for c in COMPILERS:
            for asm in ASSEMBLERS:
                for g in SMALL:
                    for fl in flagsets:
                        for o in opts:
                            matrix.append(dict(compiler=c, assembler=asm, small_data=g, language=lang, opt=o, flags=fl, asm_flags=()))
        def rank(p):
            sc = 0
            sc += 3 * (p['compiler'] in hints['compiler'])
            sc += 2 * (p['assembler'] in hints['assembler'])
            sc += 2 * (p['small_data'] in hints['small_data'])
            sc += 2 * (p['flags'] in hints['flags']) - 4 * (bool(p['flags']) and p['flags'] not in hints['flags'] and p['flags'] != ('-fno-exceptions',))
            sc -= 1 * (p['flags'] == ('-fno-exceptions',) and p['flags'] not in hints['flags'])
            sc -= 3 * (p['opt'] != '-O2' and p['opt'] not in hints['opt'])
            # assembler defaults unless hinted
            sc -= 0.5 * (p['assembler'] != '2.9-ee-991111' and p['assembler'] not in hints['assembler'])
            with self.lock:
                prior = self.profile_success[profile_key(p)]
            return (-sc, -prior)
        matrix.sort(key=rank)
        self.tls.explicit = {profile_key(p) for p in explicit}
        seen = set()
        out = []
        for p in explicit + matrix:
            k = profile_key(p)
            if k not in seen:
                seen.add(k)
                out.append(p)
        return out

    def bindings_for(self, needs, refs, slot, named=None):
        """Candidate bindings files that define every explicit binding the stored record used."""
        if not needs:
            return [None]
        if named:
            refs = [slot + ':' + named] + list(refs)
        syms = {k.split(':', 1)[1] for k in needs if k.startswith('explicit_symbol:')}
        secs = {k.split(':', 1)[1] for k in needs if k.startswith('explicit_section:')}
        cands = [b for b in self.bindings if syms <= b['symbols'] and secs <= b['sections']]
        ref_stems = [norm_stem(r) for r in refs]
        exact = set()
        for r in refs:
            sl, path = r.split(':', 1)
            for st in record_stems(path) + [Path(path).stem]:
                exact.add((sl, st))
        def rank(b):
            st = norm_stem(b['slot'] + ':' + b['rel'])
            sim = max((difflib.SequenceMatcher(None, st, r).ratio() for r in ref_stems), default=0)
            base = re.sub(r'([._]bindings)$', '', Path(b['rel']).stem)
            hit = (b['slot'], base) in exact or (b['slot'], Path(b['rel']).parent.name) in exact
            return (-(sim + 0.3 * (b['slot'] == slot) + 2 * hit), len(b['symbols']) + len(b['sections']))
        cands.sort(key=rank)
        return cands[:12]

    def solve_group(self, item):
        """item: (slot, record file, [addrs]). Find units reproducing as many addrs as possible."""
        slot, rfile, addrs = item
        with self.lock:
            todo = [a for a in addrs if a not in self.covered]
        if not todo:
            return
        refs = []
        exact_srcs = []
        ctx_profiles = []   # (stem or None, partial profile)
        for a in todo:
            recs = [self.counted[a]] + [r for r in self.records[a] if r is not self.counted[a]]
            for r in recs:
                for k in ('source', 'object', 'unit'):
                    if r.get(k):
                        ref = r['slot'] + ':' + r[k]
                        if ref not in refs:
                            refs.append(ref)
                        stem = Path(r[k]).stem
                        if k == 'source' and (r['slot'], r[k]) in self.src_by_rel:
                            exact_srcs.append(self.src_by_rel[(r['slot'], r[k])])
                        elif k == 'source' and (r['slot'], 'src/' + Path(r[k]).name) in self.src_by_rel:
                            exact_srcs.append(self.src_by_rel[(r['slot'], 'src/' + Path(r[k]).name)])
                        else:
                            d = str(Path(r[k]).parent)
                            for i in self.src_by_stem.get((r['slot'], stem), []):
                                srel = self.sources[i]['rel']
                                if srel.startswith('src/') or str(Path(srel).parent) == d:
                                    exact_srcs.append(i)
                if r.get('ctx_profile'):
                    st = Path(r.get('source') or r.get('object') or r.get('unit') or '').stem or None
                    ctx_profiles.append((r['slot'], st, r['ctx_profile']))
            for r in recs:
                ref = r['slot'] + ':' + r['file']
                if ref not in refs:
                    refs.append(ref)
        for a in todo:
            for r in [self.counted[a]] + self.records[a]:
                d = str(Path(r['file']).parent)
                for st in record_stems(r['file']):
                    found = [i for i in self.src_by_stem.get((r['slot'], st), [])
                             if self.sources[i]['rel'].startswith(('src/', 'build/')) or str(Path(self.sources[i]['rel']).parent) == d]
                    # the slot's src/ tree is the primary copy; build/ and artifacts/ copies after it
                    found.sort(key=lambda i: (not self.sources[i]['rel'].startswith('src/'), not self.sources[i]['rel'].startswith('build/'), self.sources[i]['rel']))
                    exact_srcs += found
        cands = list(dict.fromkeys(exact_srcs))
        cands = [self.sources[i] for i in cands] + [c for c in self.candidate_sources(todo, refs) if self.idx[id(c)] not in cands]
        cands = cands[:max(self.a.max_sources, len(set(exact_srcs)))]
        for src in cands:
            with self.lock:
                todo = [a for a in todo if a not in self.covered]
            if not todo:
                return
            stem = Path(src['rel']).stem
            hint_profiles = [p for (sl, st, p) in ctx_profiles if sl == src['slot'] and st == stem]
            hint_profiles += list(self.recorded.get((src['slot'], stem), []))
            for r in refs:
                sl, path = r.split(':', 1)
                st = Path(path).name.split('.')[0]
                for suf in ('_check', '_result', '_results', '_trial', '_trials'):
                    st = st.replace(suf, '')
                hint_profiles += self.recorded.get((sl, 'obj:' + st), [])
            hint_profiles += [p for (sl, st, p) in ctx_profiles if not (sl == src['slot'] and st == stem)]
            profiles = self.profile_order(src, refs + ['prose:' + x for x in self.prose_hints(src['slot'], stem)], hint_profiles)
            failures = 0
            useful = False
            for n, prof in enumerate(profiles):
                with self.lock:
                    todo = [a for a in todo if a not in self.covered]
                if not todo:
                    return
                obj, defined = self.compile(src, prof)
                if obj is None:
                    failures += 1
                    if failures >= 3 and not useful:
                        break
                    continue
                present = [a for a in todo if self.inventory[a]['name'] in defined]
                if not present:
                    break   # source defines no wanted symbol that is still uncovered
                useful = True
                modes = []
                for a in present:
                    rec = self.counted[a]
                    for b in self.bindings_for(rec['needs'], refs, slot, rec.get('bindings')):
                        m = (rec['relocate'] or bool(rec['needs']), b['path'] if b else None, b)
                        if (m[0], m[1]) not in [(x[0], x[1]) for x in modes]:
                            modes.append(m)
                for relocate, bpath, b in modes:
                    res = self.check(obj, relocate, bpath, defined)
                    hits = [a for a, st in res.items() if st == 'MATCH' and a in self.counted]
                    if not hits:
                        continue
                    ukey = (src['slot'], src['rel'], profile_key(prof), relocate, str(bpath) if bpath else None)
                    with self.lock:
                        if ukey not in self.units:
                            self.units[ukey] = dict(src=src, profile=prof, relocate=relocate, bindings=b, matches=set(), groups=set(),
                                                    origin='recorded' if profile_key(prof) in self.tls.explicit else 'matrix-search')
                        u = self.units[ukey]
                        u['matches'].update(hits)
                        u['groups'].update((self.counted[x]['slot'], self.counted[x]['file']) for x in hits if x in addrs)
                        for a in hits:
                            self.covered.setdefault(a, [])
                            if ukey not in self.covered[a]:
                                self.covered[a].append(ukey)
                        self.profile_success[profile_key(prof)] += 1
                if n >= self.a.max_profiles:
                    break


def record_stems(rel):
    """Plausible source stems for a stored checker-output file name, most specific first."""
    name = Path(rel).name
    name = re.sub(r'\.(jsonl?)$', '', name)
    name = re.sub(r'([._](check|checks|result|results|trial|trials|exact|exact_check))+$', '', name)
    out = [name]
    first = name.split('.')[0]
    out.append(first)
    parts = first.split('_')
    for k in range(len(parts) - 1, 1, -1):
        out.append('_'.join(parts[:k]))
    return list(dict.fromkeys(x for x in out if x))


def norm_stem(ref):
    s = ref.lower()
    s = re.sub(r'\.(jsonl?|o|c|cpp|s)$', '', s)
    s = re.sub(r'(_|\.)(check|result|results)\b', '', s)
    s = s.replace('/build/', '/').replace(':build/', ':').replace(':src/', ':').replace(':artifacts/', ':')
    return s


def defined_functions(obj):
    """Names of defined STT_FUNC symbols in an ELF32 LE object (same rules as check.py --all)."""
    import struct
    data = Path(obj).read_bytes()
    if data[:7] != b'\x7fELF\x01\x01\x01':
        return set()
    shoff = struct.unpack_from('<I', data, 32)[0]
    shnum = struct.unpack_from('<H', data, 48)[0]
    secs = [struct.unpack_from('<IIIIIIIIII', data, shoff + i * 40) for i in range(shnum)]
    names = set()
    for s in secs:
        if s[1] not in (2, 11):
            continue
        strs = secs[s[6]]
        st = data[strs[4]:strs[4] + strs[5]]
        for pos in range(s[4], s[4] + s[5], 16):
            no, value, size, info, other, idx = struct.unpack_from('<IIIBBH', data, pos)
            if idx and info & 15 == 2:
                end = st.find(b'\0', no)
                names.add(st[no:end].decode('utf-8', errors='replace'))
    return names


def run_checks(obj, relocate, bindings, defined, names, mapdir):
    """Run tools/check.py on every inventory function the object defines.

    Names that occur once in the original are checked in one invocation; names with several
    original addresses (e.g. per-file static copies) get one invocation per address.
    Returns {original address: 'MATCH'|'MISMATCH'|'INVALID'}.
    """
    want = sorted(n for n in defined if n in names)
    out = {}
    if not want:
        return out
    rounds = []
    depth = max(len(names[n]) for n in want)
    for k in range(depth):
        batch = {n: names[n][k] for n in want if k < len(names[n])}
        rounds.append(batch)
    mapdir.mkdir(parents=True, exist_ok=True)
    for k, batch in enumerate(rounds):
        mp = mapdir / (Path(obj).stem + '.%d.%s.json' % (k, 'R' if relocate else 'N'))
        mp.write_text(json.dumps({n: hex(a) for n, a in batch.items()}))
        cmd = [sys.executable, str(CHECK), '--original', str(ORIGINAL), '--object', str(obj), '--address-map', str(mp)]
        for n in sorted(batch):
            cmd += ['--symbol', n]
        if relocate:
            cmd.append('--relocate')
        if bindings:
            cmd += ['--bindings', str(bindings)]
        r = subprocess.run(cmd, capture_output=True, text=True)
        try:
            res = json.loads(r.stdout)
        except ValueError:
            for n, a in batch.items():
                out[a] = 'INVALID'
            continue
        rows = res.get('functions', [res]) if 'functions' in res else [res]
        if 'symbol' not in res and 'functions' not in res:
            for n, a in batch.items():
                out[a] = 'INVALID'
            continue
        for row in rows:
            n = row.get('symbol')
            if n in batch:
                a = batch[n]
                ok = row.get('status') == 'MATCH' and row.get('original_address') and int(row['original_address'], 0) == a
                out[a] = 'MATCH' if ok else row.get('status', 'INVALID')
    return out


# ---------------------------------------------------------------- main

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--worktrees', type=Path, default=ROOT.parent / 'dw2-worktrees')
    ap.add_argument('--snapshot', type=Path, help='read a copy of the worktrees instead (paths are still recorded relative to each slot)')
    ap.add_argument('--targets', choices=('accepted', 'all'), default='accepted',
                    help='accepted: functions.csv status O (the accepted count); all: every stored accepted MATCH record')
    ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--max-sources', type=int, default=8)
    ap.add_argument('--max-profiles', type=int, default=60)
    ap.add_argument('--work', type=Path, default=ROOT / 'build/recover')
    ap.add_argument('--out', type=Path, default=ROOT / 'config/units.json')
    ap.add_argument('--report-json', type=Path, default=ROOT / 'build/recover/recovery.json')
    a = ap.parse_args()
    a.jobs = min(a.jobs, 3)
    a.fallback_flagsets = []
    a.work = a.work.resolve()
    a.worktrees = a.worktrees.resolve()
    if a.snapshot:
        a.snapshot = a.snapshot.resolve()
    t0 = time.time()
    R = Recovery(a)
    R.load_records()
    accepted = {addr for addr, r in R.inventory.items() if r['status'] == 'O'} - R.excluded
    if a.targets == 'accepted':
        targets = {x for x in R.counted if x in accepted}
    else:
        targets = set(R.counted)
    missing_records = sorted(accepted - set(R.counted)) if a.targets == 'accepted' else []
    R.counted = {x: R.counted[x] for x in targets}
    log('targets', len(targets), 'records', sum(len(v) for v in R.records.values()), 'disagreeing', len(R.disagree))
    R.index_sources()
    R.index_bindings()
    R.index_profiles()
    R.index_prose()
    groups = collections.defaultdict(list)
    file_size = collections.Counter()
    for x, recs in R.records.items():
        for f in {(r['slot'], r['file']) for r in recs}:
            file_size[f] += 1
    for x in sorted(targets):
        rec = R.counted[x]
        ptr = next((r for r in [rec] + R.records[x] if r.get('source') or r.get('object') or r.get('unit')), None)
        if ptr:
            groups[(ptr['slot'], 'ptr:' + (ptr.get('source') or ptr.get('object') or ptr.get('unit')))].append(x)
        else:
            # most specific stored record (fewest functions per file) points at the unit best
            best = min([rec] + R.records[x], key=lambda r: (file_size[(r['slot'], r['file'])], r is not rec))
            groups[(best['slot'], best['file'])].append(x)
    items = [(s, f, v) for (s, f), v in sorted(groups.items(), key=lambda kv: -len(kv[1]))]
    log('groups', len(items))

    def run_pass(items, label):
        done = 0
        with cf.ThreadPoolExecutor(a.jobs) as ex:
            futs = [ex.submit(R.solve_group, it) for it in items]
            for f in cf.as_completed(futs):
                f.result()
                done += 1
                if done % 50 == 0:
                    log(label, done, '/', len(items), 'covered', len(R.covered), 'compiles', R.stats['compiles'], 'checks', R.stats['checks'])
    run_pass(items, 'pass1')
    # second pass: uncovered targets alone, with every stored record as a pointer and a wider search
    left = sorted(targets - set(R.covered))
    if left:
        log('pass2 for', len(left), 'uncovered')
        a.max_sources = max(a.max_sources, 25)
        a.max_profiles = 200
        a.fallback_flagsets = [('-fno-gcse',), ('-fno-strict-aliasing',), ('-fno-schedule-insns',), ('-fno-schedule-insns2',)]
        run_pass([(R.counted[x]['slot'], R.counted[x]['file'], [x]) for x in left], 'pass2')
    left = sorted(targets - set(R.covered))

    # ------------- canonical unit per function
    def ukey_size(k):
        return len(R.units[k]['matches'])
    canonical = collections.defaultdict(set)
    for addr in sorted(R.covered):
        rec = R.counted[addr]
        ks = R.covered[addr]
        pref = [k for k in ks if (rec['slot'], rec['file']) in R.units[k]['groups']]
        ks2 = sorted(pref or ks, key=lambda k: (ukey_size(k), k[1], str(k)))
        canonical[ks2[0]].add(addr)
    units = []
    ids = collections.Counter()
    for k, addrs in sorted(canonical.items(), key=lambda kv: (kv[0][0], kv[0][1], str(kv[0]))):
        u = R.units[k]
        src, prof = u['src'], u['profile']
        base = '%s/%s@%s%s' % (src['slot'], Path(src['rel']).stem, short(prof), '.R' if u['relocate'] else '')
        if u['bindings']:
            base += '+' + Path(u['bindings']['rel']).stem
        ids[base] += 1
        uid = base if ids[base] == 1 else base + '#%d' % ids[base]
        b = u['bindings']
        live_src = a.worktrees / ('slot-' + src['slot']) / src['rel']
        entry = dict(
            id=uid, slot=src['slot'], source=src['rel'], source_sha256=sha256(src['path']),
            language=prof['language'],
            compile=dict(compiler_version=prof['compiler'], assembler_version=prof['assembler'], small_data=prof['small_data'],
                         opt=prof.get('opt', '-O2'), flags=list(prof.get('flags', ())), asm_flags=list(prof.get('asm_flags', ()))),
            compile_args=compile_args(prof),
            profile_origin=u['origin'],
            check=dict(relocate=u['relocate'],
                       bindings=(dict(slot=b['slot'], path=b['rel'], sha256=sha256(b['path'])) if b else None),
                       address_map='generated per invocation from the listed function addresses'),
            check_args=(['--relocate'] if u['relocate'] else []) + (['--bindings', 'slot-%s/%s' % (b['slot'], b['rel'])] if b else []),
            records=sorted({'%s:%s' % g for g in u['groups']}),
            functions=[dict(address=hex(x), symbol=R.inventory[x]['name'], size=int(R.inventory[x]['size'])) for x in sorted(addrs)],
            also_matches=sorted(hex(x) for x in u['matches'] - addrs),
        )
        if live_src.exists() and sha256(live_src) != entry['source_sha256']:
            entry['warning'] = 'live worktree source differs from the recovered snapshot copy'
        units.append(entry)
    total_bytes = sum(int(R.inventory[x]['size']) for x in R.covered)
    doc = dict(
        description='Source units and build profiles that rebuild the accepted exact functions (tools/recover_units.py). '
                    'Paths are relative to <worktrees>/slot-<slot>/. Rebuild with tools/verify_all.py.',
        generated_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(timespec='seconds'),
        worktrees=os.path.relpath(a.worktrees, ROOT),
        snapshot=str(a.snapshot) if a.snapshot else None,
        original=str(ORIGINAL.relative_to(ROOT)),
        target_set=a.targets,
        reproduced_functions=len(R.covered), reproduced_bytes=total_bytes,
        units=units)
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_text(json.dumps(doc, indent=1) + '\n')
    # ------------- machine-readable recovery details for the report
    notrep = []
    for x in left:
        rec = R.counted[x]
        tried = [s for s in R.candidate_sources([x], [rec['slot'] + ':' + rec['file']])[:25]]
        notrep.append(dict(address=hex(x), symbol=R.inventory[x]['name'], size=int(R.inventory[x]['size']),
                           record='%s:%s' % (rec['slot'], rec['file']), relocate=rec['relocate'], needs=sorted(rec['needs']),
                           all_records=sorted({'%s:%s' % (r['slot'], r['file']) for r in R.records[x]}),
                           candidate_sources=['%s:%s' % (s['slot'], s['rel']) for s in tried],
                           bindings_candidates=['%s:%s' % (b['slot'], b['rel']) for b in R.bindings_for(rec['needs'], [rec['slot'] + ':' + rec['file']], rec['slot']) if b]))
    extra = sorted(set(R.counted) - accepted) if a.targets == 'all' else sorted(set(addr for addr in R.records if addr not in accepted and addr not in R.excluded))
    rep = dict(targets=len(targets), target_bytes=sum(int(R.inventory[x]['size']) for x in targets),
               reproduced=len(R.covered), reproduced_bytes=total_bytes, units=len(units),
               not_reproduced=notrep, accepted_without_record=[hex(x) for x in missing_records],
               records_not_in_target=[dict(address=hex(x), symbol=R.inventory[x]['name'], size=int(R.inventory[x]['size']),
                                           records=sorted({'%s:%s' % (r['slot'], r['file']) for r in R.records[x]}),
                                           excluded=x in R.excluded) for x in sorted(set(R.records) - targets)],
               disagreeing_records=len(R.disagree), stats=dict(R.stats), seconds=round(time.time() - t0, 1))
    a.report_json.parent.mkdir(parents=True, exist_ok=True)
    a.report_json.write_text(json.dumps(rep, indent=1) + '\n')
    log('reproduced', len(R.covered), '/', len(targets), 'bytes', total_bytes, 'units', len(units), 'compiles', R.stats['compiles'],
        'checks', R.stats['checks'], 'seconds', round(time.time() - t0))
    return 0


if __name__ == '__main__':
    sys.exit(main())
