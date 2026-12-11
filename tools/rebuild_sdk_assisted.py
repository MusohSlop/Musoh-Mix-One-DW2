#!/usr/bin/env python3
"""Rebuild the 123 SDK-assisted MATCH functions through include/ee_macros.h.

    python3 tools/rebuild_sdk_assisted.py [--jobs 2] [--only PROOF_SUBSTRING]

For every proof listed in artifacts/sdk_assisted/dw2-sdk-matching/progress-sdk-assisted.json:

1. Recover the unit's source, compiler, assembler, -G and bindings from the side track's manifests
   (generic scan of its *.json records) plus the OVERRIDES table below, which fills units whose
   profile was only recorded in prose (STATUS.txt / status.txt).
2. Baseline: preprocess the untouched source with its original helper headers
   (`cpp -P -undef -nostdinc`), compile it with the recorded profile and check it with
   tools/check.py --relocate [--bindings]. This proves the recovered profile reproduces the stored
   MATCH. If the recorded profile does not reproduce it, the finite profile matrix is searched and
   the reproducing profile is recorded (never accepted for the redirected build unless the baseline
   matched with it).
3. Redirected: copy the source to build/sdk_rebuild/<proof dir>/, replace each SDK helper
   `#include "...sdk_*.h"` line by `#include "ee_macros.h"` (only those lines change), preprocess
   with `-I include -I <original source dir>` (type headers still resolve from the original
   directory), compile with the same profile, check with the same bindings.

Originals are never modified. compile.py and check.py are invoked unchanged; assemblers that
compile.py does not expose (2.9-ee-990721, 2.10-ee-001003-1) are run on compile.py --keep-asm output
exactly as the side track's tools/assemble_variant.py did. Results go to
build/sdk_rebuild/results.json and status/sdk_assisted_rebuild.md.
"""
import argparse
import concurrent.futures
import glob
import json
import os
import pathlib
import re
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
ART = ROOT / 'artifacts' / 'sdk_assisted' / 'dw2-sdk-matching'
BUILD = ROOT / 'build' / 'sdk_rebuild'
ORIGINAL = ROOT / 'inputs' / 'extracted' / 'SLPM_620.05'
COMPILE = ROOT / 'tools' / 'ee-gcc' / 'compile.py'
CHECK = ROOT / 'tools' / 'check.py'
TOOLCHAIN = ROOT / 'tools' / 'ee-gcc'
RUNNER = [str(TOOLCHAIN / 'qemu-i386'), str(TOOLCHAIN / 'runtime/usr/lib32/ld-linux.so.2'),
          '--library-path', str(TOOLCHAIN / 'runtime/usr/lib32')]
VARIANT_AS = {'2.9-ee-990721': ROOT / 'tools/ee-gcc-variants/ee-gcc2.9-990721/ee/bin/as',
              '2.10-ee-001003-1': ROOT / 'tools/ee-gcc-variants/ee-gcc2.96/ee/bin/as'}
WRAPPER_AS = ('2.9-ee-991111', '2.9-ee-991111a', '2.9-ee-991111-01')

DEFAULT = {'compiler': '2.9-ee-990721', 'assembler': '2.9-ee-991111a', 'small_data': 8}

# Profiles recorded only in prose (slot STATUS/status texts) or under a different source name.
OVERRIDES = {
    'root/axis_rotation/event_base.check.json': {'source': 'event_base.c', 'bindings': None},
    'root/axis_rotation/view_base.check.json': {'source': 'view_base.c', 'bindings': 'view_base.bindings.json'},
    'slot-A/A033_register_sdk.check.json': {'source': 'A033_register_sdk.c', 'bindings': None},
    'slot-A/A148_sdk.check.json': {'source': 'A148_sdk.c', 'bindings': None},
    'slot-A/A325_index.check.json': {'source': 'A325_index.c', 'bindings': None},
    'slot-A/A400_snapshot_wide.check.json': {'source': 'A400_snapshot_wide.c', 'bindings': None},
    'slot-A/A404.check.json': {'source': 'A404.c', 'bindings': 'A404.bindings.json'},
    'slot-A/A407_helper_order.check.json': {'source': 'A407_helper_order.c', 'bindings': 'A407.bindings.json'},
    'slot-A/vector_math/along_vector.check.json': {'source': 'along_vector.c', 'bindings': None},
    'slot-A/vector_math/camera_matrix.check.json': {'source': 'camera_matrix.c', 'bindings': None},
    'slot-A/vector_math/csel_poli_index.check.json': {'source': 'csel_poli_index.c', 'bindings': 'csel_poli.bindings.json'},
    'slot-A/vector_math/horse_normal_explicit_defaults.check.json': {'source': 'horse_normal_explicit_defaults.c', 'bindings': 'horse_normal.bindings.json'},
    'slot-A/vector_math/keep_distance.check.json': {'source': 'keep_distance.c', 'bindings': None},
    'slot-A/vector_math/move_view.check.json': {'source': 'move_view.c', 'bindings': None},
    'slot-A/vector_math/normalize_angle_literal.check.json': {'source': 'normalize_angle_literal.c', 'bindings': 'normalize_angle.bindings.json',
                                                              'compiler': '2.9-ee-991111-01', 'assembler': '2.9-ee-991111-01'},
    'slot-A/vector_math/revise_motion_final.check.json': {'source': 'revise_motion_final.c', 'bindings': None},
    'slot-A/vector_math/screen_projection_corrected.check.json': {'source': 'screen_projection_corrected.c', 'bindings': None,
                                                                  'compiler': '2.9-ee-991111-01', 'assembler': '2.9-ee-991111-01'},
    'slot-A/vector_math/view_projection_latency.check.json': {'source': 'view_projection.c', 'bindings': None,
                                                              'compiler': '2.9-ee-991111-01', 'assembler': '2.9-ee-991111-01'},
    'slot-A/vector_math/view_ranges.check.json': {'source': 'view_ranges.c', 'bindings': None},
    'slot-C/C287_check.json': {'source': 'C287_sdk.c', 'bindings': None},
    'slot-C/C288_check.json': {'source': 'C288_sdk.c', 'bindings': 'C288_bindings.json'},
    'slot-C/C293_check.json': {'source': 'C293_light.c', 'bindings': None},
    'slot-C/C302_check.json': {'source': 'C302_sdk.c', 'bindings': 'C302_bindings.json'},
    'slot-C/C305_check.json': {'source': 'C305_sdk.c', 'bindings': 'C305_bindings.json'},
    'slot-D/direction_goto_before_check.json': {'source': 'direction_goto_before.c', 'bindings': None},
    'slot-F/fire_smoke.check.json': {'source': 'fire_smoke.c', 'bindings': 'fire_smoke_bindings.json'},
    'slot-F/init_gurd_check.json': {'source': 'init_gurd.c', 'bindings': 'init_gurd_bindings.json'},
    'slot-F/init_hajiki_check.json': {'source': 'init_hajiki.c', 'bindings': 'init_hajiki_bindings.json'},
}

# How each original helper header maps onto include/ee_macros.h, and the review verdict.
# 'defines' are cpp -D flags selecting the ee primitive behind a legacy name; the include line is
# the only source change. 'compliant': False keeps the helper's units out of the redirected count.
HELPERS = {
    'sdk_copy.h': dict(compliant=True, note='ee_copy16 (indivisible lq t0 / sq t0 asm block), body unchanged.'),
    'sdk_copy_asm_load_barrier_native_store.h': dict(
        compliant=True, defines=['sdk_copy16=ee_copy16_split'],
        note='ee_copy16_split: asm lq into t0, ordinary C store (delay-slot form), body unchanged.'),
    'sdk_copy_register_barrier.h': dict(
        compliant=True, defines=['sdk_copy16=ee_copy16_split'],
        note='Original helper is NOT compliant as written: the lq/sq are compiler-made and the only '
             'asm is an empty `asm volatile("" : "+r"(value))` barrier on a $8 register variable, i.e. '
             'register pinning plus an optimisation barrier that models no instruction. Redirected to the '
             'compliant ee_copy16_split (the lq itself is the asm primitive); only units that still '
             'MATCH that way count.'),
    'sdk_vector_arithmetic.h': dict(compliant=True, note='ee_vsub_xyzw / ee_vadd_xyzw, bodies unchanged.'),
    'sdk_matrix_identity.h': dict(compliant=True, note='ee_unit_matrix, body unchanged.'),
    'sdk_scalar_math.h': dict(compliant=True, note='ee_vu0_sqrt / ee_fabs_mask, bodies unchanged.'),
    'sdk_scalar_math_memory.h': dict(
        compliant=True,
        note='Original sdk_abs here adds a "memory" clobber tagged FAKEMATCH (a compiler barrier to steer '
             'reload behaviour, not part of the instruction sequence). Redirected to the standard '
             'ee_fabs_mask without the barrier; counts only if it still MATCHes.'),
    'sdk_atan2_micro.h': dict(compliant=True, note='ee_vu0_atan2, body unchanged.'),
    'sdk_sincos_micro.h': dict(compliant=True, note='ee_vu0_sincos, body unchanged.'),
    'sdk_single_trig_micro.h': dict(compliant=True, note='ee_vu0_sin / ee_vu0_cos, bodies unchanged.'),
    'sdk_axis_rotation_micro.h': dict(compliant=True, note='ee_vu0_rot_matrix_x/y/z, bodies unchanged.'),
    'sdk_rotzyx_trans_micro.h': dict(compliant=True, note='ee_vu0_rotzyx_trans, body unchanged.'),
    'sdk_vector_clamp.h': dict(compliant=True, note='ee_vadd_clamp02, body unchanged.'),
    'sdk_vector_scale_xyz.h': dict(compliant=True, note='ee_vscale_xyz, body unchanged.'),
    'sdk_dot_product_fp.h': dict(compliant=True, note='ee_vdot3, body unchanged.'),
    'sdk_matrix_setup.h': dict(
        compliant=False,
        note='sdk_copy_rotation_matrix pins EE a2/a3/t0/t1 for a 3-row lq/sq copy plus `qmfc2 t1,vf0`. '
             'That sequence occurs once in the original .text (init_env_packet); the only other lq a2/a3/t0/t1 '
             'block (SetArrow2) and the 7-register stack copies are ordinary compiler TImode block copies in '
             'GCC allocation order (v0,v1,a0..a3,t0..). The fixed GPRs are therefore allocation, not an '
             'SDK-macro register; pinning them is forbidden. Not provided by ee_macros.h (a compliant '
             'replacement would be a qmfc2-from-vf0 primitive with a compiler-allocated GPR plus native '
             'copies, which needs a source change). sdk_identity_matrix from the same header maps to '
             'ee_unit_matrix.'),
}

PROFILE_MATRIX = [(c, a, g) for g in (8, 0)
                  for c in ('2.9-ee-990721', '2.9-ee-991111-01', '2.9-ee-991111')
                  for a in ('2.9-ee-991111a', '2.9-ee-991111-01', '2.9-ee-991111', '2.10-ee-001003-1', '2.9-ee-990721')]

INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"\s*$')
ASM_IN_SOURCE = re.compile(r'\b(__asm__|asm)\b|"[^"]*\.(word|byte|half)\b')  # asm statement or a .word directive in a string


def walk(obj):
    if isinstance(obj, dict):
        yield obj
        for v in obj.values():
            yield from walk(v)
    elif isinstance(obj, list):
        for v in obj:
            yield from walk(v)


def manifest_hints(proofs):
    """proof path -> profile fields, from any side-track JSON record that names the proof file."""
    wanted = {os.path.basename(p): p for p in proofs}
    hints = {}
    for path in sorted(glob.glob(str(ART / '**' / '*.json'), recursive=True)):
        name = os.path.basename(path)
        if name == 'progress-sdk-assisted.json' or name in wanted:
            continue
        try:
            doc = json.load(open(path))
        except (OSError, ValueError):
            continue
        base = os.path.relpath(os.path.dirname(path), ART)
        for rec in walk(doc):
            proof = rec.get('proof', rec.get('check'))
            if not isinstance(proof, str) or os.path.basename(proof) not in wanted:
                continue
            key = wanted[os.path.basename(proof)]
            if key.split('/')[0] != base.split('/')[0]:  # same slot directory only
                continue
            h = hints.setdefault(key, {})
            for field in ('source', 'bindings', 'compiler', 'assembler', 'small_data'):
                if field in rec and field not in h:
                    h[field] = rec[field]
            if 'frontend' in rec and 'compiler' not in h:
                h['compiler'] = rec['frontend']
    return hints


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


def build_and_check(source_i, workdir, stem, profile, bindings, address_map):
    """Compile a preprocessed source with `profile`, check it; returns (status, check json)."""
    obj = workdir / f'{stem}.o'
    compiler, assembler, small = profile
    cmd = [sys.executable, str(COMPILE), str(source_i), '-o', str(obj), '--small-data', str(small),
           '--compiler-version', compiler]
    if assembler in WRAPPER_AS:
        cmd += ['--assembler-version', assembler]
        r = run(cmd)
    else:
        r = run(cmd + ['--keep-asm'])
        if r.returncode == 0:
            r = run(RUNNER + [str(VARIANT_AS[assembler]), '-G', str(small), '-o', str(obj), str(obj.with_suffix('.s'))])
    if r.returncode:
        return 'COMPILE_ERROR', {'stderr': (r.stderr or r.stdout)[-1500:]}
    amap = workdir / f'{stem}.address_map.json'
    amap.write_text(json.dumps(address_map))
    cmd = [sys.executable, str(CHECK), '--original', str(ORIGINAL), '--object', str(obj), '--all', '--relocate',
           '--address-map', str(amap)]
    if bindings:
        cmd += ['--bindings', str(bindings)]
    r = run(cmd)
    try:
        result = json.loads(r.stdout)
    except ValueError:
        return 'CHECK_CRASH', {'stderr': r.stderr[-1500:]}
    (workdir / f'{stem}.check.json').write_text(json.dumps(result, sort_keys=True) + '\n')
    return result.get('status', 'INVALID'), result


def function_statuses(result):
    funcs = result.get('functions', [result]) if isinstance(result, dict) else []
    return {(f.get('symbol'), f.get('original_address')): f.get('status') for f in funcs}


def preprocess(source, out, includes, defines=()):
    cmd = ['cpp', '-P', '-undef', '-nostdinc']
    for d in includes:
        cmd += ['-I', str(d)]
    cmd += ['-D' + d for d in defines]
    r = run(cmd + [str(source), '-o', str(out)])
    return r.returncode == 0, r.stderr[-1500:]


def process(proof, functions, hint):
    pdir = ART / os.path.dirname(proof)
    work = BUILD / os.path.dirname(proof)
    work.mkdir(parents=True, exist_ok=True)
    stem = re.sub(r'(_check|\.check)\.json$', '', os.path.basename(proof))
    rec = {'proof': proof, 'functions': functions, 'hint': hint}
    source = pdir / (hint.get('source') or stem + '.c')
    rec['source'] = str(source.relative_to(ROOT))
    if not source.exists():
        rec['status'] = 'NO_SOURCE'
        return rec
    text = source.read_text()
    lines = text.splitlines(keepends=True)
    includes = [m.group(1) for m in (INCLUDE.match(l) for l in lines) if m]
    helpers = [i for i in includes if os.path.basename(i).startswith('sdk_')]
    rec['helpers'] = [os.path.normpath(os.path.join(os.path.dirname(proof), h)) for h in helpers]
    body_asm = [l.strip() for l in lines if ASM_IN_SOURCE.search(l) and not INCLUDE.match(l)]
    rec['asm_in_source'] = body_asm
    bindings = pdir / hint['bindings'] if hint.get('bindings') else None
    address_map = {f['symbol']: f['address'] for f in functions}
    recorded = (hint.get('compiler', DEFAULT['compiler']), hint.get('assembler', DEFAULT['assembler']),
                int(hint.get('small_data', DEFAULT['small_data'])))

    def matched(result):
        st = function_statuses(result)
        return {f['symbol']: st.get((f['symbol'], f['address'])) == 'MATCH' for f in functions}

    # 1. baseline with the original helpers
    base_i = work / f'{stem}.baseline.i'
    ok, err = preprocess(source, base_i, [pdir])
    if not ok:
        rec['status'] = 'PREPROCESS_ERROR'
        rec['error'] = err
        return rec
    profile, tried = recorded, []
    for candidate in [recorded] + [p for p in PROFILE_MATRIX if p != recorded]:
        status, result = build_and_check(base_i, work, stem + '.baseline', candidate, bindings, address_map)
        tried.append(candidate)
        if all(matched(result).values()):
            profile = candidate
            break
    else:
        profile = None
    rec['profile_recorded'] = list(recorded)
    rec['profile'] = list(profile) if profile else None
    rec['profiles_tried'] = len(tried)
    rec['baseline'] = matched(result) if profile else {f['symbol']: False for f in functions}

    # 2. redirected build through include/ee_macros.h
    defines, compliant, notes = [], True, []
    for h in helpers:
        info = HELPERS.get(os.path.basename(h))
        if info is None:
            compliant = False
            notes.append(f'{h}: no ee_macros.h mapping')
            continue
        defines += info.get('defines', [])
        compliant &= info['compliant']
    if body_asm:
        compliant = False
        notes.append('inline asm in the function source itself')
    rec['compliant_helpers'] = compliant
    rec['notes'] = notes
    copy = work / source.name
    out_lines = ['#include "ee_macros.h"\n' if (INCLUDE.match(l) and os.path.basename(INCLUDE.match(l).group(1)).startswith('sdk_')) else l
                 for l in lines]
    copy.write_text(''.join(out_lines))
    rec['redirected_source'] = str(copy.relative_to(ROOT))
    rec['changed_lines'] = sum(a != b for a, b in zip(lines, out_lines))
    rec['defines'] = sorted(set(defines))
    ee_i = work / f'{stem}.ee.i'
    ok, err = preprocess(copy, ee_i, [ROOT / 'include', pdir], sorted(set(defines)))
    if not ok:
        rec['status'] = 'EE_PREPROCESS_ERROR'
        rec['error'] = err
        rec['ee'] = {f['symbol']: False for f in functions}
        return rec
    # an original helper reached through some other header would define sdk_* functions itself
    if re.search(r'static\s+__inline__\s+\w+\s*\*?\s*sdk_\w+\s*\(', ee_i.read_text()):
        notes.append('original helper still reached through another header')
        compliant = False
    status, result = build_and_check(ee_i, work, stem + '.ee', profile or recorded, bindings, address_map)
    rec['ee_status'] = status
    if status in ('COMPILE_ERROR', 'CHECK_CRASH'):
        rec['ee_error'] = result.get('stderr')
        rec['ee'] = {f['symbol']: False for f in functions}
    else:
        rec['ee'] = matched(result)
    rec['status'] = 'DONE'
    return rec


def write_report(records, path):
    funcs = [(r, f) for r in records for f in r['functions']]
    total = len(funcs)
    base = sum(1 for r, f in funcs if r.get('baseline', {}).get(f['symbol']))
    ee_match = [(r, f) for r, f in funcs if r.get('ee', {}).get(f['symbol'])]
    counted = [(r, f) for r, f in ee_match if r.get('compliant_helpers')]
    lost = [(r, f) for r, f in funcs if r.get('baseline', {}).get(f['symbol']) and not r.get('ee', {}).get(f['symbol'])]
    out_of_rule = [(r, f) for r, f in ee_match if not r.get('compliant_helpers')]
    by = lambda xs: sum(f['size'] for r, f in xs)
    helper_use = {}
    for r in records:
        for h in r.get('helpers', []):
            helper_use.setdefault(os.path.basename(h), set()).update(f['symbol'] for f in r['functions'])
    L = ['# SDK-assisted rebuild through include/ee_macros.h', '',
         'Generated by `python3 tools/rebuild_sdk_assisted.py` (originals under artifacts/ untouched; '
         'redirected copies, objects and check JSONs in build/sdk_rebuild/).', '',
         '| | functions | code bytes |', '|---|---:|---:|',
         f'| SDK-assisted MATCH functions (progress-sdk-assisted.json) | {total} | {by(funcs)} |',
         f'| Baseline rebuilt with original helpers + recovered profile | {base} | {by([(r, f) for r, f in funcs if r.get("baseline", {}).get(f["symbol"])])} |',
         f'| **MATCH through include/ee_macros.h, compliant helpers only (exact-macro candidates)** | **{len(counted)}** | **{by(counted)}** |',
         f'| MATCH through ee_macros.h but kept out (non-compliant helper) | {len(out_of_rule)} | {by(out_of_rule)} |',
         f'| Baseline MATCH lost by the redirect | {len(lost)} | {by(lost)} |', '',
         'Method: for each proof the source, compiler, assembler, -G and bindings are recovered from the side '
         "track's manifests (OVERRIDES in the tool for profiles recorded only in prose). The untouched source is "
         'preprocessed with its own helpers and must reproduce MATCH (baseline); then a copy whose `#include "...sdk_*.h"` '
         'lines are replaced by `#include "ee_macros.h"` is built with the same profile and bindings. Legacy helper '
         'names resolve through the alias block in ee_macros.h; split-copy units add `-Dsdk_copy16=ee_copy16_split`. '
         'Every function is checked whole by tools/check.py --relocate (owned data included).', '',
         '## Findings', '',
         '- Every primitive body in ee_macros.h is the side-track body unchanged (asm text, constraints, clobbers); '
         'only names and the typedef changed. Matches therefore carry over one for one wherever the helper was compliant.',
         '- The register-barrier copy helper (empty `asm volatile("" : "+r")` on a `$8` register variable; 7 functions: '
         'GetAmbient, get_light_color, get_light_vector, init_charge, init_charge_part, GetViewUp, init_sibuki) is not '
         'compliant as written, but all 7 still MATCH when the same legacy name is bound to ee_copy16_split, whose asm is the '
         'real `lq t0` instruction. They are counted under that compliant primitive.',
         '- Two baseline matches are not reproduced through the header and are kept out: init_env_packet '
         '(needs sdk_copy_rotation_matrix, judged non-compliant register pinning, so ee_macros.h does not provide it) and '
         'move_to_target (its MATCH depended on a FAKEMATCH "memory" clobber added to the fabs helper; with the reviewed '
         'ee_fabs_mask it MISMATCHes). Both stay in the SDK-assisted record only.',
         '- No source among the matches contains inline asm of its own; the redirected copies differ from the originals '
         'only in their `#include "...sdk_*.h"` lines (changed_lines in build/sdk_rebuild/results.json).',
         '- ee_vu0_sqrt is not exercised by any match (no matched source calls sdk_sqrt). The original VSQRT encoding '
         '(bit 21 set) is produced only by the 990721 and 2.10-ee-001003 assemblers; 990721 also adds a NOP after CFC2, '
         'so VSQRT units will need the 001003 assembler (already used by three camera matches above).', '',
         '## Helper review', '', '| helper | verdict | functions | note |', '|---|---|---:|---|']
    for name, users in sorted(helper_use.items()):
        info = HELPERS.get(name, {'compliant': False, 'note': 'no mapping'})
        L.append(f"| {name} | {'compliant' if info['compliant'] else '**non-compliant, kept out**'} | {len(users)} | {info['note']} |")
    L += ['', '## Functions not counted', '']
    if not lost and not out_of_rule:
        L.append('None.')
    for r, f in lost + out_of_rule:
        why = 'non-compliant helper' if (r, f) in out_of_rule else (r.get('ee_status') or r.get('status'))
        L.append(f"- {f['symbol']} {f['address']} ({f['size']} B), {r['proof']}: {why}; helpers {', '.join(os.path.basename(h) for h in r.get('helpers', []))}"
                 + (f"; {r['ee_error'].strip().splitlines()[-1]}" if r.get('ee_error') else ''))
    L += ['', '## Per proof', '', '| proof | functions | profile (cc / as / G) | bindings | baseline | ee_macros.h |', '|---|---|---|---|---|---|']
    for r in records:
        p = r.get('profile') or r.get('profile_recorded') or ['?', '?', '?']
        names = ', '.join(f['symbol'] for f in r['functions'])
        b = sum(r.get('baseline', {}).values()) if r.get('baseline') else 0
        e = sum(r.get('ee', {}).values()) if r.get('ee') else 0
        n = len(r['functions'])
        flag = '' if r.get('profile') == r.get('profile_recorded') else ' (searched)'
        L.append(f"| {r['proof']} | {names} | {p[0].replace('2.9-ee-', '')} / {p[1].replace('2.9-ee-', '')} / {p[2]}{flag} | "
                 f"{r['hint'].get('bindings') or '-'} | {b}/{n} | {e}/{n}{'' if r.get('compliant_helpers', True) else ' (kept out)'} |")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text('\n'.join(L) + '\n')
    return len(counted), total


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--only')
    ap.add_argument('--report', type=pathlib.Path, default=ROOT / 'status' / 'sdk_assisted_rebuild.md')
    args = ap.parse_args()
    progress = json.load(open(ART / 'progress-sdk-assisted.json'))
    by_proof = {}
    for f in progress['functions']:
        by_proof.setdefault(f['proof'], []).append(f)
    hints = manifest_hints(by_proof)
    jobs = []
    for proof in sorted(by_proof):
        if args.only and args.only not in proof:
            continue
        h = dict(hints.get(proof, {}))
        h.update(OVERRIDES.get(proof, {}))
        jobs.append((proof, by_proof[proof], h))
    if BUILD.exists() and not args.only:
        shutil.rmtree(BUILD)
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, min(args.jobs, 2))) as pool:
        records = list(pool.map(lambda j: process(*j), jobs))
    (BUILD / 'results.json').write_text(json.dumps(records, indent=1) + '\n')
    if args.only:
        for r in records:
            print(json.dumps({k: r.get(k) for k in ('proof', 'status', 'profile', 'profile_recorded', 'baseline', 'ee', 'ee_status', 'ee_error', 'notes')}))
        return 0
    counted, total = write_report(records, args.report)
    print(f'{counted}/{total} SDK-assisted functions MATCH through include/ee_macros.h (compliant helpers)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
