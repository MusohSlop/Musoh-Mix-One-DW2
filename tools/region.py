#!/usr/bin/env python3
"""Region builds: per-region function maps and binding derivation (US first).

    python3 -B tools/region.py map --region us

writes config/regions/us/functions.csv (the US inventory) from the Japanese inventory and both
executables' .mdebug and symbol tables. A US function row carries the address of its Japanese
counterpart (jp_address; empty for a function the Japanese build does not have).

verify_all.py --region us uses derive_bindings(): a unit's explicit bindings are Japanese
addresses, so each is re-based for the region executable. The new base is solved from the region
executable's own instruction words at the unit's relocation sites (the Japanese relocation of the
same object gives each site's target), and every site must agree; bindings that no instruction
reaches are found by their bytes in the region section, or by symbol name. When all of these miss
(the data moved and changed, e.g. a translated string), a binding is taken from the region's own
instructions: every site of it, in functions of any size, must have the region instruction at the same
offset with our opcode and registers, all region immediates must give one base, and the bound range must
lie in the region section of the same name. A binding that cannot be
derived is left out and reported, so its unit fails instead of matching by accident. A sidecar may
give "bindings_<region>" (a path) whose entries replace derived ones.

A function only the region executable has (a functions.csv row with an empty jp_address) is written as a
region-only unit: sidecar "functions": [] and "functions_<region>": [its region addresses], the whole source under
#if DW2_REGION >= DW2_REGION_US (include/region.h), bindings if any in "bindings_<region>" (region addresses).
Japan never builds it (tools/verify_all.py load_wave). The rows, per TU with the sidecar key:

    python3 -B tools/region.py only --region us [--tu 058_mobcon]

Region executables are game data: they stay under inputs/extracted (ignored by Git), like the
Japanese reference. config/regions/<region>/region.json names the file and its SHA-256.
"""
import argparse
import collections
import csv
import difflib
import json
import os
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf  # noqa: E402
from mips_reloc import all_symbols, section_name, relocate_function, RelocationError, NAMES  # noqa: E402
from mdebug import decode  # noqa: E402

JP_ELF = ROOT / 'inputs/extracted/SLPM_620.05'
M = 0xffffffff
TYPES = {v: k for k, v in NAMES.items()}


def region_dir(region):
    return ROOT / 'config/regions' / region


def region_config(region):
    p = region_dir(region) / 'region.json'
    if not p.is_file():
        raise SystemExit('unknown region %r (no %s)' % (region, p.relative_to(ROOT)))
    return json.loads(p.read_text())


def region_elf(region):
    return ROOT / region_config(region)['elf']


def load_map(region):
    """US inventory rows {address: row} and {jp address: us address}."""
    rows = {}
    jp = {}
    with open(region_dir(region) / 'functions.csv', newline='') as f:
        for r in csv.DictReader(f):
            a = int(r['address'], 0)
            rows[a] = r
            if r['jp_address']:
                jp[int(r['jp_address'], 0)] = a
    return rows, jp


# ---------------------------------------------------------------- function map

def functions(elf):
    """STT_FUNC symbols with a size: [(name, value, size)] in address order, one per address."""
    seen = {}
    for s in all_symbols(elf):
        if s['type'] == 2 and s['size'] and 0 < s['section'] < len(elf.sections) and s['section'] < 0xff00:
            seen.setdefault(s['value'], (s['name'], s['value'], s['size']))
    return [seen[a] for a in sorted(seen)]


def proc_keys(files):
    """{address: (fdr index, name, occurrence of that name in the fdr)} for every .mdebug procedure."""
    keys = {}
    for f in files:
        count = collections.Counter()
        for p in f['procs']:
            keys.setdefault(p['address'], (f['fd'], p['name'], count[p['name']]))
            count[p['name']] += 1
    return keys


def build_map(region):
    cfg = region_config(region)
    jp_elf, re_elf = Elf(JP_ELF), Elf(ROOT / cfg['elf'])
    jfiles, rfiles = decode(jp_elf.data), decode(re_elf.data)
    def tmp(n):  # compiler temporaries such as /tmp/ccoai8hO.c
        return re.fullmatch(r'cc[A-Za-z0-9]{6}\.[cs]', os.path.basename(n)) is not None
    fdmap = None
    if len(jfiles) != len(rfiles):   # Europe has one more SDK object file: match the files by name, in order
        fdmap = align_files(jfiles, rfiles)
        print('.mdebug files %d vs %d; region files without a Japanese file: %s' % (len(jfiles), len(rfiles), ', '.join(
            f['file'] for f in rfiles if f['fd'] not in fdmap)))
    else:
        for a, b in zip(jfiles, rfiles):
            if os.path.basename(a['file']) != os.path.basename(b['file']) and not (tmp(a['file']) and tmp(b['file'])):
                raise SystemExit('.mdebug file %d differs: %s vs %s' % (a['fd'], a['file'], b['file']))
    jkey, rkey = proc_keys(jfiles), proc_keys(rfiles)
    if fdmap is not None:   # region keys in Japanese file numbers (a region-only file keeps its own)
        rkey = {a: (fdmap.get(k[0], ('region', k[0])),) + k[1:] for a, k in rkey.items()}
    raddr = {k: a for a, k in rkey.items()}
    rfuncs = functions(re_elf)
    rsize = {a: s for n, a, s in rfuncs}
    rname = {a: n for n, a, s in rfuncs}
    # symbol-table fallback for functions without .mdebug procedures: k-th of a name in address order
    jby, rby = collections.defaultdict(list), collections.defaultdict(list)
    for n, a, s in functions(jp_elf):
        jby[n].append(a)
    for n, a, s in rfuncs:
        rby[n].append(a)
    inv = list(csv.DictReader(open(ROOT / 'functions.csv', newline='')))
    tu = {}
    for unit in json.loads((ROOT / 'config/tu_map.json').read_text())['units']:
        for f in unit['functions']:
            tu[int(f['address'], 0)] = (unit['tu'], unit['group'])
    mapped, how = {}, collections.Counter()
    for r in inv:
        a = int(r['address'], 0)
        k = jkey.get(a)
        if k and k in raddr and raddr[k] in rsize:
            mapped[a] = raddr[k]; how['mdebug'] += 1
            continue
        if k:
            how['jp only (mdebug)'] += 1
            continue
        js, rs = jby.get(r['name'], []), rby.get(r['name'], [])
        if a in js and len(js) == len(rs):
            mapped[a] = rs[js.index(a)]; how['symtab'] += 1
        else:
            how['jp only (symtab)'] += 1
    if len(set(mapped.values())) != len(mapped):
        raise SystemExit('two Japanese functions map to one region function')
    back = {u: j for j, u in mapped.items()}
    for j, u in mapped.items():
        if rname[u] != next(r['name'] for r in inv if int(r['address'], 0) == j):
            raise SystemExit('name differs for %#x -> %#x' % (j, u))
    # TU of a region-only function: the TU of the mapped functions in the same .mdebug file
    fd_tu = collections.defaultdict(collections.Counter)
    for u, k in rkey.items():
        if u in back and back[u] in tu:
            fd_tu[k[0]][tu[back[u]]] += 1
    out = []
    for n, a, s in rfuncs:
        j = back.get(a)
        if j is not None:
            t, g = tu.get(j, ('', 'unmapped'))
        else:
            c = fd_tu.get(rkey[a][0]) if a in rkey else None
            t, g = c.most_common(1)[0][0] if c else ('', 'unmapped')
        out.append(dict(name=n, address='%#x' % a, size=s, section='.text', jp_address='%#x' % j if j is not None else '',
                        tu=t, group=g))
    parent = cfg.get('parent')   # Europe was made from the US build: each row also names its parent-region address
    if parent:
        back_parent = {b: a for a, b in parent_map(Elf(ROOT / region_config(parent)['elf']), re_elf).items()}
        for r in out:
            a = back_parent.get(int(r['address'], 0))
            r[parent + '_address'] = '%#x' % a if a is not None else ''
        how['parent ' + parent] = len(back_parent)
    d = region_dir(region)
    d.mkdir(parents=True, exist_ok=True)
    with open(d / 'functions.csv', 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(out[0]), lineterminator='\n')
        w.writeheader()
        w.writerows(out)
    new = [r for r in out if not r['jp_address']]
    print(json.dumps(dict(region=region, functions=len(out), mapped=len(mapped), how=how, region_only=len(new),
                          region_only_bytes=sum(int(r['size']) for r in new),
                          jp_only=len(inv) - len(mapped)), indent=1))


def align_files(af, bf):
    """{b fd: a fd} for the .mdebug files of two builds, matched by name in order (compiler temporaries match)."""
    def nm(f):
        b = os.path.basename(f['file'])
        return '/tmp' if re.fullmatch(r'cc[A-Za-z0-9]{6}\.[cs]', b) else b
    sm = difflib.SequenceMatcher(None, [nm(f) for f in af], [nm(f) for f in bf], autojunk=False)
    return {bf[m.b + i]['fd']: af[m.a + i]['fd'] for m in sm.get_matching_blocks() for i in range(m.size)}


def parent_map(a_elf, b_elf):
    """{a address: b address} between two region builds (region.json "parent"): the same .mdebug procedure (files
    matched by name), else for a function without a procedure the k-th function of its name in address order."""
    af, bf = decode(a_elf.data), decode(b_elf.data)
    fdm = align_files(af, bf)
    bfun = {a for n, a, s in functions(b_elf)}
    bk = {(fdm[k[0]],) + k[1:]: a for a, k in proc_keys(bf).items() if k[0] in fdm}
    akeys = proc_keys(af)
    out = {a: bk[k] for a, k in akeys.items() if k in bk and bk[k] in bfun}
    aby, bby = collections.defaultdict(list), collections.defaultdict(list)
    for n, a, s in functions(a_elf):
        aby[n].append(a)
    for n, a, s in functions(b_elf):
        bby[n].append(a)
    for n, al in aby.items():
        if len(al) == len(bby.get(n, [])):
            for i, a in enumerate(al):
                if a not in akeys and bby[n][i] not in out.values():
                    out[a] = bby[n][i]
    return out


# ---------------------------------------------------------------- bindings

def s16(x):
    x &= 0xffff
    return x - 0x10000 if x & 0x8000 else x


def patch(word, typ, T, P, gp):
    """The word a relocation of `typ` writes for target T = S + A at place P (None: cannot)."""
    if typ == 2:
        return T & M
    if typ == 4:
        return (word & 0xfc000000) | ((T >> 2) & 0x03ffffff)
    if typ == 5:
        return (word & 0xffff0000) | (((T + 0x8000) >> 16) & 0xffff)
    if typ == 6:
        return (word & 0xffff0000) | (T & 0xffff)
    if typ in (7, 8):
        V = T - gp
        return (word & 0xffff0000) | (V & 0xffff) if -0x8000 <= V <= 0x7fff else None
    return None


def candidates(row, w, P, gp):
    """Region targets T allowed by one site: a set, or (residue, window) for HI16/LO16."""
    typ = row['typ']
    if typ == 2:
        return {w}
    if typ == 4:
        return {(((w & 0x03ffffff) << 2) | ((P + 4) & 0xf0000000)) & M}
    if typ in (7, 8):
        return {(gp + s16(w)) & M}
    if typ == 6:
        return ('lo', w & 0xffff)
    if typ == 5:
        return ('hi', ((w & 0xffff) << 16) - 0x8000)
    return None


def solve(sites, gp):
    """Common delta (region target - Japanese target) of all sites, or None."""
    exact, lows, his = set(), set(), []
    for row, w, P in sites:
        c = candidates(row, w, P, gp)
        if c is None:
            return None
        if isinstance(c, set):
            exact |= {(t - row['T']) & M for t in c}
        elif c[0] == 'lo':
            lows.add((c[1] - row['T']) & 0xffff)
        else:
            his.append((c[1] - row['T']) & M)
    cands = set(exact)
    if not cands:
        if not (lows and his):
            return None
        for low in lows:
            for h in his:
                cands.add((h + ((low - h) & 0xffff)) & M)
    good = [d for d in cands if all(patch(row['word'], row['typ'], (row['T'] + d) & M, P, gp) == w for row, w, P in sites)]
    return good[0] if len(good) == 1 else None


def same_instruction(typ, word, rw):
    """True when the region word rw is our HI16/LO16/GPREL16/LITERAL instruction but for its 16-bit immediate."""
    return typ in (5, 6, 7, 8) and rw is not None and not (word ^ rw) & 0xffff0000


def instruction_delta(sites, gp):
    """(delta, None) for instruction-rule sites, where None marks a site whose region instruction is not ours;
    (None, reason) when any site differs or the region immediates give no single delta."""
    if None in sites:
        return None, 'region instruction differs at %d of %d sites' % (sites.count(None), len(sites))
    d = solve(sites, gp)
    return (d, None) if d is not None else (None, 'region immediates disagree (%d sites)' % len(sites))


def base_name(n):
    m = re.fullmatch(r'(.+)\.[0-9]+', n or '')
    return m.group(1) if m else n


class Region:
    """Japanese and region executables, loaded once."""

    def __init__(self, region):
        self.region = region
        self.jp = Elf(JP_ELF)
        self.re = Elf(region_elf(region))
        self.jsyms = all_symbols(self.jp)
        self.rsyms = all_symbols(self.re)
        self.rgp = next(s['value'] for s in self.rsyms if s['name'] == '_gp')
        self.jgp = next(s['value'] for s in self.jsyms if s['name'] == '_gp')

    def section(self, elf, name):
        i = [k for k in range(len(elf.sections)) if section_name(elf, k) == name]
        return i[0] if len(i) == 1 else None

    def by_name(self, name, address_hint=None):
        """Region address of a named Japanese object: exact name, else the unique one of its base name."""
        vals = {s['value'] for s in self.rsyms if s['name'] == name and s['section'] and s['section'] < 0xff00}
        if len(vals) == 1:
            return vals.pop(), name
        b = base_name(name)
        if b != name:
            hits = {(s['value'], s['name']) for s in self.rsyms if base_name(s['name']) == b and s['section'] and s['section'] < 0xff00}
            if len(hits) == 1:
                v, n = hits.pop()
                return v, n
        return None, None

    def name_at(self, address, like=None):
        names = sorted({s['name'] for s in self.rsyms if s['value'] == address and s['name'] and s['section']})
        if like:
            same = [n for n in names if base_name(n) == base_name(like)]
            if same:
                return same[0]
        return names[0] if len(names) == 1 else None

    def by_bytes(self, jp_abs, size, mask_offsets, section):
        """Unique region address of the Japanese bytes [jp_abs, +size) in `section`, relocated words masked."""
        ji, ri = self.section(self.jp, section), self.section(self.re, section)
        if ji is None or ri is None or self.jp.sections[ji][1] == 8:
            return None
        js, rs = self.jp.sections[ji], self.re.sections[ri]
        o = jp_abs - js[3]
        if not 0 <= o or o + size > js[5] or size < 8:
            return None
        want = bytearray(self.jp.section_bytes(ji)[o:o + size])
        mask = bytearray(b'\xff' * size)
        for m in mask_offsets:
            if 0 <= m < size:
                mask[m:m + 4] = b'\0\0\0\0'
        data = self.re.section_bytes(ri)
        fixed = [(i, want[i]) for i in range(size) if mask[i]]
        if len(fixed) < 8:
            return None
        hits = []
        align = 4 if jp_abs % 4 == 0 else 1
        start = 0
        key = bytes(want[:4]) if all(mask[:4]) else None
        while True:
            if key is not None:
                k = data.find(key, start)
                if k < 0:
                    break
                start = k + 1
            else:
                k = start
                start += align
                if k + size > len(data):
                    break
            if k % align or k + size > len(data):
                continue
            if all(data[k + i] == v for i, v in fixed):
                hits.append(k)
                if len(hits) > 1:
                    return None
        return rs[3] + hits[0] if len(hits) == 1 else None

    # ---------------------------------------------------------------- derivation
    def derive_bindings(self, obj_path, funcs, bindings):
        """Region bindings for one unit: funcs = [(object symbol, jp address, region address)].

        Returns (bindings, notes); notes list what was derived how and what was left out."""
        obj = Elf(Path(obj_path))
        bindings = bindings or {}
        sites = collections.defaultdict(list)
        isites = collections.defaultdict(list)
        notes = []
        for name, ja, ra in funcs:
            try:
                target = self.jp.symbol(name, ja)
                cand = obj.symbol(name)
                rtarget = self.re.symbol(name, ra)
                _, details = relocate_function(self.jp, obj, target, cand, name, bindings)
            except Exception as e:  # a function that does not relocate in Japan gives no sites
                notes.append('%s: no Japanese relocation (%s)' % (name, str(e)[:80]))
                continue
            same = rtarget['size'] == target['size']
            for d in details:
                src = d['binding'] or ''
                if not (src.startswith('explicit_') or src.startswith('section_range:')):
                    continue
                off = int(d['offset'], 16)
                typ = TYPES.get(d['type'])
                word = struct.unpack_from('<I', cand['data'], off)[0]
                T = (int(d['symbol_address'], 16) + d['addend']) & M
                # instruction rule (below): the region instruction at the same offset must be ours but for the
                # 16-bit immediate (same opcode and registers); None marks a site that is not
                rw = struct.unpack_from('<I', rtarget['data'], off)[0] if off + 4 <= rtarget['size'] else None
                isites[src].append((dict(typ=typ, T=T, word=word), rw, rtarget['value'] + off)
                                   if same_instruction(typ, word, rw) else None)
                if not same:
                    continue  # changed layout: its words say nothing about the bases under the strict rule
                # only sites where the Japanese relocation reproduces the Japanese word
                jw = struct.unpack_from('<I', target['data'], off)[0]
                if patch(word, typ, T, target['value'] + off, self.jgp) != jw:
                    continue
                rw = struct.unpack_from('<I', rtarget['data'], off)[0]
                sites[src].append((dict(typ=typ, T=T, word=word), rw, rtarget['value'] + off))
        deltas = {}
        for src, ss in sites.items():
            d = solve(ss, self.rgp)
            if d is None:
                notes.append('%s: sites disagree (%d)' % (src, len(ss)))
            else:
                deltas[src] = d
        # Instruction rule, used only for a binding that the strict sites, bytes and names all miss (its data moved
        # or changed, e.g. a translated string): every site of the source in every function, whatever its size,
        # must be a HI16/LO16/GPREL16/LITERAL instruction that the region has at the same offset with our opcode
        # and registers, and the region immediates must give one common delta. The derived range must lie in the
        # region section of the same name. Only the address comes from the region; the checker still compares
        # every instruction word and every owned data byte, so wrong data still fails.
        ideltas, ireason = {}, {}
        for src, ss in isites.items():
            d, reason = instruction_delta(ss, self.rgp)
            if d is None:
                ireason[src] = reason
            else:
                ideltas[src] = d
        def by_instructions(src, jp_abs, size, section=None):
            if src not in ideltas or jp_abs is None:
                return None
            ra = self.inside((jp_abs + ideltas[src]) & M, size, jp_abs, section)
            if ra is None:
                ireason[src] = 'derived %#x+%#x outside the region section' % ((jp_abs + ideltas[src]) & M, size)
            return ra
        def why(src):
            return ' (%s)' % ireason[src] if src in ireason else ''
        out = {}
        missing = []
        # sections: {object section: item}
        secs = {}
        for objsec, item in bindings.get('sections', {}).items():
            if isinstance(item, str) or (isinstance(item, dict) and set(item) == {'symbol'}):
                secs[objsec] = item  # by name: the region's own symbol
                continue
            jp_abs = self.explicit_jp(item)
            src = 'explicit_section:' + objsec
            if src in deltas:
                ra = (jp_abs + deltas[src]) & M
                how = 'sites'
            else:
                ra = self.fallback(jp_abs, item, obj, objsec)
                how = 'bytes/name'
                if ra is None:
                    oi = self.section(obj, objsec)
                    ra = by_instructions(src, jp_abs, obj.sections[oi][5] if oi is not None else 0,
                                         item.get('section'))
                    how = 'instructions'
            if ra is None:
                missing.append('sections ' + objsec + why(src))
                continue
            secs[objsec] = self.rewrite(item, ra)
            notes.append('sections %s: %s %#x -> %#x' % (objsec, how, jp_abs, ra))
        if secs:
            out['sections'] = secs
        syms = {}
        for n, item in bindings.get('symbols', {}).items():
            if isinstance(item, str):
                if any(s['name'] == item for s in self.rsyms):
                    syms[n] = item
                    continue
                jp_abs = self.jp_value(item)
            elif set(item) == {'symbol'}:
                if any(s['name'] == item['symbol'] for s in self.rsyms):
                    syms[n] = item
                    continue
                # a name the region does not have, such as a numbered static (abcd.444 is abcd.426 in the US)
                jp_abs = self.jp_value(item['symbol'])
            else:
                jp_abs = self.explicit_jp(item)
            src = 'explicit_symbol:' + n
            if src in deltas and jp_abs is not None:
                ra, how = (jp_abs + deltas[src]) & M, 'sites'
            else:
                like = item if isinstance(item, str) else item.get('symbol')
                ra, how = self.by_name(like)[0] if like else None, 'name'
                if ra is None:
                    ra, how = self.by_name(self.jp_name_at(jp_abs))[0] if self.jp_name_at(jp_abs) else None, 'name'
                if ra is None:
                    size = max((s['size'] for s in self.object_symbols(obj) if s['name'] == n), default=0)
                    ra, how = by_instructions(src, jp_abs, size), 'instructions'
            if ra is None:
                missing.append('symbols ' + n + why(src))
                continue
            syms[n] = self.rewrite(item if isinstance(item, dict) else {'symbol': item, 'address': 0}, ra)
            notes.append('symbols %s: %s %s -> %#x' % (n, how, '%#x' % jp_abs if jp_abs is not None else '?', ra))
        if syms:
            out['symbols'] = syms
        ranges = {}
        for objsec, items in bindings.get('section_ranges', {}).items():
            new = []
            for r in items:
                ja = int(str(r['address']), 0)
                src = 'section_range:%s+%#x@%#x' % (objsec, int(str(r['offset']), 0), ja)
                if src in deltas:
                    ra = (ja + deltas[src]) & M
                else:
                    ra = self.fallback(ja, {'address': ja}, obj, objsec, size=int(str(r['size']), 0))
                    if ra is None:
                        ra = by_instructions(src, ja, int(str(r['size']), 0))
                if ra is None:
                    missing.append('section_ranges %s+%s%s' % (objsec, r['offset'], why(src)))
                    break
                new.append(dict(offset=r['offset'], size=r['size'], address='%#x' % ra))
            else:
                ranges[objsec] = new
        if ranges:
            out['section_ranges'] = ranges
        if missing:
            notes.append('NOT DERIVED: ' + ', '.join(missing))
        return out, notes

    def object_symbols(self, obj):
        if not hasattr(obj, '_region_symbols'):
            obj._region_symbols = all_symbols(obj)
        return obj._region_symbols

    def inside(self, ra, size, jp_abs, section=None):
        """ra when [ra, ra + size) lies in the region section `section` (default: the one holding jp_abs in Japan)."""
        if section is None:
            homes = [i for i, s in enumerate(self.jp.sections) if s[2] & 2 and s[3] <= jp_abs < s[3] + s[5]]
            if len(homes) != 1:
                return None
            section = section_name(self.jp, homes[0])
        ri = self.section(self.re, section)
        if ri is None:
            return None
        s = self.re.sections[ri]
        return ra if s[2] & 2 and s[3] <= ra and ra + max(size, 1) <= s[3] + s[5] else None

    def explicit_jp(self, item):
        if 'section' in item:
            i = self.section(self.jp, item['section'])
            return self.jp.sections[i][3] + int(str(item.get('offset', 0)), 0)
        if 'address' in item:
            return int(str(item['address']), 0)
        return self.jp_value(item['symbol'])

    def jp_value(self, name):
        vals = {s['value'] for s in self.jsyms if s['name'] == name and s['section'] and s['section'] < 0xff00}
        return vals.pop() if len(vals) == 1 else None

    def jp_name_at(self, address):
        names = sorted({s['name'] for s in self.jsyms if s['value'] == address and s['name'] and s['section']})
        return names[0] if len(names) == 1 else None

    def fallback(self, jp_abs, item, obj, objsec, size=None):
        if jp_abs is None:
            return None
        if isinstance(item, dict) and item.get('symbol'):
            v, _ = self.by_name(item['symbol'])
            if v is not None:
                return v
        n = self.jp_name_at(jp_abs)
        if n:
            v, _ = self.by_name(n)
            if v is not None:
                return v
        oi = self.section(obj, objsec)
        if oi is None:
            return None
        homes = [i for i in range(len(self.jp.sections))
                 if self.jp.sections[i][2] & 2 and self.jp.sections[i][3] <= jp_abs < self.jp.sections[i][3] + self.jp.sections[i][5]]
        if len(homes) != 1:
            return None
        sec = section_name(self.jp, homes[0])
        relocated = set()
        for i, s in enumerate(obj.sections):
            if s[1] in (4, 9) and s[7] == oi:
                stride = 12 if s[1] == 4 else 8
                raw = obj.section_bytes(i)
                relocated |= {struct.unpack_from('<I', raw, p)[0] for p in range(0, len(raw), stride)}
        v = self.by_bytes(jp_abs, size or obj.sections[oi][5], relocated, sec)
        if v is not None:
            return v
        # a section of the same name and size in both executables keeps its offsets (.gcc_except_table: 0x148 bytes in
        # both); the checker still compares every word and owned byte, so a wrong guess fails rather than matches
        ri = self.section(self.re, sec)
        js = self.jp.sections[homes[0]]
        if ri is not None and self.re.sections[ri][5] == js[5]:
            return self.re.sections[ri][3] + (jp_abs - js[3])
        return None

    def rewrite(self, item, ra):
        if isinstance(item, dict) and 'section' in item:
            i = self.section(self.re, item['section'])
            return dict(section=item['section'], offset=ra - self.re.sections[i][3])
        new = {'address': '%#x' % ra}
        if isinstance(item, dict) and item.get('symbol'):
            n = self.name_at(ra, item['symbol'])
            if n:
                new['symbol'] = n
        return new


def region_only_rows(region, tu=None):
    """config/regions/<region>/functions.csv rows with no Japanese counterpart, in address order (one TU: tu)."""
    rows, _ = load_map(region)
    want = os.path.splitext(tu)[0] if tu else None
    return [r for a, r in sorted(rows.items()) if not r['jp_address']
            and (want is None or os.path.splitext(r['tu'])[0] == want)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    m = sub.add_parser('map', help='write config/regions/<region>/functions.csv')
    m.add_argument('--region', default='us')
    o = sub.add_parser('only', help='list region-only functions and their sidecar key')
    o.add_argument('--region', default='us')
    o.add_argument('--tu', help='one TU, e.g. 058_mobcon')
    a = ap.parse_args()
    if a.cmd == 'map':
        build_map(a.region)
    elif a.cmd == 'only':
        by_tu = collections.defaultdict(list)
        for r in region_only_rows(a.region, a.tu):
            print('%s\t%s\t%s\t%s' % (r['address'], r['name'], r['size'], r['tu'] or '-'))
            by_tu[r['tu']].append(r['address'])
        for t, addrs in sorted(by_tu.items()):
            print('%s: "functions": [], "functions_%s": %s' % (t or '(no TU)', a.region, json.dumps(addrs)))


if __name__ == '__main__':
    main()
