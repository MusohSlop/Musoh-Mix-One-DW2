#!/usr/bin/env python3
"""Generate port/include/ee_macros_pc.h, the PC branch of include/ee_macros.h.

    python3 tools/pc_port/ee_macros_pc.py [--check]

include/ee_macros.h models EE / VU0 instruction sequences as GCC inline assembly. This tool copies
the header and replaces every `__asm__` statement by C that performs the same instructions, in the
same order, on the VU0/EE state of port/include/dw2_vu0.h. Everything else (signatures, C around
the asm, the conditional blocks) is kept, so each primitive keeps its name and calling convention.
Function-defining macros that the header instantiates and then #undefs are expanded first, and the
string macros (EE_VSQRT_Q_VF*X) are substituted. Register bindings in declarations
(`register T v __asm__("$8")`) are dropped. An instruction the translator does not know is an error,
never silently skipped. --check only reports whether the generated file is current.
"""
import argparse, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'include/ee_macros.h'
OUT = ROOT / 'port/include/ee_macros_pc.h'


class Error(Exception):
    pass


# ---------------------------------------------------------------- text helpers

def strip_comments(t):
    out, i, n = [], 0, len(t)
    while i < n:
        if t.startswith('/*', i):
            j = t.index('*/', i + 2)
            out.append(' ' * 0 + ('\n' * t[i:j].count('\n')))
            i = j + 2
        elif t.startswith('//', i):
            j = t.find('\n', i)
            i = n if j < 0 else j
        elif t[i] == '"':
            j = i + 1
            while t[j] != '"':
                j += 2 if t[j] == '\\' else 1
            out.append(t[i:j + 1])
            i = j + 1
        else:
            out.append(t[i])
            i += 1
    return ''.join(out)


def logical_lines(t):
    """Lines with backslash continuations joined (keeps #define bodies on one line)."""
    return re.sub(r'\\\n', ' ', t).split('\n')


def balanced(t, i):
    """t[i] == '('; return index just past the matching ')' (strings respected)."""
    depth = 0
    while i < len(t):
        c = t[i]
        if c == '"':
            i += 1
            while t[i] != '"':
                i += 2 if t[i] == '\\' else 1
        elif c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    raise Error('unbalanced parentheses')


def split_top(s, sep):
    parts, depth, cur, i = [], 0, [], 0
    while i < len(s):
        c = s[i]
        if c == '"':
            j = i + 1
            while s[j] != '"':
                j += 2 if s[j] == '\\' else 1
            cur.append(s[i:j + 1])
            i = j + 1
            continue
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
        if c == sep and depth == 0:
            parts.append(''.join(cur))
            cur = []
        else:
            cur.append(c)
        i += 1
    parts.append(''.join(cur))
    return parts


def unescape(s):
    return s.encode('latin1').decode('unicode_escape')


def expand_function_macros(lines):
    """Expand macros that the header defines, instantiates at top level and then #undefs."""
    undef = {m.group(1) for l in lines for m in [re.match(r'\s*#\s*undef\s+(\w+)', l)] if m}
    defs, out = {}, []
    for l in lines:
        m = re.match(r'\s*#\s*define\s+(\w+)\(([^)]*)\)\s*(.*)$', l)
        if m and m.group(1) in undef:
            defs[m.group(1)] = ([p.strip() for p in m.group(2).split(',')], m.group(3))
            continue
        m = re.match(r'\s*#\s*undef\s+(\w+)', l)
        if m and m.group(1) in defs:
            continue
        m = re.match(r'\s*(\w+)\((.*)\)\s*;?\s*$', l)
        if m and m.group(1) in defs:
            params, body = defs[m.group(1)]
            args = [a.strip() for a in split_top(m.group(2), ',')]
            text = body
            for p, a in zip(params, args):
                text = re.sub(r'(?<![\w#])%s(?!\w)' % re.escape(p), a.replace('\\', '\\\\'), text)
            out.append(text)
            continue
        out.append(l)
    return out


def substitute_string_macros(lines):
    consts, out = {}, []
    for l in lines:
        m = re.match(r'\s*#\s*define\s+(\w+)\s+("(?:[^"\\]|\\.)*")\s*$', l)
        if m:
            consts[m.group(1)] = m.group(2)
            continue
        out.append(l)
    text = '\n'.join(out)
    for k, v in consts.items():
        text = re.sub(r'\b%s\b' % k, v.replace('\\', '\\\\'), text)
    return text


# ---------------------------------------------------------------- asm parsing

class Operand:
    def __init__(self, index, constraint, expr, output):
        self.index, self.constraint, self.expr, self.output = index, constraint, expr.strip(), output
        self.kind = None        # 'gpr', 'q128', 'float', 'mem', 'imm', 'lo', 'hi'


def parse_operands(part, output, start):
    ops = []
    for piece in split_top(part, ','):
        piece = piece.strip()
        if not piece:
            continue
        m = re.match(r'("(?:[^"\\]|\\.)*")\s*\((.*)\)\s*$', piece, re.S)
        if not m:
            raise Error('cannot parse operand ' + piece)
        ops.append(Operand(start + len(ops), unescape(m.group(1)[1:-1]), m.group(2), output))
    return ops


def parse_template(part):
    """Template pieces: string literals concatenated; `#param` (stringified macro parameter) becomes
    the marker {param}; a bare identifier (a macro parameter holding a string) becomes {=ident}."""
    text, i, s = [], 0, part.strip()
    while i < len(s):
        c = s[i]
        if c.isspace():
            i += 1
        elif c == '"':
            j = i + 1
            while s[j] != '"':
                j += 2 if s[j] == '\\' else 1
            text.append(unescape(s[i + 1:j]))
            i = j + 1
        elif c == '#':
            m = re.match(r'#\s*(\w+)', s[i:])
            text.append('{%s}' % m.group(1))
            i += m.end()
        else:
            m = re.match(r'\w+', s[i:])
            if not m:
                raise Error('cannot parse template near ' + s[i:i + 20])
            text.append('{=%s}' % m.group(0))
            i += m.end()
    return ''.join(text)


# ---------------------------------------------------------------- translation

MASKS = {'x': 8, 'y': 4, 'z': 2, 'w': 1}
FMAC = [('madda', 'DW2_VU_MADD', True), ('msuba', 'DW2_VU_MSUB', True), ('mula', 'DW2_VU_MUL', True),
        ('adda', 'DW2_VU_ADD', True), ('suba', 'DW2_VU_SUB', True), ('madd', 'DW2_VU_MADD', False),
        ('msub', 'DW2_VU_MSUB', False), ('mul', 'DW2_VU_MUL', False), ('add', 'DW2_VU_ADD', False),
        ('sub', 'DW2_VU_SUB', False), ('max', 'DW2_VU_MAX', False), ('mini', 'DW2_VU_MINI', False)]
BC = {'': 'DW2_BC_VEC', 'x': 'DW2_BC_X', 'y': 'DW2_BC_Y', 'z': 'DW2_BC_Z', 'w': 'DW2_BC_W', 'q': 'DW2_BC_Q', 'i': 'DW2_BC_I'}
LANE = {'x': 0, 'y': 1, 'z': 2, 'w': 3}


def mask_of(s):
    return sum(MASKS[c] for c in s)


class Translator:
    def __init__(self, ops):
        self.ops = {o.index: o for o in ops}
        self.code = []

    # operand / register references
    def param(self, name):
        return '(%s)' % name

    def vf(self, tok):
        """VF register number from vfN / $vfN, a {param} marker or a {=param} string marker."""
        tok = tok.strip().lstrip('$')
        m = re.match(r'vf(\d+)([xyzw]?)$', tok)
        if m:
            return m.group(1), m.group(2)
        m = re.match(r'vf\{(\w+)\}([xyzw]?)$', tok)
        if m:
            return self.param(m.group(1)), m.group(2)
        raise Error('expected a VF register, got ' + tok)

    def vi(self, tok):
        tok = tok.strip().lstrip('$')
        m = re.match(r'(?:vi)?(\d+)$', tok)
        if m:
            return m.group(1)
        m = re.match(r'vi\{(\w+)\}$', tok)
        if m:
            return self.param(m.group(1))
        raise Error('expected a VI register, got ' + tok)

    def opnd(self, tok):
        m = re.match(r'%(\d+)$', tok.strip())
        if not m:
            return None
        return self.ops[int(m.group(1))]

    def addr(self, tok):
        tok = tok.strip()
        m = re.match(r'(.*)\(\s*%(\d+)\s*\)$', tok)
        if m:
            off = m.group(1).strip() or '0'
            off = re.sub(r'\{(\w+)\}', r'(\1)', off)
            o = self.ops[int(m.group(2))]
            return '((char *)op%d + (%s))' % (o.index, off)
        o = self.opnd(tok)
        if o is not None and o.kind == 'mem':
            return 'op%d' % o.index
        raise Error('cannot form an address from ' + tok)

    def gpr32(self, tok):
        """32-bit value of a GPR operand or fixed register."""
        tok = tok.strip()
        o = self.opnd(tok)
        if o is not None:
            if o.kind == 'q128':
                return 'op%d.u[0]' % o.index
            return '(unsigned int)op%d' % o.index
        m = re.match(r'\$(\d+)$', tok)
        if m:
            return 'dw2_vu0.gpr[%s].u[0]' % m.group(1)
        raise Error('expected a GPR, got ' + tok)

    def set_gpr32(self, tok, value):
        tok = tok.strip()
        o = self.opnd(tok)
        if o is not None:
            if o.kind == 'q128':
                return 'op%d.u[0] = (%s); op%d.u[1] = (op%d.u[0] & 0x80000000u) ? 0xffffffffu : 0;' % (o.index, value, o.index, o.index)
            return 'op%d = (%s);' % (o.index, value)
        m = re.match(r'\$(\d+)$', tok)
        if m:
            return 'dw2_gpr_set32(%s, %s);' % (m.group(1), value)
        raise Error('expected a GPR, got ' + tok)

    def q128(self, tok):
        tok = tok.strip()
        o = self.opnd(tok)
        if o is not None:
            if o.kind != 'q128':
                raise Error('operand %%%d used as a 128-bit register' % o.index)
            return 'op%d' % o.index
        m = re.match(r'\$(\d+)$', tok)
        if m:
            return 'dw2_vu0.gpr[%s]' % m.group(1)
        raise Error('expected a GPR, got ' + tok)

    def fpr(self, tok):
        o = self.opnd(tok)
        if o is None or o.kind != 'float':
            raise Error('expected an FPR operand, got ' + tok)
        return 'op%d' % o.index

    def imm(self, tok):
        tok = tok.strip()
        o = self.opnd(tok)
        if o is not None:
            return '(op%d)' % o.index
        return '(%s)' % re.sub(r'\{(\w+)\}', r'(\1)', tok)

    def emit(self, line):
        self.code.append(line)

    def instruction(self, ins):
        ins = ins.strip()
        m = re.match(r'(\.?[a-z][a-z0-9.]*)\s*(.*)$', ins)
        if not m:
            raise Error('cannot parse instruction: ' + ins)
        mn, rest = m.group(1), m.group(2)
        if mn == '.word':
            rest = rest.split('#')[0]
        args = [a.strip() for a in split_top(rest, ',')] if rest else []
        if mn in ('vnop', 'vwaitq', 'nop', 'sync', 'sync.p'):
            return
        if mn == 'lqc2':
            r, _ = self.vf(args[0])
            return self.emit('dw2_vf_load(%s, %s);' % (r, self.addr(args[1])))
        if mn == 'sqc2':
            r, _ = self.vf(args[0])
            return self.emit('dw2_vf_store(%s, %s);' % (r, self.addr(args[1])))
        if mn == 'lq':
            return self.emit('__builtin_memcpy(&%s, %s, 16);' % (self.q128(args[0]), self.addr(args[1])))
        if mn == 'sq':
            return self.emit('__builtin_memcpy(%s, &%s, 16);' % (self.addr(args[1]), self.q128(args[0])))
        if mn == 'mfc1':
            return self.emit(self.set_gpr32(args[0], 'dw2_fbits(%s)' % self.fpr(args[1])))
        if mn == 'mtc1':
            return self.emit('%s = dw2_bitsf(%s);' % (self.fpr(args[1]), self.gpr32(args[0])))
        if mn == 'qmtc2':
            r, _ = self.vf(args[1])
            return self.emit('dw2_qmtc2(%s, &%s);' % (r, self.q128(args[0])))
        if mn in ('qmfc2', 'qmfc2.i'):
            r, _ = self.vf(args[1])
            return self.emit('%s = dw2_qmfc2(%s);' % (self.q128(args[0]), r))
        if mn == 'cfc2':
            return self.emit(self.set_gpr32(args[0], 'dw2_cfc2(%s)' % self.vi(args[1])))
        if mn == 'ctc2':
            return self.emit('dw2_ctc2(%s, %s);' % (self.vi(args[1]), self.gpr32(args[0])))
        if mn == 'vcallms':
            return self.emit('DW2_TR_CALLMS(%s); dw2_vu0_callms(%s);' % (self.imm(args[0]), self.imm(args[0])))
        if mn == 'vcallmsr':
            return self.emit('DW2_TR_CALLMS(dw2_cfc2(%s) * 8); dw2_vu0_callms(dw2_cfc2(%s) * 8);' % (self.vi(args[0]), self.vi(args[0])))
        if mn == 'lui':
            return self.emit(self.set_gpr32(args[0], '(unsigned int)%s << 16' % self.imm(args[1])))
        if mn in ('ori', 'andi', 'addi', 'addiu'):
            sym = {'ori': '|', 'andi': '&', 'addi': '+', 'addiu': '+'}[mn]
            val = '%s %s (unsigned int)%s' % (self.gpr32(args[1]), sym, self.imm(args[2]))
            return self.emit(self.set_gpr32(args[0], val))
        if mn == 'and':
            return self.emit(self.set_gpr32(args[0], '%s & %s' % (self.gpr32(args[1]), self.gpr32(args[2]))))
        if mn == 'li':
            return self.emit(self.set_gpr32(args[0], '(unsigned int)%s' % self.imm(args[1])))
        if mn == 'move':
            return self.emit(self.set_gpr32(args[0], self.gpr32(args[1])))
        if mn == 'syscall':
            return self.emit('dw2_gpr_set32(2, (unsigned int)dw2_ee_syscall((int)dw2_vu0.gpr[3].u[0]));')
        if mn == 'mfc0':
            return self.emit(self.set_gpr32(args[0], 'dw2_ee_status()'))
        if mn == 'di':
            return self.emit('dw2_ee_di();')
        if mn == 'ei':
            return self.emit('dw2_ee_ei();')
        if mn == 'multu':
            return self.emit('{ unsigned long long p_ = (unsigned long long)%s * %s; dw2_vu0.lo = (unsigned int)p_; dw2_vu0.hi = (unsigned int)(p_ >> 32); }'
                             % (self.gpr32(args[0]), self.gpr32(args[1])))
        if mn == 'lwc1':
            return self.emit('__builtin_memcpy(&%s, %s, 4);' % (self.fpr(args[0]), self.addr(args[1])))
        if mn == 'swc1':
            return self.emit('__builtin_memcpy(%s, &%s, 4);' % (self.addr(args[1]), self.fpr(args[0])))
        if mn == 'div.s':
            return self.emit('%s = dw2_fpu_div(%s, %s);' % (self.fpr(args[0]), self.fpr(args[1]), self.fpr(args[2])))
        if mn == '.word':
            c = re.search(r'#\s*(.*)$', ins)
            if not c:
                raise Error('.word without the instruction it encodes: ' + ins)
            return self.instruction(c.group(1).split('(')[0])   # "# vsqrt Q, vf1x (canonical encoding)"
        if mn.startswith('v'):
            return self.vu(mn, args)
        raise Error('unknown instruction: ' + ins)

    def vu(self, mn, args):
        m = re.match(r'v([a-z0-9]+)\.([xyzw]+)$', mn)
        base, dest = (m.group(1), m.group(2)) if m else (mn[1:], 'xyzw')
        mask = mask_of(dest)
        if base in ('div', 'sqrt', 'rsqrt'):
            if base == 'sqrt':
                t, tf = self.vf(args[1])
                return self.emit('dw2_vu_sqrt(%s, %d);' % (t, LANE[tf or 'x']))
            s, sf = self.vf(args[1])
            t, tf = self.vf(args[2])
            fn = 'dw2_vu_div' if base == 'div' else 'dw2_vu_rsqrt'
            return self.emit('%s(%s, %d, %s, %d);' % (fn, s, LANE[sf or 'x'], t, LANE[tf or 'x']))
        if base == 'clipw':
            s, _ = self.vf(args[0])
            t, _ = self.vf(args[1])
            return self.emit('dw2_vu_clipw(%s, %s);' % (s, t))
        if base in ('move', 'mr32', 'abs'):
            if base == 'abs':
                d, _ = self.vf(args[0])
                s, _ = self.vf(args[1])
                return self.emit('dw2_vu_abs(%d, %s, %s);' % (mask, d, s))
            d, _ = self.vf(args[0])
            s, _ = self.vf(args[1])
            return self.emit('dw2_vu_move(%d, %s, %s, %d);' % (mask, d, s, base == 'mr32'))
        m2 = re.match(r'(ftoi|itof)(0|4|12|15)$', base)
        if m2:
            d, _ = self.vf(args[0])
            s, _ = self.vf(args[1])
            return self.emit('dw2_vu_%s(%d, %s, %s, %s);' % (m2.group(1), mask, d, s, m2.group(2)))
        if base == 'opmula':
            s, _ = self.vf(args[1])
            t, _ = self.vf(args[2])
            return self.emit('dw2_vu_opmula(%s, %s);' % (s, t))
        if base == 'opmsub':
            d, _ = self.vf(args[0])
            s, _ = self.vf(args[1])
            t, _ = self.vf(args[2])
            return self.emit('dw2_vu_opmsub(%s, %s, %s);' % (d, s, t))
        if base == 'mtir':
            s, sf = self.vf(args[1])
            return self.emit('dw2_vu_mtir(%s, %s, %d);' % (self.vi(args[0]), s, LANE[sf or 'x']))
        if base == 'iadd':
            return self.emit('dw2_vi_set(%s, dw2_vi_get(%s) + dw2_vi_get(%s));' % (self.vi(args[0]), self.vi(args[1]), self.vi(args[2])))
        if base in ('sqi', 'lqi'):
            r, _ = self.vf(args[0])
            mi = re.match(r'\(\s*(\$?vi\d+)\s*\+\+\s*\)$', args[1])
            if not mi:
                raise Error('unexpected %s address %s' % (base, args[1]))
            return self.emit('dw2_vu_%s(%d, %s, %s);' % (base, mask, r, self.vi(mi.group(1))))
        for name, op, acc in FMAC:
            mm = re.match(name + r'([xyzwqi]?)$', base)
            if not mm:
                continue
            bc = mm.group(1)
            if acc:
                if args[0].upper() != 'ACC':
                    raise Error('%s expects ACC first' % mn)
                d = 'DW2_ACC'
            else:
                d, _ = self.vf(args[0])
            s, _ = self.vf(args[1])
            if bc in ('q', 'i'):
                return self.emit('dw2_vu_fmac(%s, %d, %s, %s, 0, %s);' % (op, mask, d, s, BC[bc]))
            t, tlane = self.vf(args[2])
            if bc and tlane and tlane != bc:
                raise Error('broadcast mismatch in ' + mn)
            return self.emit('dw2_vu_fmac(%s, %d, %s, %s, %s, %s);' % (op, mask, d, s, t, BC[bc or '']))
        raise Error('unknown VU instruction: ' + mn)


def classify(ops, template):
    """Decide each operand's C type from its constraint and how the template uses it."""
    for o in ops:
        c = o.constraint.lstrip('=&+')
        if c == 'f':
            o.kind = 'float'
        elif c == 'm':
            o.kind = 'mem'
        elif c == 'i':
            o.kind = 'imm'
        elif c == 'l':
            o.kind = 'lo'
        elif c == 'h':
            o.kind = 'hi'
        else:
            o.kind = 'gpr'
    for o in ops:
        if o.kind != 'gpr':
            continue
        ref = r'%%%d\b' % o.index
        if re.search(r'\b(qmtc2|qmfc2(?:\.i)?|lq|sq)\s+' + ref, template):
            o.kind = 'q128'


def translate_asm(template, outs, ins_, tr=0):
    ops = outs + ins_
    for o in ins_:
        if o.constraint.isdigit():           # matching constraint: shares the output's location
            o.match = int(o.constraint)
    classify(ops, template)
    t = Translator(ops)
    decl, post = [], []
    for o in ops:
        if getattr(o, 'match', None) is not None:
            continue
        k, e = o.index, o.expr
        init = None
        for i2 in ins_:
            if getattr(i2, 'match', None) == k:
                init = i2.expr
        if o.kind == 'float':
            decl.append('float op%d = %s;' % (k, '(float)(%s)' % (init or e) if (not o.output or init) else '0.0f'))
            if o.output:
                post.append('(%s) = op%d;' % (e, k))
        elif o.kind == 'mem':
            decl.append('char *op%d = (char *)&(%s);' % (k, e))
        elif o.kind == 'imm':
            decl.append('long op%d = (long)(%s);' % (k, e))
        elif o.kind in ('lo', 'hi'):
            post.append('(%s) = dw2_vu0.%s;' % (e, o.kind))
        elif o.kind == 'q128':
            if o.output:
                decl.append('dw2_qword op%d;' % k)
                post.append('__builtin_memcpy(&(%s), &op%d, sizeof(%s));' % (e, k, e))
            else:
                decl.append('dw2_qword op%d; { __typeof__(%s) t_ = (%s); __builtin_memcpy(&op%d, &t_, 16); }' % (k, e, e, k))
        else:
            src = init or (None if o.output else e)
            # a register operand: GCC 2.9 moves a float there as its bits (mfc1), not as a converted value
            decl.append('unsigned long op%d = %s;' % (k, 'DW2_OP_R(%s)' % src if src else '0'))
            if o.output:
                post.append('(%s) = (__typeof__(%s))op%d;' % (e, e, k))
    body = template.replace('\\n', '\n')
    lines = [l.strip() for l in re.split(r'\n|\t', body)]
    lines = [l for l in lines if l and not l.startswith('.set')]
    # A local loop: "1:" ... "bnez %k, 1b" + one delay-slot instruction.
    if '1:' in lines:
        a = lines.index('1:')
        b = next(i for i, l in enumerate(lines) if l.startswith('bnez'))
        cond = lines[b].split()[1].rstrip(',')
        for l in lines[:a]:
            t.instruction(l)
        pre = list(t.code)
        t.code = []
        for l in lines[a + 1:b]:
            t.instruction(l)
        inner = list(t.code)
        t.code = []
        t.instruction(lines[b + 1])
        delay = list(t.code)
        t.code = []
        for l in lines[b + 2:]:
            t.instruction(l)
        tail = list(t.code)
        loop = ['for (;;) {'] + inner + ['{ int taken_ = %s != 0;' % t.gpr32(cond)] + delay + ['if (!taken_) break; } }']
        code = pre + loop + tail
    else:
        for l in lines:
            if re.match(r'\w+:$', l) or l.startswith('b'):
                raise Error('branch or label outside the supported loop form: ' + l)
            t.instruction(l)
        code = t.code
    return 'do { DW2_TR_BEGIN(%d); ' % tr + ' '.join(decl + code + post) + ' } while (0)'


ASM = re.compile(r'\b__asm__\b\s*(?:volatile\b|__volatile__\b)?\s*\(')
REGVAR = re.compile(r'\bregister\s+([^;]*?)\s*\b__asm__\s*\(\s*"\$\d+"\s*\)')
OWNER = re.compile(r'(?:static\s+__inline__[^;{}]*?\b(ee_\w+)\s*\(|#\s*define\s+(EE_\w+)\s*\()')
TRACE_NAMES = []


def convert(text):
    # `register T v __asm__("$8")` binds v to an EE register; on the PC it is an ordinary local
    # (the replayed sequence takes its address).
    text = REGVAR.sub(r'\1', text)
    out, i = [], 0
    while True:
        m = ASM.search(text, i)
        if m:   # the primitive this asm belongs to, for a DW2_VU0TRACE build's report
            owner = list(OWNER.finditer(text, 0, m.start()))
            TRACE_NAMES.append((owner[-1].group(1) or owner[-1].group(2)) if owner else '?')
        if not m:
            out.append(text[i:])
            break
        out.append(text[i:m.start()])
        end = balanced(text, m.end() - 1)
        inner = text[m.end():end - 1]
        parts = split_top(inner, ':')
        template = parse_template(parts[0])
        outs = parse_operands(parts[1], True, 0) if len(parts) > 1 else []
        ins_ = parse_operands(parts[2], False, len(outs)) if len(parts) > 2 else []
        try:
            out.append(translate_asm(template, outs, ins_, len(TRACE_NAMES) - 1))
        except Error as e:
            raise Error('%s\n  in: %s' % (e, template[:200]))
        i = end
    return ''.join(out)


def generate():
    raw = SRC.read_text(encoding='latin1')
    # Drop the PC wrapper the header carries around its PS2 text (it includes this file's output).
    pc_if = '#if DW2_PLATFORM == DW2_PLATFORM_PC'
    if pc_if in raw:
        a = raw.index('#include "platform.h"')
        b = raw.index('#else /* PS2 */', a) + len('#else /* PS2 */')
        raw = raw[:a] + raw[b:]
        raw = raw.replace('#endif /* PS2 */\n', '', 1)
    text = strip_comments(raw)
    lines = expand_function_macros(logical_lines(text))
    text = substitute_string_macros(lines)
    # The ee_u128 typedef is replaced by the PC qword type.
    text = re.sub(r'typedef\s+unsigned\s+int\s+ee_u128\s+__attribute__\s*\(\(\s*mode\s*\(\s*TI\s*\)\s*\)\)\s*;',
                  'typedef unsigned int ee_u128 __attribute__((mode(TI)));', text)
    body = convert(text)
    body = re.sub(r'\n\s*\n+', '\n\n', body)
    body = body.replace('#ifndef DW2_EE_MACROS_H', '#ifndef DW2_EE_MACROS_PC_H', 1)
    body = body.replace('#define DW2_EE_MACROS_H', '#define DW2_EE_MACROS_PC_H', 1)
    head = ('/* GENERATED by tools/pc_port/ee_macros_pc.py from include/ee_macros.h: do not edit.\n'
            '   The PC branch of the EE/VU0 primitives: each asm sequence of the PS2 header replayed on the\n'
            '   VU0/EE state of port/include/dw2_vu0.h, instruction by instruction. Included by\n'
            '   port/include/ee_macros_native.h, the PC branch of include/ee_macros.h, for the primitives\n'
            '   not yet written there in plain C. */\n'
            '#include "dw2_vu0.h"\n'
            '/* An input in a general register (constraint "r"). Where the caller hands a float, the EE compiler\n'
            '   puts its bit pattern there (the cloth collision passes interpolation factors so, to load them into\n'
            '   VU0\'s I register); a C cast would convert the value instead: 0.3 became 0. */\n'
            '#define DW2_OP_R(x) __extension__({ __typeof__((x) + 0) dw2_ov_ = (x); unsigned int dw2_ob_ = 0; \\\n'
            '    __builtin_memcpy(&dw2_ob_, &dw2_ov_, sizeof dw2_ov_ < 4 ? sizeof dw2_ov_ : 4); \\\n'
            '    __builtin_classify_type(dw2_ov_) == 8 ? (unsigned long)dw2_ob_ : (unsigned long)(dw2_ov_); })\n')
    tail = ('\n/* DW2_VU0TRACE (port/include/dw2_vu0.h): the primitive of each DW2_TR_BEGIN id */\n'
            '#define DW2_TR_NAMES "%s"\n' % ' '.join(TRACE_NAMES))
    return head + body.strip() + '\n' + tail


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    try:
        text = generate()
    except Error as e:
        print('error:', e)
        return 2
    if a.check:
        ok = OUT.exists() and OUT.read_text(encoding='latin1') == text
        print('current' if ok else 'stale')
        return 0 if ok else 1
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(text, encoding='latin1', newline='\n')
    print('wrote', OUT.relative_to(ROOT), len(text.splitlines()), 'lines')
    return 0


if __name__ == '__main__':
    sys.exit(main())
