#!/usr/bin/env python3
"""Prove a translation unit's data source exact, symbol by symbol (PC port phase 1).

    python3 tools/data_check.py src/game_c/025_dispunit/_data.c [--region jp] [--out DIR] [--json REPORT]

The data source sits beside the unit's function sources with a sidecar `_data.unit.json`:
    {"tu": "025_dispunit.c", "compile": ["--small-data", "8", "--compiler-version", "..."]}
It is compiled with tools/cc.py (with -D DW2_REGION for non-JP regions), then every sized object
symbol it defines is compared with the original executable:

* the symbol is the same-named file-scope data symbol of that translation unit in
  config[/regions/<r>]/data_inventory.json (function-local statics are not data-source symbols);
* its section is the original's (.data, .sdata, .rodata, .bss, .sbss; a common symbol must be a
  common or scommon original), and its size is the original size;
* its bytes, after every R_MIPS_32 relocation in range is resolved, equal the original bytes at the
  original address. A relocation resolves to: an undefined symbol's unique original symbol of that
  name; a symbol this object defines, at its original address; or an anonymous piece of this object
  (a string literal), placed at the address the original word holds and accepted only if that
  piece's bytes, through its terminating NUL, equal the original bytes there.

MATCH for every symbol means the source reproduces those original ranges exactly; the report lists
the covered address ranges. Original symbols of the unit that the source does not define are listed
as missing. Fail-closed: any unsupported relocation or ambiguity is an error, never a match.
"""
import argparse, json, os, struct, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf  # noqa: E402
from mips_reloc import section_name, symbol_table  # noqa: E402
import data_units  # noqa: E402

DEFINES = {'jp': None, 'us': 'DW2_REGION=1', 'eu': 'DW2_REGION=2', 'fr': 'DW2_REGION=3', 'de': 'DW2_REGION=4'}
SHN_COMMON = 0xfff2


class Fail(Exception):
    pass


def load_inventory(region):
    path = data_units.region_paths(region)[1]
    if not path.exists():
        raise Fail(f'{path.relative_to(ROOT)} missing: run tools/data_units.py inventory --region {region}')
    return json.loads(path.read_text())['symbols']


def region_define(region):
    if region not in DEFINES:
        raise Fail('unknown region ' + region)
    if region != 'jp':
        cfg = json.loads((ROOT / f'config/regions/{region}/region.json').read_text())
        return cfg['define']
    return None


def compile_source(src, flags, region, out):
    obj = out / (src.stem + '.o')
    cmd = [sys.executable, str(ROOT / 'tools/cc.py'), str(src), '-o', str(obj)]
    d = region_define(region)
    if d:
        cmd += ['-D', d]
    cmd += flags
    env = dict(os.environ)
    env.setdefault('DW2_EE_TOOLCHAIN', str(ROOT / 'tools/ee-gcc'))
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=str(out), env=env)
    if r.returncode or not obj.exists():
        raise Fail('compile failed: ' + (r.stderr or r.stdout).strip()[-800:])
    return obj


def relocations(obj):
    """{section index: [(offset, type, symbol, explicit addend or None)]} for REL/RELA tables."""
    out = {}
    for i, s in enumerate(obj.sections):
        if s[1] not in (4, 9):
            continue
        stride = 12 if s[1] == 4 else 8
        syms = symbol_table(obj, s[6])
        raw = obj.section_bytes(i)
        rows = out.setdefault(s[7], [])
        for p in range(0, len(raw), stride):
            off, info = struct.unpack_from('<II', raw, p)
            add = struct.unpack_from('<i', raw, p + 8)[0] if stride == 12 else None
            rows.append((off, info & 255, syms[info >> 8], add))
    return out


def check(src, region, out, sidecar=None):
    src = Path(src).resolve()
    sidecar = Path(sidecar) if sidecar else src.with_name(src.stem + '.unit.json')
    meta = json.loads(sidecar.read_text())
    tu = meta['tu']
    img = data_units.Image(data_units.region_paths(region)[0])
    inv = load_inventory(region)
    # File-scope data, plus function statics that a data source may define (data_units.defined_here).
    mine = [r for r in inv if r['tu'] == tu and not r.get('compiler_generated') and r['section'] in data_units.SECTIONS]
    # Unnamed unreferenced pieces the data source defines under a synthetic name (sidecar "anonymous").
    for x in meta.get('anonymous' if region == 'jp' else 'anonymous_' + region, []):
        mine.append(dict(name=x['symbol'], address=x['address'], size=x['size'], section=x['section'],
                         cls='rdata' if x['section'] == '.rodata' else x['section'].lstrip('.'), bind='global',
                         function_static=False, size_from='sidecar', tu=tu))
    by_name = {}
    for r in mine:
        if r['name'] in by_name and by_name[r['name']]['address'] != r['address']:
            raise Fail(f'{tu}: two original symbols named {r["name"]}')
        by_name[r['name']] = r
    orig_unique = {}
    for s in img.symtab:
        if s['type'] in (0, 1, 2) and s['value']:
            orig_unique.setdefault(s['name'], set()).add(s['value'])
    obj_path = compile_source(src, meta.get('compile', []), region, out)
    obj = Elf(obj_path)
    symtab_index = next(i for i, s in enumerate(obj.sections) if s[1] == 2)
    syms = symbol_table(obj, symtab_index)
    relocs = relocations(obj)
    # Static zero data (`.lcomm`) carries no size: it extends to the next symbol or the section end.
    for s in syms:
        if s['size'] == 0 and s['type'] in (0, 1) and s['name'] and 0 < s['section'] < len(obj.sections) \
                and obj.sections[s['section']][1] == 8:
            ends = [t['value'] for t in syms if t['section'] == s['section'] and t['value'] > s['value']]
            s['size'] = min(ends) - s['value'] if ends else obj.sections[s['section']][5] - s['value']
            s['type'] = 1
            s['size_from'] = 'next symbol'
    defined = [s for s in syms if s['type'] == 1 and s['size'] and (s['section'] == SHN_COMMON or 0 < s['section'] < len(obj.sections))]
    placed = {}   # (section index, offset) ranges of named object symbols -> original address
    results, covered, problems = [], [], []
    for s in defined:
        o = by_name.get(s['name'])
        if o is None:
            problems.append(f'{s["name"]}: not a file-scope data symbol of {tu}')
            continue
        placed[s['name']] = int(o['address'], 16)
    def resolve(sym, addend, sec_index, at):
        """Original value of a relocated word, plus any anonymous piece proven on the way."""
        if sym['section'] == 0:
            vals = orig_unique.get(sym['name'], set())
            if len(vals) != 1:
                raise Fail(f'{at}: undefined {sym["name"]!r} has {len(vals)} original definitions')
            return next(iter(vals)) + addend, None
        if sym['type'] == 1 and sym['name'] in placed:
            return placed[sym['name']] + addend, None
        if sym['type'] in (0, 3) and 0 < sym['section'] < len(obj.sections):
            t = sym['value'] + addend
            for d in defined:
                if d['section'] == sym['section'] and d['value'] <= t < d['value'] + d['size'] and d['name'] in placed:
                    return placed[d['name']] + t - d['value'], None
            return None, (sym['section'], t)
        raise Fail(f'{at}: unsupported relocation symbol {sym["name"]!r}')
    for s in defined:
        if s['name'] not in placed:
            continue
        o = by_name[s['name']]
        addr = placed[s['name']]
        if s['section'] == SHN_COMMON:
            sec, ok_sec = 'COMMON', o['cls'] in ('common', 'scommon')
        else:
            sec = section_name(obj, s['section'])
            ok_sec = sec == o['section']
        entry = dict(symbol=s['name'], address=hex(addr), size=s['size'], section=sec, original_section=o['section'])
        nobits = sec == 'COMMON' or obj.sections[s['section']][1] == 8
        if nobits and ok_sec and s['size'] != o['size'] and (s.get('size_from') or o['size_from'] == 'gap'):
            # Zero data whose size one side only knows up to the next symbol (padding included): the
            # extent that both agree on is proven; the rest of the gap stays unclaimed.
            entry['size'] = min(s['size'], o['size'])
            entry['size_note'] = f'object {s["size"]} B, original {o["size"]} B ({o["size_from"]})'
            s = dict(s, size=entry['size'])
        if not ok_sec or s['size'] != o['size'] and not entry.get('size_note'):
            entry.update(status='MISMATCH', reason='section or size differs', original_size=o['size'])
            results.append(entry)
            continue
        if sec == 'COMMON' or obj.sections[s['section']][1] == 8:
            data = bytearray(s['size'])
            if any(r for r in relocs.get(s['section'], []) if s['value'] <= r[0] < s['value'] + s['size']):
                raise Fail(f'{s["name"]}: relocation in NOBITS data')
        else:
            data = bytearray(obj.section_bytes(s['section'])[s['value']:s['value'] + s['size']])
        anon = []
        words = []
        for off, kind, rsym, add in relocs.get(s['section'], []) if sec != 'COMMON' else []:
            if not s['value'] <= off < s['value'] + s['size']:
                continue
            if kind != 2 or off % 4 or off + 4 > s['value'] + s['size']:
                raise Fail(f'{s["name"]}+{off - s["value"]:#x}: unsupported relocation type {kind}')
            local = off - s['value']
            if add is None:
                add = struct.unpack_from('<i', data, local)[0]
            elif struct.unpack_from('<I', data, local)[0]:
                raise Fail(f'{s["name"]}: RELA field not zero')
            value, piece = resolve(rsym, add, s['section'], f'{s["name"]}+{local:#x}')
            if piece is not None:
                value = struct.unpack_from('<I', img.read(addr + local, 4), 0)[0]   # the claim: the original word
                psec, poff = piece
                pbytes = obj.section_bytes(psec)
                end = pbytes.find(b'\0', poff)
                if end < 0:
                    raise Fail(f'{s["name"]}+{local:#x}: anonymous piece has no terminating NUL')
                want = bytes(pbytes[poff:end + 1])
                have = img.read(value, len(want)) if img.section_of(value) else None
                if have != want:
                    entry.update(status='MISMATCH', reason=f'anonymous piece at +{local:#x} differs from original {value:#x}')
                    break
                anon.append(dict(address=hex(value), size=len(want), section=section_name(obj, psec),
                                 object_section_index=psec, object_offset=poff))
            struct.pack_into('<I', data, local, value & 0xffffffff)
            words.append([local, value & 0xffffffff])
        if 'status' in entry:
            results.append(entry)
            continue
        want = img.read(addr, s['size'])
        if bytes(data) == want:
            entry['status'] = 'MATCH'
            # Source of the proven bytes, for the data link stage (tools/link_build.py --data).
            entry.update(object_section_index=None if nobits else s['section'], object_offset=s['value'],
                         nobits=nobits, resolved_words=words)
            covered.append((addr, s['size'], o['section']))
            covered += [(int(p['address'], 16), p['size'], p['section']) for p in anon]
            if anon:
                entry['anonymous'] = anon
        else:
            i = next(k for k in range(len(want)) if data[k] != want[k])
            entry.update(status='MISMATCH', first_difference=hex(i))
        results.append(entry)
    missing = [dict(symbol=r['name'], address=r['address'], size=r['size'], section=r['section'])
               for r in mine if r['name'] not in placed and (not r['function_static'] or r.get('orphan_static'))]
    ok = not problems and all(r['status'] == 'MATCH' for r in results)
    report = dict(source=str(src.relative_to(ROOT)).replace('\\', '/'), tu=tu, region=region, object=str(obj_path),
                  status='MATCH' if ok else 'MISMATCH', symbols=results, problems=problems, missing=missing,
                  covered=[dict(address=hex(a), size=n, section=sec) for a, n, sec in sorted(set(covered))])
    return report


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('source')
    ap.add_argument('--region', default='jp')
    ap.add_argument('--sidecar')
    ap.add_argument('--out')
    ap.add_argument('--json')
    a = ap.parse_args()
    out = Path(a.out) if a.out else Path(tempfile.mkdtemp(prefix='data_check_'))
    out.mkdir(parents=True, exist_ok=True)
    try:
        report = check(a.source, a.region, out.resolve(), a.sidecar)
    except Fail as e:
        print('INVALID:', e)
        sys.exit(2)
    if a.json:
        Path(a.json).write_text(json.dumps(report, indent=1) + '\n', newline='\n')
    n = sum(1 for r in report['symbols'] if r['status'] == 'MATCH')
    b = sum(c['size'] for c in report['covered'])
    print(f"{report['status']} {report['tu']} ({a.region}): {n}/{len(report['symbols'])} symbols exact, "
          f"{b} bytes covered, {len(report['missing'])} original symbols not defined")
    for r in report['symbols']:
        if r['status'] != 'MATCH':
            print('  MISMATCH', r['symbol'], r.get('reason', ''), r.get('first_difference', ''))
    for p in report['problems']:
        print('  PROBLEM', p)
    sys.exit(0 if report['status'] == 'MATCH' else 1)


if __name__ == '__main__':
    main()
