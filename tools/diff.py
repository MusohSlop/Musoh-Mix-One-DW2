#!/usr/bin/env python3
"""Side-by-side scoring diff of an original function against a compiled object.

The candidate bytes are produced exactly as tools/check.py produces them: raw
bytes without --relocate, or mips_reloc.relocate_function() with --relocate and
--bindings. When that strict relocation fails (or --relocate is absent and the
function carries relocations) the relocations are still shown: resolvable ones
are patched for display, unresolvable ones are marked UNRESOLVED and counted.

The verdict is always check.compare() itself, so

    score == 0  <=>  check.py reports MATCH for the same arguments.

Score components (weights in WEIGHTS): inserted/deleted instructions, opcode
substitutions, register-only and immediate-only operand differences, reordered
instructions, unresolved relocations, owned data/literal mismatches and an
INVALID verdict. Alignment is difflib on (mnemonic, registers) tokens, then on
mnemonics inside changed blocks, so one insertion does not shift every line.

Disassembly uses the pinned binutils objdump (mips:5900, no aliases).
"""
import argparse
import difflib
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
if str(TOOLS) not in sys.path:
    sys.path.insert(0, str(TOOLS))

import check  # noqa: E402  (authoritative verdict; never modified)
import mips_reloc  # noqa: E402

DEFAULT_ORIGINAL = ROOT / 'inputs/extracted/SLPM_620.05'
OBJDUMP = [sys.executable, str(TOOLS / 'mips-binutils/run.py'), 'objdump']

WEIGHTS = dict(inserted=4, deleted=4, opcode=4, reordered=2, register_only=1,
               immediate_only=1, register_and_immediate=2, unresolved_relocations=2,
               owned_data_mismatch=5, literal_mismatch=5, invalid=10, unexplained=1)

NUM = re.compile(r'^-?(0x[0-9a-fA-F]+|\d+)$')
SPLIT = re.compile(r'[,()\s]+')
REL_MASK = {2: 0xffffffff, 4: 0x03ffffff, 5: 0xffff, 6: 0xffff, 7: 0xffff, 8: 0xffff}


# ---------------------------------------------------------------- disassembly
def objdump_words(chunks):
    """Disassemble a list of byte strings with one objdump call.
    Returns, per chunk, a list of (mnemonic, operand-string) per word."""
    blob = b''.join(chunks)
    if not blob:
        return [[] for _ in chunks]
    fd, path = tempfile.mkstemp(suffix='.bin')
    try:
        with os.fdopen(fd, 'wb') as fh:
            fh.write(blob)
        out = subprocess.run(OBJDUMP + ['-D', '-z', '-b', 'binary', '-m', 'mips:5900', '-EL',
                                        '-M', 'no-aliases', path],
                             check=True, capture_output=True, text=True).stdout
    finally:
        os.unlink(path)
    insns = {}
    for line in out.splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\t([0-9a-f]{8}) \t?(\S+)?\s*(.*)$', line)
        if m:
            insns[int(m.group(1), 16)] = ((m.group(3) or '.word').strip(), m.group(4).strip())
    result = []
    base = 0
    for chunk in chunks:
        rows = []
        for off in range(0, len(chunk) - len(chunk) % 4, 4):
            word = struct.unpack_from('<I', chunk, off)[0]
            rows.append(insns.get(base + off, ('.word', '0x%08x' % word)))
        result.append(rows)
        base += len(chunk)
    return result


def split_operands(ops):
    return [t for t in SPLIT.split(ops) if t]


class Insn:
    __slots__ = ('off', 'word', 'mnem', 'ops', 'regs', 'imms', 'branch', 'jump', 'reloc', 'reloc_type', 'unresolved', 'text')

    def __init__(self, off, word, mnem, ops, base_chunk, func_addr):
        self.off = off
        self.word = word
        self.mnem = mnem
        self.ops = ops
        self.reloc = None
        self.reloc_type = None
        self.unresolved = None
        self.branch = None
        self.jump = None
        toks = split_operands(ops)
        op = word >> 26
        if op in (2, 3):  # j / jal: absolute target in the original placement
            self.jump = ((func_addr + off + 4) & 0xf0000000) | ((word & 0x03ffffff) << 2)
            toks = [t for t in toks if not NUM.match(t)]
        elif mnem.startswith('b') and mnem != 'break' and toks and NUM.match(toks[-1]):
            # objdump prints branch targets as absolute offsets in the blob
            self.branch = int(toks[-1], 0) - base_chunk
            toks = toks[:-1]
        self.regs = tuple(t for t in toks if not NUM.match(t))
        self.imms = tuple(int(t, 0) for t in toks if NUM.match(t))
        self.text = None

    def key(self):
        return (self.mnem,) + self.regs


# ---------------------------------------------------------------- relocations
def function_relocations(obj, candidate):
    """All relocation rows in the object touching the candidate function, with
    table order context for HI16/LO16 pairing (mirrors relocate_function)."""
    start = candidate['offset']
    end = start + candidate['size']
    rows = []
    for i, sec in enumerate(obj.sections):
        if sec[1] not in (4, 9) or sec[7] != candidate['section']:
            continue
        stride = 8 if sec[1] == 9 else 12
        try:
            syms = mips_reloc.symbol_table(obj, sec[6])
            raw = obj.section_bytes(i)
        except (ValueError, struct.error):
            continue
        entries = [struct.unpack_from('<II', raw, p) for p in range(0, len(raw) - len(raw) % stride, stride)]
        for pos, (offset, info) in enumerate(entries):
            typ = info & 255
            idx = info >> 8
            if not typ or not (offset + 4 > start and offset < end) or idx >= len(syms):
                continue
            low = None
            if typ == 5:
                for o2, i2 in entries[pos + 1:]:
                    if i2 & 255 == 6 and i2 >> 8 == idx:
                        low = o2
                        break
            rows.append(dict(offset=offset - start, type=typ, symbol=syms[idx], low_offset=low,
                             rela=sec[1] == 4))
    return rows


def best_effort_patch(ref, obj, target, candidate, name, bindings, rows, relocate):
    """Patch what can be resolved for display; report the rest as unresolved."""
    data = bytearray(candidate['data'])
    section_data = obj.section_bytes(candidate['section'])
    resolver = None
    if relocate:
        try:
            resolver = mips_reloc.Resolver(ref, obj, target, candidate, name, bindings)
        except (ValueError, struct.error) as exc:
            resolver = exc
    info = {}
    for row in rows:
        off = row['offset']
        typ = row['type']
        sym = row['symbol']
        tname = mips_reloc.NAMES.get(typ, 'R_MIPS_%d' % typ)
        label = sym['name']
        if not label:
            try:
                label = mips_reloc.section_name(obj, sym['section'])
            except (ValueError, IndexError, struct.error):
                label = '<section %d>' % sym['section']
        entry = dict(offset=hex(off), type=tname, symbol=label)
        info[off] = entry
        if not relocate:
            entry['unresolved'] = 'relocation not applied (check.py rejects it without --relocate)'
            continue
        if isinstance(resolver, Exception):
            entry['unresolved'] = str(resolver)
            continue
        try:
            if off < 0 or off + 4 > len(data) or off % 4:
                raise mips_reloc.RelocationError('relocation outside function words')
            if row['rela']:
                raise mips_reloc.RelocationError('RELA relocations are not supported')
            word = struct.unpack_from('<I', data, off)[0]
            # Addend first: a section_ranges symbol binds through the range of
            # its target D = st_value + A (mips_reloc.Resolver.resolve_at).
            if typ == 4:
                A = (word & 0x03ffffff) << 2
            elif typ == 5:
                if row['low_offset'] is None:
                    raise mips_reloc.RelocationError('unpaired HI16 relocation')
                lw = struct.unpack_from('<I', section_data, row['low_offset'])[0]
                A = mips_reloc.signed32(((word & 0xffff) << 16) + mips_reloc.signed16(lw))
            elif typ == 2:
                A = mips_reloc.signed32(word)
            elif typ in (6, 7, 8):
                A = mips_reloc.signed16(word)
                if typ == 8:
                    A += resolver.object_gp()
            else:
                raise mips_reloc.RelocationError('unsupported MIPS relocation type %d' % typ)
            if resolver.ranged(sym):
                if typ == 4:
                    raise mips_reloc.RelocationError('R_MIPS_26 into a section_ranges data section')
                local_gp = resolver.object_gp() if typ == 7 and sym['bind'] == 0 else 0
                S, source = resolver.resolve_at(sym, A + local_gp)
                A += local_gp
            else:
                S, source = resolver.resolve(sym)
            entry['binding'] = source
            if typ == 4:
                V = S + A
                patched = (word & 0xfc000000) | ((V >> 2) & 0x03ffffff)
            elif typ == 5:
                V = S + A
                patched = (word & 0xffff0000) | (((V + 0x8000) >> 16) & 0xffff)
            elif typ == 6:
                V = S + A
                patched = (word & 0xffff0000) | (V & 0xffff)
            elif typ == 2:
                V = S + A
                patched = V & 0xffffffff
            else:
                V = S + A - resolver.gp()
                patched = (word & 0xffff0000) | (V & 0xffff)
            struct.pack_into('<I', data, off, patched & 0xffffffff)
            entry['resolved'] = hex(V & 0xffffffff)
        except (ValueError, struct.error) as exc:
            entry['unresolved'] = str(exc)
    return bytes(data), info


def candidate_bytes(ref, obj, target, candidate, name, relocate, bindings):
    """Return (bytes, {offset: reloc info}, strict_error). Bytes equal check.py's
    whenever check.py itself gets as far as comparing."""
    rows = function_relocations(obj, candidate) if obj.typ == 1 else []
    if relocate:
        try:
            data, details = mips_reloc.relocate_function(ref, obj, target, candidate, name, bindings)
            info = {int(d['offset'], 16): dict(d) for d in details}
            return data, info, None
        except (ValueError, struct.error) as exc:
            data, info = best_effort_patch(ref, obj, target, candidate, name, bindings, rows, True)
            return data, info, str(exc)
    if rows:
        data, info = best_effort_patch(ref, obj, target, candidate, name, bindings, rows, False)
        return data, info, 'unresolved relocation touches compared function'
    return candidate['data'], {}, None


# ---------------------------------------------------------------- alignment
def align(a, b):
    """Return list of (i, j) pairs; i or j is None for deletions/insertions."""
    pairs = []
    sm = difflib.SequenceMatcher(None, [x.key() for x in a], [y.key() for y in b], autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            pairs.extend(zip(range(i1, i2), range(j1, j2)))
            continue
        # second level: align by mnemonic only within the changed block
        sub = difflib.SequenceMatcher(None, [x.mnem for x in a[i1:i2]], [y.mnem for y in b[j1:j2]], autojunk=False)
        for t2, k1, k2, l1, l2 in sub.get_opcodes():
            if t2 == 'equal' or (t2 == 'replace' and k2 - k1 == l2 - l1):
                pairs.extend(zip(range(i1 + k1, i1 + k2), range(j1 + l1, j1 + l2)))
            else:
                n = min(k2 - k1, l2 - l1) if t2 == 'replace' else 0
                pairs.extend(zip(range(i1 + k1, i1 + k1 + n), range(j1 + l1, j1 + l1 + n)))
                pairs.extend((i, None) for i in range(i1 + k1 + n, i1 + k2))
                pairs.extend((None, j) for j in range(j1 + l1 + n, j1 + l2))
    return pairs


def classify(a, b, pairs):
    """Per-row classification and category counts."""
    jmap = {}
    for i, j in pairs:
        if i is not None and j is not None:
            jmap[b[j].off] = a[i].off
    rows = []
    for i, j in pairs:
        x = a[i] if i is not None else None
        y = b[j] if j is not None else None
        if x is None or y is None:
            rows.append(['inserted' if x is None else 'deleted', x, y])
            continue
        if y.unresolved:
            # the relocated field is unknown: compare only the unrelocated bits
            mask = ~REL_MASK.get(y.reloc_type, 0xffffffff) & 0xffffffff
            same_rest = (x.word & mask) == (y.word & mask)
            rows.append(['unresolved' if same_rest or x.mnem == y.mnem else 'opcode', x, y])
            continue
        if x.word == y.word:
            rows.append(['equal', x, y])
            continue
        if x.mnem != y.mnem:
            rows.append(['opcode', x, y])
            continue
        reg = x.regs != y.regs
        imm = x.imms != y.imms or x.jump != y.jump
        if x.branch is not None or y.branch is not None:
            mapped = jmap.get(y.branch, None if y.branch is None else ('unmapped', y.branch))
            if mapped != x.branch:
                imm = True
        if reg and imm:
            kind = 'register_and_immediate'
        elif reg:
            kind = 'register_only'
        elif imm:
            kind = 'immediate_only'
        elif x.word != y.word:
            kind = 'branch_shift'  # branch distance changed only by insertions elsewhere
        else:
            kind = 'equal'
        rows.append([kind, x, y])
    # reordering: a deleted instruction that reappears as an inserted one
    dels = defaultdict(list)
    for r in rows:
        if r[0] == 'deleted':
            dels[(r[1].key(), r[1].imms)].append(r)
    for r in rows:
        if r[0] == 'inserted':
            k = (r[2].key(), r[2].imms)
            if dels.get(k):
                d = dels[k].pop()
                d[0] = r[0] = 'reordered'
    counts = Counter(r[0] for r in rows)
    counts['reordered'] = counts.get('reordered', 0) // 2
    return rows, counts


# ---------------------------------------------------------------- main entry
def run_diff(obj_path, symbol, original=DEFAULT_ORIGINAL, original_address=None, relocate=False,
             bindings=None, object_symbol=None, address_map=None):
    obj_path = Path(obj_path)
    original = Path(original)
    if original_address is None and address_map:
        original_address = address_map.get(symbol)
    name = object_symbol or symbol
    # authoritative verdict
    try:
        code, verdict = check.compare(original, obj_path, symbol, object_symbol, original_address, relocate, bindings)
    except (ValueError, OSError, struct.error) as exc:
        code, verdict = 2, dict(status='INVALID', symbol=symbol, error=str(exc))
    try:
        ref = check.Elf(original)
        obj = check.Elf(obj_path)
        target = ref.symbol(symbol, original_address)
        candidate = obj.symbol(name)
    except (ValueError, OSError, struct.error) as exc:
        # nothing to align (e.g. ambiguous name without --original-address)
        assert verdict.get('status') == 'INVALID'
        cats = dict(size_delta=0, invalid=1)
        return dict(symbol=symbol, object=str(obj_path), score=WEIGHTS['invalid'], verdict=verdict,
                    check_exit=code, categories=cats, weights=WEIGHTS, similarity=0.0,
                    strict_relocation_error=str(exc), original_address=None, original_size=0,
                    compiled_size=0, rows=[])
    cbytes, relinfo, strict_error = candidate_bytes(ref, obj, target, candidate, name, relocate, bindings)
    abytes = target['data']
    da, db = objdump_words([abytes, cbytes])
    fnames = {}
    for s in mips_reloc.all_symbols(ref):
        if s['type'] == 2 and s['section'] and s['name']:
            fnames.setdefault(s['value'], s['name'])
    A = [Insn(o * 4, struct.unpack_from('<I', abytes, o * 4)[0], m, ops, 0, target['value'])
         for o, (m, ops) in enumerate(da)]
    B = [Insn(o * 4, struct.unpack_from('<I', cbytes, o * 4)[0], m, ops, len(abytes), target['value'])
         for o, (m, ops) in enumerate(db)]
    type_codes = {v: k for k, v in mips_reloc.NAMES.items()}
    for y in B:
        r = relinfo.get(y.off)
        if r:
            y.reloc = r
            y.unresolved = r.get('unresolved')
            y.reloc_type = type_codes.get(r['type'])
    pairs = align(A, B)
    rows, counts = classify(A, B, pairs)

    cats = dict(size_delta=len(cbytes) - len(abytes))
    for k in ('inserted', 'deleted', 'opcode', 'register_only', 'immediate_only',
              'register_and_immediate', 'reordered', 'branch_shift'):
        cats[k] = counts.get(k, 0)
    cats['unresolved_relocations'] = sum(1 for r in relinfo.values() if r.get('unresolved'))
    data_rows = verdict.get('owned_data', [])
    cats['owned_data_mismatch'] = sum(1 for r in data_rows if r.get('status') != 'MATCH')
    # check.py rejects (INVALID) a .lit4/.lit8 literal whose bytes differ from the original
    cats['literal_mismatch'] = int(bool(strict_error) and 'LITERAL bytes differ' in strict_error)
    cats['invalid'] = int(verdict.get('status') == 'INVALID')
    # anything the categories above do not explain (should stay 0)
    explained = sum(cats[k] for k in ('inserted', 'deleted', 'opcode', 'register_only', 'immediate_only',
                                      'register_and_immediate', 'reordered', 'unresolved_relocations'))
    cats['unexplained'] = int(abytes != cbytes and explained == 0)
    score = sum(WEIGHTS[k] * cats[k] for k in WEIGHTS)
    # Score must agree with the authoritative verdict in both directions.
    if verdict.get('status') == 'MATCH':
        assert score == 0, 'internal: nonzero score for check.py MATCH'
    elif score == 0:
        cats['unexplained'] = 1
        score = WEIGHTS['unexplained']
    words_equal = sum(1 for r in rows if r[0] == 'equal')
    total = max(len(A), len(B), 1)

    def show(x, other_base):
        if x is None:
            return ''
        ops = x.ops
        if x.jump is not None:
            tgt = fnames.get(x.jump, hex(x.jump))
            ops = tgt
        elif x.branch is not None:
            toks = ops.rsplit(',', 1)
            ops = (toks[0] + ',' if len(toks) == 2 else '') + '.+0x%x' % x.branch
        return ('%s %s' % (x.mnem, ops)).strip()

    out_rows = []
    for kind, x, y in rows:
        ann = ''
        if y is not None and y.reloc:
            r = y.reloc
            if r.get('unresolved'):
                ann = 'UNRESOLVED %s %s: %s' % (r['type'], r['symbol'], r['unresolved'])
            else:
                ann = '%s %s' % (r['type'], r['symbol'])
        out_rows.append(dict(kind=kind,
                             orig_offset=None if x is None else x.off,
                             orig_word=None if x is None else '%08x' % x.word,
                             orig=show(x, 0),
                             comp_offset=None if y is None else y.off,
                             comp_word=None if y is None else '%08x' % y.word,
                             comp=show(y, 0), reloc=ann))
    return dict(symbol=symbol, object=str(obj_path), score=score, verdict=verdict,
                check_exit=code, categories=cats, weights=WEIGHTS,
                similarity=round(words_equal / total, 4),
                strict_relocation_error=strict_error,
                original_address=hex(target['value']), original_size=len(abytes),
                compiled_size=len(cbytes), rows=out_rows)


MARK = dict(equal=' ', inserted='>', deleted='<', opcode='|', register_only='r', immediate_only='i',
            register_and_immediate='*', reordered='m', unresolved='u', branch_shift='b')


def render(res, width=44, context=None):
    lines = []
    lines.append('%s  %s  orig %s size %d  compiled size %d' % (res['symbol'], res['object'],
                 res['original_address'], res['original_size'], res['compiled_size']))
    lines.append('-' * (width * 2 + 24))
    rows = res['rows']
    keep = set(range(len(rows)))
    if context is not None:
        keep = set()
        for n, r in enumerate(rows):
            if r['kind'] != 'equal':
                keep.update(range(max(0, n - context), min(len(rows), n + context + 1)))
    last = -1
    for n, r in enumerate(rows):
        if n not in keep:
            continue
        if last >= 0 and n != last + 1:
            lines.append('   ...')
        last = n
        lo = '' if r['orig_offset'] is None else '%5x %s' % (r['orig_offset'], r['orig_word'])
        ro = '' if r['comp_offset'] is None else '%5x %s' % (r['comp_offset'], r['comp_word'])
        lines.append('%-14s %-*s %s %-14s %-*s %s' % (lo, width, r['orig'][:width], MARK.get(r['kind'], '?'),
                                                    ro, width, r['comp'][:width], r['reloc']))
    lines.append('-' * (width * 2 + 24))
    v = res['verdict']
    lines.append('check.py: %s%s' % (v.get('status'), (' (' + v['error'] + ')') if v.get('error') else ''))
    if res['strict_relocation_error'] and not v.get('error'):
        lines.append('strict relocation: ' + res['strict_relocation_error'])
    for row in v.get('owned_data', []):
        if row.get('status') != 'MATCH':
            lines.append('owned data %s @%s size %d: %s at +%s' % (row['section'], row['original_address'],
                         row['size'], row['status'], row.get('first_difference_offset')))
    cats = res['categories']
    lines.append('score %d  similarity %.3f  ' % (res['score'], res['similarity']) +
                 ' '.join('%s=%s' % (k, v) for k, v in cats.items() if v))
    return '\n'.join(lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('object', type=Path)
    ap.add_argument('--symbol', required=True)
    ap.add_argument('--object-symbol')
    ap.add_argument('--original', type=Path, default=DEFAULT_ORIGINAL)
    ap.add_argument('--original-address', type=lambda x: int(x, 0))
    ap.add_argument('--address-map', type=Path)
    ap.add_argument('--relocate', action='store_true')
    ap.add_argument('--bindings', type=Path)
    ap.add_argument('--json', action='store_true', help='machine-readable output (full rows)')
    ap.add_argument('--score-only', action='store_true', help='print only the score')
    ap.add_argument('--context', type=int, help='show only N lines around differences')
    ap.add_argument('--width', type=int, default=44)
    a = ap.parse_args()
    if a.bindings and not a.relocate:
        ap.error('--bindings requires --relocate (as in check.py)')
    amap = None
    if a.address_map:
        amap = {k: (int(v, 0) if isinstance(v, str) else v) for k, v in json.loads(a.address_map.read_text()).items()}
    bindings = json.loads(a.bindings.read_text()) if a.bindings else None
    try:
        res = run_diff(a.object, a.symbol, a.original, a.original_address, a.relocate, bindings,
                       a.object_symbol, amap)
    except (ValueError, OSError, struct.error, subprocess.CalledProcessError) as exc:
        print(json.dumps(dict(status='INVALID', error=str(exc))) if a.json else 'error: %s' % exc)
        return 2
    if a.score_only:
        print(res['score'])
    elif a.json:
        print(json.dumps(res, indent=1))
    else:
        print(render(res, a.width, a.context))
    return 0 if res['score'] == 0 else 1


if __name__ == '__main__':
    sys.exit(main())
