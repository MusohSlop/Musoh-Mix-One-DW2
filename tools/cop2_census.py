#!/usr/bin/env python3
"""Census of COP2 / VU0 macro-mode, 128-bit and MMI idioms in unmatched game functions.

    python3 tools/cop2_census.py [--out config/cop2_census.json]

Scans every game_c / game_cpp function (config/tu_map.json) whose functions.csv status is not
exact ('O') in the original ELF .text, disassembled with the bundled GNU objdump (-m mips:5900).
Per function it lists the distinct COP2 (qmfc2/qmtc2/cfc2/ctc2/vcallms/V* ops), lqc2/sqc2, lq/sq
and MMI mnemonics, and the "VU runs" it contains.

A VU run is a maximal stretch of contiguous instructions made of COP2, lqc2/sqc2, lq/sq and the
fixed-register sign-mask idiom (lui rX,0x7fff / ori rX,rX,0xffff), plus mfc1/mtc1/and "glue" whose
GPR is a transfer register of the run. A branch/jump inside a run is skipped when its delay slot
continues the run (the assembler moves a macro's last store into a jr/jal delay slot). Operands are
normalised: lq/sq/lqc2/sqc2 base registers become R, FPRs in mfc1/mtc1 become F; VU registers and
fixed EE transfer GPRs are kept, since they identify the macro.

Sequences containing VSQRT are flagged: the original encodes `vsqrt Q,vfNx` with bit 21 set
(0x4a2403bd), which only the 990721 and 001003 assemblers reproduce; the 991111* assemblers used by
most profiles emit 0x4a0403bd.

Runs are grouped by their normalised text and ranked by the bytes of unmatched code they occur in,
and by the bytes they would unlock (functions whose every run becomes covered if the sequence is
added). Recurring sub-sequences (n-grams, n = 2..6) over the same tokens are ranked the same way.

Coverage: include/ee_macros.h is compiled with -DEE_MACROS_PROBE (frontend 990721, -G8, assembler
2.10-ee-001003, whose VSQRT encoding equals the original's and which adds no hazard NOPs); each probe function's runs become a pattern.
A run is covered when it can be tiled completely by patterns. lq/sq pairs in registers other than
t0 are reported separately as compiler-producible native TImode copies (exact C-only code contains
them), not as macro candidates.
"""
import argparse
import bisect
import collections
import csv
import json
import os
import pathlib
import re
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
ORIGINAL = ROOT / 'inputs' / 'extracted' / 'SLPM_620.05'
OBJDUMP = [sys.executable, str(ROOT / 'tools' / 'mips-binutils' / 'run.py'), 'objdump']
TOOLCHAIN = ROOT / 'tools' / 'ee-gcc'
RUNNER = [str(TOOLCHAIN / 'qemu-i386'), str(TOOLCHAIN / 'runtime/usr/lib32/ld-linux.so.2'),
          '--library-path', str(TOOLCHAIN / 'runtime/usr/lib32')]
# 2.10-ee-001003 assembler: emits the original VSQRT encoding and inserts no COP2 hazard NOPs, so a
# probe's instruction sequence is exactly the macro text (990721 adds a NOP after CFC2; 991111*
# encode VSQRT differently). Used only to read macro sequences, never to build game objects.
PROBE_AS = ROOT / 'tools' / 'ee-gcc-variants' / 'ee-gcc2.96' / 'ee' / 'bin' / 'as'

LINE = re.compile(r'\s+([0-9a-f]+):\t([0-9a-f]{8}) \t(\S+)\s*(.*)')
FUNC = re.compile(r'^([0-9a-f]+) <(.+)>:')
BRANCH = re.compile(r'^(b|j)')  # b*, bc2*, j, jal, jr, jalr
MEM = re.compile(r'^(-?\d+)\((\w+)\)$')


def disassemble(path, section='.text'):
    """Return {function_start: [(addr, word, mnemonic, operands)]} keyed by objdump symbol labels
    (used for probe objects) and the flat instruction list."""
    out = subprocess.run(OBJDUMP + ['-d', '-m', 'mips:5900', '-j', section, str(path)],
                         capture_output=True, text=True, check=True).stdout
    flat, labelled, current = [], collections.OrderedDict(), None
    for line in out.splitlines():
        f = FUNC.match(line)
        if f:
            current = f.group(2)
            labelled[current] = []
            continue
        m = LINE.match(line)
        if m:
            ins = (int(m[1], 16), int(m[2], 16), m[3], m[4].strip())
            flat.append(ins)
            if current is not None:
                labelled[current].append(ins)
    return flat, labelled


def category(word, mnemonic):
    op = word >> 26
    if op == 0x12:
        return 'cop2'
    return {0x36: 'lqc2', 0x3e: 'sqc2', 0x1e: 'lq', 0x1f: 'sq', 0x1c: 'mmi'}.get(op)


def operands(text):
    return [o.strip() for o in text.split(',')] if text else []


def normalise(mnemonic, ops):
    if mnemonic in ('lq', 'sq', 'lqc2', 'sqc2') and len(ops) == 2:
        m = MEM.match(ops[1])
        if m:
            return f'{mnemonic} {ops[0]},{m[1]}(R)'
    if mnemonic in ('mfc1', 'mtc1') and len(ops) == 2:
        return f'{mnemonic} {ops[0]},F'
    return f'{mnemonic} {",".join(ops)}'.strip()


SIGN_MASK = set()  # addresses of `lui rX,0x7fff ; ori rX,rX,0xffff` pairs (filled by mark_sign_masks)


def mark_sign_masks(instructions):
    for (a, w, mn, op), (a2, w2, mn2, op2) in zip(instructions, instructions[1:]):
        ops, ops2 = operands(op), operands(op2)
        if (mn == 'lui' and len(ops) == 2 and ops[1] == '0x7fff' and mn2 == 'ori' and len(ops2) == 3
                and ops2[0] == ops2[1] == ops[0] and ops2[2] == '0xffff'):
            SIGN_MASK.update((a, a2))


def is_core(ins):
    a, w, mn, op = ins
    if category(w, mn) in ('cop2', 'lqc2', 'sqc2', 'lq', 'sq'):
        return True
    return a in SIGN_MASK


def is_glue(ins):
    return ins[2] in ('mfc1', 'mtc1', 'and')


def transfer_regs(run):
    regs = set()
    for a, w, mn, op in run:
        ops = operands(op)
        if mn.startswith(('qmtc2', 'qmfc2', 'cfc2', 'ctc2')) and ops:
            regs.add(ops[0])
        if mn in ('lui', 'ori') and ops:
            regs.add(ops[0])
    for a, w, mn, op in run:  # sign-mask `and t2,t2,t1` brings t2 in
        ops = operands(op)
        if mn == 'and' and len(ops) == 3 and ops[2] in regs:
            regs.update(ops[:2])
    return regs


def raw_runs(instructions):
    """Maximal stretches of core+glue instructions, skipping a branch whose delay slot continues."""
    mark_sign_masks(instructions)
    runs, cur, i, n = [], [], 0, len(instructions)
    while i < n:
        ins = instructions[i]
        if is_core(ins) or is_glue(ins):
            cur.append(ins)
            i += 1
            continue
        if cur and BRANCH.match(ins[2]) and i + 1 < n and is_core(instructions[i + 1]):
            i += 1  # skip the branch, the delay slot joins the run
            continue
        if cur:
            runs.append(cur)
        cur = []
        i += 1
    if cur:
        runs.append(cur)
    return runs


def vu_runs(instructions):
    result = []
    for run in raw_runs(instructions):
        regs = transfer_regs(run)
        piece = []
        for ins in run:
            if is_core(ins):
                piece.append(ins)
                continue
            ops = operands(ins[3])
            linked = bool(ops) and (ops[0] in regs or (ins[2] == 'and' and set(ops) & regs))
            if linked:
                piece.append(ins)
            else:
                if any(is_core(x) for x in piece):
                    result.append(piece)
                piece = []
        if any(is_core(x) for x in piece):
            result.append(piece)
    cleaned = []
    for piece in result:
        while piece and not is_core(piece[0]) and not (piece[0][2] == 'mfc1'):
            piece = piece[1:]
        while piece and not is_core(piece[-1]) and not (piece[-1][2] == 'mtc1'):
            piece = piece[:-1]
        if piece:
            cleaned.append(tuple(normalise(mn, operands(op)) for a, w, mn, op in piece))
    return cleaned


def native_copy_only(run):
    """lq/sq-only run using any data register other than t0: an allocated (compiler-producible)
    TImode copy; exact C-only code contains such copies. Pure t0 lq/sq runs are the copy macro."""
    if not all(t.startswith(('lq ', 'sq ')) for t in run):
        return False
    return any(not t.split()[1].startswith('t0,') for t in run)


def tile(run, patterns):
    """True when `run` is a concatenation of patterns (dynamic programming over positions)."""
    n = len(run)
    ok = [False] * (n + 1)
    ok[0] = True
    used = [None] * (n + 1)
    for i in range(n):
        if not ok[i]:
            continue
        for name, pat in patterns:
            k = len(pat)
            if k and tuple(run[i:i + k]) == pat and not ok[i + k]:
                ok[i + k] = True
                used[i + k] = (i, name)
    if not ok[n]:
        return None
    names, j = [], n
    while j > 0:
        i, name = used[j]
        names.append(name)
        j = i
    return list(reversed(names))


def probe_patterns(work):
    header = ROOT / 'include' / 'ee_macros.h'
    source = work / 'ee_macros_probe.c'
    source.write_text('#define EE_MACROS_PROBE\n#include "ee_macros.h"\n')
    pre = work / 'ee_macros_probe.i'
    subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I', str(header.parent), str(source), '-o', str(pre)], check=True)
    obj = work / 'ee_macros_probe.o'
    subprocess.run([sys.executable, str(TOOLCHAIN / 'compile.py'), str(pre), '-o', str(obj), '--small-data', '8',
                    '--compiler-version', '2.9-ee-990721', '--keep-asm'], check=True)
    subprocess.run(RUNNER + [str(PROBE_AS), '-G', '8', '-o', str(obj), str(obj.with_suffix('.s'))], check=True)
    _, labelled = disassemble(obj)
    by_sequence = collections.OrderedDict()
    for name, ins in labelled.items():
        if not name.startswith('ee_probe_'):
            continue
        macro = 'ee_' + name[len('ee_probe_'):]
        for run in vu_runs(ins):
            by_sequence.setdefault(tuple(run), []).append(macro)
    # primitives that emit the same sequence (ee_copy16 / ee_copy16_split) share one pattern
    return [('|'.join(names), seq) for seq, names in by_sequence.items()]


def load_functions():
    rows = list(csv.DictReader(open(ROOT / 'functions.csv')))
    status = {int(r['address'], 16): r for r in rows}
    tu = json.load(open(ROOT / 'config' / 'tu_map.json'))
    group = {}
    for unit in tu['units']:
        for f in unit['functions']:
            group[int(f['address'], 16)] = (unit['group'], unit['tu'])
    return status, group


def split_by_function(flat, status):
    starts = sorted(status)
    funcs = collections.defaultdict(list)
    for ins in flat:
        i = bisect.bisect_right(starts, ins[0]) - 1
        if i < 0:
            continue
        start = starts[i]
        if ins[0] < start + int(status[start]['size']):
            funcs[start].append(ins)
    return funcs


def ngrams(run, lo=2, hi=6):
    for n in range(lo, min(hi, len(run)) + 1):
        for i in range(len(run) - n + 1):
            yield tuple(run[i:i + n])


def sdk_assisted_addresses():
    path = ROOT / 'artifacts' / 'sdk_assisted' / 'dw2-sdk-matching' / 'progress-sdk-assisted.json'
    try:
        return {int(f['address'], 16) for f in json.load(open(path))['functions']}
    except OSError:
        return set()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', type=pathlib.Path, default=ROOT / 'config' / 'cop2_census.json')
    ap.add_argument('--top', type=int, default=60, help='sequences/n-grams listed in the ranking')
    args = ap.parse_args()

    status, group = load_functions()
    flat, _ = disassemble(ORIGINAL)
    funcs = split_by_function(flat, status)
    with tempfile.TemporaryDirectory() as tmp:
        patterns = probe_patterns(pathlib.Path(tmp))
    sdk_assisted = sdk_assisted_addresses()

    # Baseline: which mnemonics exact (C-only) game code already contains -> compiler-producible.
    exact_mnemonics = collections.Counter()
    for start, ins in funcs.items():
        if group.get(start, ('library',))[0] != 'library' and status[start]['status'] == 'O':
            for a, w, mn, op in ins:
                if category(w, mn):
                    exact_mnemonics[mn] += 1

    per_function, seq_funcs, gram_funcs, macro_use = [], collections.defaultdict(set), collections.defaultdict(set), collections.Counter()
    macro_funcs = collections.defaultdict(set)
    reg_usage = collections.Counter()
    for start in sorted(funcs):
        g = group.get(start, ('library', None))
        if g[0] not in ('game_c', 'game_cpp') or status[start]['status'] == 'O':
            continue
        ins = funcs[start]
        mnem = collections.defaultdict(set)
        for a, w, mn, op in ins:
            c = category(w, mn)
            if c:
                mnem[c].add(mn)
            if mn in ('lq', 'sq'):
                reg_usage[(mn, operands(op)[0])] += 1
        runs = vu_runs(ins)
        if not mnem and not runs:
            continue
        rec_runs, uncovered = [], []
        for run in runs:
            native = native_copy_only(run)
            cover = None if native else tile(run, patterns)
            if cover:
                for m in cover:
                    macro_use[m] += 1
                    macro_funcs[m].add(start)
            rec_runs.append({'sequence': list(run), 'covered_by': cover, 'native_copy': native})
            if not native and not cover:
                uncovered.append(run)
                seq_funcs[run].add(start)
                for gram in set(ngrams(run)):
                    gram_funcs[gram].add(start)
        mmi_noncompiler = sorted(m for m in mnem.get('mmi', ()) if m not in exact_mnemonics)
        per_function.append({
            'name': status[start]['name'], 'address': hex(start), 'size': int(status[start]['size']),
            'group': g[0], 'tu': g[1], 'sdk_assisted_match': start in sdk_assisted,
            'cop2': sorted(mnem.get('cop2', ())), 'lqc2_sqc2': sorted(mnem.get('lqc2', set()) | mnem.get('sqc2', set())),
            'lq_sq': sorted(mnem.get('lq', set()) | mnem.get('sq', set())), 'mmi': sorted(mnem.get('mmi', ())),
            'mmi_not_in_exact_code': mmi_noncompiler,
            'runs': rec_runs, 'uncovered_runs': len(uncovered),
            'fully_covered': not uncovered and not mmi_noncompiler,
        })

    size = {int(f['address'], 16): f['size'] for f in per_function}
    open_seqs = {int(f['address'], 16): {tuple(r['sequence']) for r in f['runs'] if not r['covered_by'] and not r['native_copy']}
                 for f in per_function}

    def unlock_bytes(seq):
        return sum(size[a] for a in seq_funcs[seq] if open_seqs[a] == {seq})

    ranked = sorted(seq_funcs, key=lambda s: (-unlock_bytes(s), -sum(size[a] for a in seq_funcs[s]), s))
    sequences = [{
        'sequence': list(s), 'functions': len(seq_funcs[s]), 'bytes_present': sum(size[a] for a in seq_funcs[s]),
        'bytes_unlocked_alone': unlock_bytes(s), 'covered': False,
        'needs_original_vsqrt_encoding': any(t.startswith('vsqrt') for t in s),
        'examples': sorted(status[a]['name'] for a in seq_funcs[s])[:6]} for s in ranked]
    # covered sequences (grouped the same way) for the record
    covered_groups = collections.defaultdict(lambda: [set(), None])
    for f in per_function:
        for r in f['runs']:
            if r['covered_by']:
                entry = covered_groups[tuple(r['sequence'])]
                entry[0].add(int(f['address'], 16))
                entry[1] = r['covered_by']
    covered = sorted(({'sequence': list(s), 'functions': len(v[0]), 'bytes_present': sum(size[a] for a in v[0]),
                       'covered': True, 'covered_by': v[1]} for s, v in covered_groups.items()),
                     key=lambda x: -x['bytes_present'])

    # greedy: repeatedly add the sequence that unlocks the most bytes
    remaining = {a: set(s) for a, s in open_seqs.items() if s}
    greedy, added = [], set()
    for _ in range(args.top):
        gain = collections.Counter()
        for a, s in remaining.items():
            if len(s - added) == 1:
                gain[next(iter(s - added))] += size[a]
        if not gain:
            break
        seq, b = max(gain.items(), key=lambda kv: (kv[1], kv[0]))
        added.add(seq)
        greedy.append({'sequence': list(seq), 'bytes_unlocked': b})

    grams = sorted(((g, fs) for g, fs in gram_funcs.items() if len(fs) >= 3),
                   key=lambda gf: (-sum(size[a] for a in gf[1]), -len(gf[0])))
    # keep only maximal n-grams among equally-supported ones
    kept, seen = [], set()
    for g, fs in grams:
        key = frozenset(fs)
        if any(set(g) <= set(k) and frozenset(gram_funcs[k]) == key for k in seen):
            continue
        kept.append({'ngram': list(g), 'functions': len(fs), 'bytes_present': sum(size[a] for a in fs)})
        seen.add(g)
        if len(kept) >= args.top:
            break

    fully = [f for f in per_function if f['fully_covered']]
    cop2_funcs = [f for f in per_function if f['cop2'] or f['lqc2_sqc2']]
    summary = {
        'unmatched_game_functions_scanned': sum(1 for s in funcs if group.get(s, ('library',))[0] in ('game_c', 'game_cpp') and status[s]['status'] != 'O'),
        'functions_with_idioms': len(per_function),
        'functions_with_cop2_or_lqc2': len(cop2_funcs), 'bytes_with_cop2_or_lqc2': sum(f['size'] for f in cop2_funcs),
        'game_c_functions_with_cop2_or_lqc2': sum(1 for f in cop2_funcs if f['group'] == 'game_c'),
        'game_c_bytes_with_cop2_or_lqc2': sum(f['size'] for f in cop2_funcs if f['group'] == 'game_c'),
        'functions_fully_covered_by_ee_macros': len(fully), 'bytes_fully_covered_by_ee_macros': sum(f['size'] for f in fully),
        'cop2_functions_fully_covered': sum(1 for f in cop2_funcs if f['fully_covered']),
        'cop2_bytes_fully_covered': sum(f['size'] for f in cop2_funcs if f['fully_covered']),
        'note': 'fully covered = every VU run tiles with ee_macros.h primitives (necessary, not sufficient, for exact-macro)',
        'distinct_uncovered_sequences': len(sequences),
        'exact_code_mnemonics': dict(sorted(exact_mnemonics.items())),
        'lq_sq_data_register_usage': {f'{k[0]} {k[1]}': v for k, v in sorted(reg_usage.items(), key=lambda kv: -kv[1])},
    }
    # raw evidence: occurrences of each primitive's sequence anywhere inside a VU run of
    # unmatched game code (whether or not the rest of that run is covered)
    all_runs = [tuple(r['sequence']) for f in per_function for r in f['runs']]

    def occurrences(pat):
        k = len(pat)
        return sum(1 for run in all_runs for i in range(len(run) - k + 1) if run[i:i + k] == pat)

    macros = {}
    for name, pat in patterns:
        macros.setdefault(name, {'patterns': [], 'occurrences': 0, 'runs_tiled': macro_use[name], 'functions': len(macro_funcs[name]),
                                 'bytes_present': sum(size[a] for a in macro_funcs[name])})
        macros[name]['patterns'].append(list(pat))
        macros[name]['occurrences'] += occurrences(pat)
    result = {
        'source': {'original': str(ORIGINAL.relative_to(ROOT)), 'tu_map': 'config/tu_map.json', 'functions': 'functions.csv',
                   'macros': 'include/ee_macros.h', 'generator': 'tools/cop2_census.py'},
        'summary': summary, 'ee_macros': macros,
        'uncovered_sequences_ranked': sequences[:args.top * 4],
        'greedy_unlock_order': greedy,
        'recurring_ngrams': kept,
        'covered_sequences': covered,
        'functions': per_function,
    }
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(result, indent=1) + '\n')
    print(json.dumps(summary, indent=1))
    for s in sequences[:10]:
        print(s['bytes_unlocked_alone'], s['bytes_present'], s['functions'], ' ; '.join(s['sequence']))


if __name__ == '__main__':
    main()
