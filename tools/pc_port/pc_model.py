#!/usr/bin/env python3
"""The EE data model on a 32-bit x86 compiler (PC port phase 2), as a rewrite of preprocessed source.

The EE (R5900, as the game was compiled) is ILP32 with a 64-bit `long`: int 32, long 64, long long 64,
pointers 32, and 8-byte types 8-aligned inside structures. A 32-bit x86 GCC has a 32-bit long and,
without -malign-double, 4-aligns 8-byte members. The PC build therefore

  * compiles with -malign-double, and
  * rewrites each preprocessed unit before compiling it: the keyword `long` becomes `long long`
    (except where it already is `long long` or is `long double`), and integer literal suffixes L / UL / LU
    become LL / ULL, so `1L << 40` keeps its EE value.

Nothing in the source tree changes, so the self-contained legacy sources get the same model. PS2 builds never
see this. Used by tools/pc_port/pc_syntax.py and tools/pc_port/layout_audit.py.

    python3 tools/pc_port/pc_model.py FILE.i > FILE.pc.i     (rewrite one preprocessed file)
"""
import re, sys

TOKEN = re.compile(r'''
    (?P<ws>\s+)
  | (?P<comment>/\*.*?\*/|//[^\n]*)
  | (?P<str>"(?:[^"\\\n]|\\.)*")
  | (?P<chr>'(?:[^'\\\n]|\\.)*')
  | (?P<num>(?:0[xX][0-9a-fA-F]+|\d+\.?\d*(?:[eE][+-]?\d+)?|\.\d+(?:[eE][+-]?\d+)?)[a-zA-Z]*)
  | (?P<id>[A-Za-z_]\w*)
  | (?P<other>.)
''', re.S | re.X)

INT_SUFFIX = re.compile(r'^(0[xX][0-9a-fA-F]+|\d+)([uUlL]+)$')


# `typedef struct T {...} Name __attribute__((aligned(N)));` - GCC 2.9 gives the alignment to the
# structure type itself (so `struct T` members and arrays are N-aligned); modern GCC gives it only to the
# typedef name. Moving the attribute in front of the declarator gives it to the type in modern GCC too.
TYPEDEF_ALIGN = re.compile(r'\}(\s*)([A-Za-z_]\w*)(\s*)(__attribute__\s*\(\(\s*aligned\s*\(\s*\d+\s*\)\s*\)\))(\s*;)')


# `typedef T Name[N]... __attribute__((aligned(A)));` - GCC 2.9 sets the alignment on the shared array type
# T[N]... itself, so every T[N]... declared *after* it in the unit is A-aligned too (a later `float p[4]`
# member, and `float m[4][4]`, whose element is float[4]). Modern GCC aligns only the typedef. The PC
# rewrite gives later array declarations of such a type the alignment explicitly.
ARRAY_TYPEDEF = re.compile(r'\btypedef\s+((?:unsigned\s+|signed\s+)?[A-Za-z_]\w*)\s+[A-Za-z_]\w*\s*((?:\[\s*\d+\s*\]\s*)+)'
                           r'__attribute__\s*\(\(\s*aligned\s*\(\s*(\d+)\s*\)\s*\)\)\s*;')
ARRAY_DECL = re.compile(r'(?<![\w.>])((?:unsigned\s+|signed\s+)?[A-Za-z_]\w*)\s+'
                        r'((?:[A-Za-z_]\w*\s*(?:\[\s*\d+\s*\]\s*)+,\s*)*[A-Za-z_]\w*\s*(?:\[\s*\d+\s*\]\s*)+);')
DECLARATOR = re.compile(r'([A-Za-z_]\w*)\s*((?:\[\s*\d+\s*\]\s*)+)')


def dims(s):
    return tuple(int(x) for x in re.findall(r'\d+', s))


def align_array_types(text):
    """Apply GCC 2.9's aligned-array-typedef rule to the declarations that follow each such typedef."""
    out, pos, rules = [], 0, []
    events = sorted([(m.start(), 'typedef', m) for m in ARRAY_TYPEDEF.finditer(text)] +
                    [(m.start(), 'decl', m) for m in ARRAY_DECL.finditer(text)], key=lambda e: e[0])
    for start, kind, m in events:
        if start < pos:
            continue
        if kind == 'typedef':
            rules.append((re.sub(r'\s+', ' ', m.group(1)), dims(m.group(2)), int(m.group(3))))
            continue
        if not rules:
            continue
        base = re.sub(r'\s+', ' ', m.group(1))
        if base in ('typedef', 'return', 'struct', 'union', 'enum', 'sizeof'):
            continue
        parts = []
        changed = False
        for d in DECLARATOR.finditer(m.group(2)):
            dd = dims(d.group(2))
            align = max([a for b, t, a in rules if b == base and dd[len(dd) - len(t):] == t] or [0])
            if align:
                parts.append('%s%s __attribute__((aligned(%d)))' % (d.group(1), d.group(2).rstrip(), align))
                changed = True
            else:
                parts.append(d.group(0).rstrip())
        if not changed:
            continue
        out.append(text[pos:m.start(2)])
        out.append(', '.join(parts) + ';')
        pos = m.end()
    out.append(text[pos:])
    return ''.join(out)


def compiler_of(args):
    """The EE frontend a unit builds with (compile.py's --compiler-version; its default is 2.9-ee-991111)."""
    args = list(args or [])
    for i, a in enumerate(args):
        if a == '--compiler-version' and i + 1 < len(args):
            return args[i + 1]
        if a.startswith('--compiler-version='):
            return a.split('=', 1)[1]
    return '2.9-ee-991111'


def array_typedef_quirk(compiler):
    """The aligned-array-typedef rule exists in the 2.9-ee-990721 frontends and was fixed in 991111 (measured)."""
    return compiler.startswith('2.9-ee-990721')


# C++ `bool` is 4 bytes and 4-aligned in EE GCC 2.9 (measured: a struct of char[0x80b0] and one bool is 0x80b4
# bytes there). Each `bool name;` declaration keeps the native type but takes a 4-aligned slot of four bytes:
# the value is the low byte, as on the little-endian EE.
BOOL_DECL = re.compile(r'(?<![\w])(?<!static )(?<!extern )(?<!typedef )bool\s+([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*;')


def wide_bools(text):
    def one(m):
        names = [n.strip() for n in m.group(1).split(',')]
        return ' '.join('bool %s __attribute__((aligned(4))); char %s__dw2_boolpad[3];' % (n, n) for n in names)
    return BOOL_DECL.sub(one, text)


# `register T v asm("$N")` binds a local to an EE register: on the PC an ordinary local.
REGISTER_BINDING = re.compile(r'\s*\b(?:__asm__|asm)\s*\(\s*"\$\d+"\s*\)(?=\s*[=;,)])')


def named_anonymous_namespace(text):
    """`namespace {` -> `namespace dw2_anon_<hash> {} using namespace dw2_anon_<hash>; namespace dw2_anon_<hash> {`,
    which is how the standard defines an unnamed namespace, with the unique name spelled out. GCC 2.9 gave
    anonymous-namespace members external names (`InitOpening__16_GLOBAL_$N$g_padv`) that other files call; modern
    C++ makes them internal and drops the ones the file itself does not use. A per-file name keeps them external
    and apart; gcc2_demangle.normalize reads `dw2_anon_<hash>::` as the anonymous namespace when pairing names."""
    import hashlib
    # (the tag is the unit's file name hashed, not its text: the text differs between the compilers of one program,
    # Linux's gcc and MinGW's (__UINTPTR_TYPE__ is `long unsigned int` on one x86-64 and `long long unsigned int` on
    # the other), and between checkouts (the line markers' paths), and the Windows program renames its objects'
    # names by the Linux program's)
    m = re.match(r'\s*#\s*\d+\s+"([^"]*)"', text)
    key = m.group(1).replace('\\', '/').rsplit('/', 1)[-1] if m else text
    tag = 'dw2_anon_' + hashlib.sha1(key.encode('latin1', 'replace')).hexdigest()[:10]
    return re.sub(r'\bnamespace(\s*)\{', 'namespace %s {} using namespace %s; namespace %s {' % (tag, tag, tag), text)


def rewrite(text, compiler='2.9-ee-991111', cxx=False):
    """compiler: the unit's EE frontend, which decides whether the aligned-array-typedef rule applies;
    cxx: the unit is C++ (4-byte bool)."""
    text = TYPEDEF_ALIGN.sub(r'}\1\4 \2\3\5', text)
    text = REGISTER_BINDING.sub('', text)
    if cxx:
        text = wide_bools(text)
        text = named_anonymous_namespace(text)
    if array_typedef_quirk(compiler):
        text = align_array_types(text)
    toks = [(m.lastgroup, m.group()) for m in TOKEN.finditer(text)]
    out = []
    sig = [i for i, (k, v) in enumerate(toks) if k not in ('ws', 'comment')]
    nxt = {a: b for a, b in zip(sig, sig[1:])}
    prv = {b: a for a, b in zip(sig, sig[1:])}
    for i, (k, v) in enumerate(toks):
        if k == 'id' and v == 'long':
            after = toks[nxt[i]][1] if i in nxt else ''
            before = toks[prv[i]][1] if i in prv else ''
            if after in ('long', 'double') or before == 'long':
                out.append(v)
            else:
                out.append('long long')
            continue
        if k == 'num':
            m = INT_SUFFIX.match(v)
            if m:
                s = m.group(2)
                if s.lower().count('l') == 1:
                    s = ('U' if 'u' in s.lower() else '') + 'LL'
                v = m.group(1) + s
        out.append(v)
    return ''.join(out)


if __name__ == '__main__':
    sys.stdout.write(rewrite(open(sys.argv[1], encoding='latin1').read()))
