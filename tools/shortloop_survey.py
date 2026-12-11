#!/usr/bin/env python3
"""Survey R5900 short-loop NOP padding patterns in the original .text (read-only).

For every function in config/tu_map.json, every backward conditional branch whose
loop (branch target .. delay slot inclusive) spans at most --max-len words is
classified by where its NOP words (0x00000000) sit.  Layout letters:
I = ordinary instruction, N = nop, J = other branch/jump/call inside the loop,
B = the back branch, D = filled delay slot, n = nop delay slot.

Classes (loops without inner J):
  natural            no NOPs and >= 7 words (no padding needed)
  hazard             only NOP is the FP-compare -> bc1 hazard NOP right before bc1x
  one_insn_body      one real instruction before the branch; NOPs follow it
                     (before-branch and after-first placement coincide)
  before_branch      NOP block immediately before the branch, delay slot filled
                     (= 990721 cc1 + 991111a/991111-01 assembler; reproducible)
  before_branch_dnop NOP block immediately before the branch, delay slot NOP
                     (= 991111-family cc1 lengthen_loops, or reorder-mode branch)
  interleaved        real instructions between the NOP block(s) and the branch
                     (no available toolchain reproduces this)
  at_head            NOP block at the branch target
  short_unpadded     <= 6 words, no NOPs (erratum-exposed)
  other              anything else
Loops that contain an inner branch/call are reported separately as
  inner_padded / inner_unpadded.
"""
import argparse
import collections
import json
import pathlib
import struct

ROOT = pathlib.Path(__file__).resolve().parents[1]


def load_text(path):
    data = path.read_bytes()
    shoff, = struct.unpack_from('<I', data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 0x2e)
    secs = [struct.unpack_from('<IIIIIIIIII', data, shoff + i * shentsize) for i in range(shnum)]
    strtab = secs[shstrndx]

    def name(off):
        s = data[strtab[4] + off:]
        return s[:s.index(b'\0')].decode()
    for s in secs:
        if name(s[0]) == '.text':
            return s[3], data[s[4]:s[4] + s[5]]
    raise SystemExit('no .text')


def branch_target(word, pc):
    """Return (is_branch_or_jump, conditional/pc-relative target or None)."""
    op = word >> 26
    rt = (word >> 16) & 31
    off = word & 0xffff
    if off & 0x8000:
        off -= 0x10000
    tgt = pc + 4 + off * 4
    if op in (4, 5, 6, 7, 20, 21, 22, 23):              # beq bne blez bgtz (+likely)
        return True, tgt
    if op == 1 and rt in (0, 1, 2, 3, 16, 17, 18, 19):  # bltz bgez (likely)(al)
        return True, tgt
    if op in (17, 18) and ((word >> 21) & 31) == 8:     # bc1x / bc2x
        return True, tgt
    if op in (2, 3):
        return True, None
    if op == 0 and (word & 0x3f) in (8, 9):              # jr jalr
        return True, None
    return False, None


def is_fp_compare(word):
    return (word >> 26) == 17 and (word & 0x30) == 0x30 and ((word >> 21) & 31) in (16, 17)


def layout(words):
    body = ''.join('N' if w == 0 else ('J' if branch_target(w, 0)[0] else 'I') for w in words[:-2])
    return body + 'B' + ('n' if words[-1] == 0 else 'D')


def classify(words):
    lay = layout(words)
    body = lay[:-2]
    delay_nop = lay[-1] == 'n'
    if 'J' in body:
        # a NOP right after an inner J is that jump's own delay slot, not padding
        pad = sum(1 for i, ch in enumerate(body) if ch == 'N' and (i == 0 or body[i - 1] != 'J'))
        return 'inner_padded' if pad and len(words) - pad < 7 else 'inner_unpadded'
    if 'N' not in body:
        if len(words) >= 7:
            return 'natural'
        return 'short_delaynop' if delay_nop else 'short_unpadded'
    if body.count('N') == 1 and body.endswith('N') and len(words) >= 3 and is_fp_compare(words[-4]) \
            and (words[-2] >> 26) == 17:
        return 'hazard'
    if body.count('I') == 1 and body.startswith('I') and body.rstrip('N') == 'I':
        return 'one_insn_body'
    stripped = body.rstrip('N')
    if 'N' not in stripped:
        return 'before_branch_dnop' if delay_nop else 'before_branch'
    if body.lstrip('N') != body and 'N' not in body.lstrip('N').rstrip('N'):
        return 'at_head'
    if not delay_nop:
        return 'interleaved'
    return 'other'


def survey(original, tu_map, max_len):
    base, text = load_text(pathlib.Path(original))
    tu = json.load(open(tu_map))
    word = lambda addr: struct.unpack_from('<I', text, addr - base)[0]
    loops = []
    for unit in tu['units']:
        for fn in unit['functions']:
            start = int(fn['address'], 16)
            end = start + fn['size']
            for pc in range(start, end - 4, 4):
                _, tgt = branch_target(word(pc), pc)
                if tgt is None or tgt > pc or tgt < start:
                    continue
                n = (pc + 8 - tgt) // 4
                if n > max_len:
                    continue
                ws = [word(x) for x in range(tgt, pc + 8, 4)]
                loops.append({'tu': unit['tu'], 'group': unit['group'], 'function': fn['name'],
                              'func_address': fn['address'], 'func_size': fn['size'],
                              'loop_address': hex(tgt), 'length': n, 'layout': layout(ws),
                              'nops': sum(1 for w in ws if w == 0), 'pattern': classify(ws)})
    return tu, loops


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--original', default=str(ROOT / 'inputs/extracted/SLPM_620.05'))
    ap.add_argument('--tu-map', default=str(ROOT / 'config/tu_map.json'))
    ap.add_argument('--max-len', type=int, default=9, help='max loop length in words incl. delay slot')
    ap.add_argument('--json', help='write per-loop records here')
    ap.add_argument('--list', action='store_true', help='print every loop')
    a = ap.parse_args()
    tu, loops = survey(a.original, a.tu_map, a.max_len)
    groups = sorted({l['group'] for l in loops})
    pats = collections.Counter(l['pattern'] for l in loops)
    print('loops <= %d words: %d' % (a.max_len, len(loops)))
    print('%-20s %6s ' % ('pattern', 'all') + ' '.join('%9s' % g for g in groups) + '   funcs  func_bytes')
    for p, v in pats.most_common():
        fs = {(l['func_address'], l['func_size']) for l in loops if l['pattern'] == p}
        print('%-20s %6d ' % (p, v) + ' '.join('%9d' % sum(1 for l in loops if l['pattern'] == p and l['group'] == g)
                                              for g in groups) + '  %6d  %10d' % (len(fs), sum(s for _, s in fs)))
    print('\nper TU (padding-relevant classes; * = has interleaved/inner_padded loops)')
    t = collections.defaultdict(collections.Counter)
    for l in loops:
        t[l['tu']][l['pattern']] += 1
    skip = {'natural', 'inner_unpadded'}
    for name in sorted(t):
        c = {k: v for k, v in t[name].items() if k not in skip}
        if c:
            mark = '*' if (c.get('interleaved') or c.get('inner_padded')) else ' '
            print(' %s %-34s %s' % (mark, name, ' '.join('%s=%d' % kv for kv in sorted(c.items()))))
    if a.list:
        for l in loops:
            print('%s %-40s %-24s %-12s %s' % (l['loop_address'], l['function'], l['tu'], l['layout'], l['pattern']))
    if a.json:
        pathlib.Path(a.json).write_text(json.dumps(loops, indent=1) + '\n')


if __name__ == '__main__':
    main()
