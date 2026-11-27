#!/usr/bin/env python3
"""rtl.py DUMP [FUNC] [lo hi]: one line per insn of an RTL dump (uid, kind, compact pattern, notes)."""
import re, sys
txt = open(sys.argv[1], errors='replace').read()
func = sys.argv[2] if len(sys.argv) > 2 else None
if func:
    i = txt.rfind(';; Function ' + func + '\n')
    txt = txt[i:]
    j = txt.find('\n;; Function ', 5)
    if j > 0: txt = txt[:j]
lo = int(sys.argv[3]) if len(sys.argv) > 3 else 0
hi = int(sys.argv[4]) if len(sys.argv) > 4 else 10**9
def parse(s, i):
    # returns (tree, next index); tree = list or atom
    while s[i].isspace(): i += 1
    if s[i] == '(':
        i += 1; items = []
        while True:
            while s[i].isspace(): i += 1
            if s[i] == ')': return items, i + 1
            t, i = parse(s, i); items.append(t)
    if s[i] == '[':
        i += 1; items = ['[']
        while True:
            while s[i].isspace(): i += 1
            if s[i] == ']': return items, i + 1
            t, i = parse(s, i); items.append(t)
    if s[i] == '"':
        j = s.index('"', i + 1); return s[i:j + 1], j + 1
    j = i
    while not s[j].isspace() and s[j] not in '()[]': j += 1
    return s[i:j], j
HARD = {str(i): n for i, n in enumerate('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split())}
def sh(t):
    if isinstance(t, str): return t
    if not t: return '()'
    h = t[0] if isinstance(t[0], str) else ''
    op = h.split(':')[0].split('/')[0]
    if op == 'reg':
        n = t[1]; return HARD.get(n, 'r' + n) if int(n) < 76 or True and n in HARD else 'r' + n
    if op == 'const_int': return t[1]
    if op == 'symbol_ref':
        x = t[1]
        while isinstance(x, list): x = x[0]
        return x.strip('"')
    if op == 'label_ref': return 'L' + str(t[1])
    if op == 'mem': return ('M/v' if '/v' in h else 'M') + '[' + sh(t[1]) + ']'
    if op == 'set': return sh(t[1]) + ' = ' + sh(t[2])
    if op in ('plus',): return sh(t[1]) + '+' + sh(t[2])
    if op == 'const': return sh(t[1])
    if op == 'high': return 'hi(' + sh(t[1]) + ')'
    if op == 'lo_sum': return 'lo(' + sh(t[1]) + ',' + sh(t[2]) + ')'
    if op == 'call': return 'call ' + sh(t[1])
    if op == 'if_then_else': return 'if ' + sh(t[1]) + ' goto ' + sh(t[2]) + ' else ' + sh(t[3])
    if op in ('parallel', 'sequence'): return ' ; '.join(sh(x) for x in t[1][1:])
    if op == '[': return ' ; '.join(sh(x) for x in t[1:])
    if op in ('clobber', 'use'): return op + ' ' + sh(t[1])
    return op + '(' + ','.join(sh(x) for x in t[1:] if not (isinstance(x, str) and x.isdigit() and False)) + ')'
def notes(t):
    out = []
    def walk(x):
        if isinstance(x, list) and x and isinstance(x[0], str) and x[0].startswith('expr_list:REG_'):
            out.append(x[0].split('REG_')[1][:5] + ' ' + sh(x[1])); 
            if len(x) > 2: walk(x[2])
    walk(t)
    return out
for m in re.finditer(r'^\((insn|jump_insn|call_insn|code_label|barrier|note)(/\w)* (\d+) ', txt, re.M):
    t, _ = parse(txt, m.start())
    kind = t[0].split('/')[0]; uid = int(t[1])
    if kind == 'code_label': print(f'L{uid}:'); continue
    if kind == 'barrier': print('   ---'); continue
    if kind == 'note':
        s = ' '.join(x for x in t[4:] if isinstance(x, str))
        if 'BASIC_BLOCK' in s or 'LOOP' in s: print(f'   ;; {s}')
        continue
    if not (lo <= uid <= hi) and (len(sys.argv) > 3): continue
    pat = t[4]
    extra = t[-1] if isinstance(t[-1], list) else []
    ns = notes(extra) if extra and isinstance(extra[0], str) and extra[0].startswith('expr_list') else []
    print(f'{uid:5d} {kind[0]} {sh(pat)[:150]}' + ('   {' + '; '.join(ns)[:90] + '}' if ns else ''))
