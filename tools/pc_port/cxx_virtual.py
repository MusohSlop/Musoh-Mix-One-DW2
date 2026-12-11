#!/usr/bin/env python3
"""GCC 2.9's C++ object model on a modern compiler (PC port), as a rewrite of preprocessed C++ source.

The game's C++ (the attract opening's engine: scenes, models, cloth, effects) was compiled by GCC 2.9, and the
matched sources reproduce its object model in three ways at once (docs/pc_port/cxx_abi.md): C units that store
and read vtable pointers by hand, per-file "view" classes whose padding encodes the PS2 offsets, and the vtables
themselves, `_vt$<class>`, as data: arrays of 8-byte entries {short delta, short index, function}, entry 0 the
type-info function, entries 1.. the virtual functions in declaration order (a destructor is one entry). The
pointer to that table sits *after* the data members of the class that first declares a virtual function.

A modern compiler puts its own vtable pointer at offset 0 and reads its own table format, so every source that
says `virtual` would disagree with the rest of the program. This module rewrites such a unit, after
preprocessing, so that the compiler sees no virtual functions at all:

  * the class that first declares a virtual function gets a last member `__vptr` (GCC 2.9's place for it);
  * a class derived from a polymorphic one starts its own members at the base's full size (a zero-length member
    aligned as the base: GCC 2.9 never puts members in a base's tail padding, the modern ABI does);
  * `virtual R f(args);` becomes an inline `R f(args)` that calls entry k of the object's table with the entry's
    `this` adjustment, unless this unit defines `Class::f` itself or the declaration has a body: then only the
    keyword goes, and calls in this unit reach that definition directly;
  * a destructor only loses the keyword (a GCC 2.9 destructor is called directly for automatic objects and base
    parts), and `delete p` goes through the table, see DELETE below;
  * every constructor and destructor of a polymorphic class that this unit defines first stores the class's
    `_vt$` table in `__vptr`, as GCC 2.9's do.

The game's sources are not changed and PS2 builds never see this. Used by tools/pc_port/pc_syntax.py.

    python3 tools/pc_port/cxx_virtual.py FILE.ii > FILE.pc.ii     (rewrite one preprocessed file)
    python3 tools/pc_port/cxx_virtual.py --report FILE.ii         (the classes and slots found)

DELETE: `delete p` where p's class has a virtual destructor is what GCC 2.9 makes of it: if p is not null, the
destructor entry of the object's own table is called with the entry's `this` adjustment and 3 (destroy, then free
the object). Every class with a virtual destructor in its table gets a member `__dw2_delete` that does this, and
every `delete EXPR` of a rewritten unit becomes `__dw2_del(EXPR)`, which picks that member where the pointer's
class has one and is a plain `delete` otherwise (the choice is the compiler's, by type: a template like
`DeleteAll<T, N>` deletes model data, which has no table, and scene objects, which have). Until 2026-11-30 a
`delete` ran the destructor of the pointer's static type: the opening deletes its models and cloth through
`CBaseObj *` and `CClothObj *`, so only the base's destructor ran and everything the objects owned stayed
allocated.

A class in a namespace has the namespace in its table's name (`_vt$Q22FU5CFile`).
"""
import os
import re
import sys

TOKEN = re.compile(r'''
    (?P<pp>(?m:^[ \t]*\#[^\n]*))
  | (?P<ws>\s+)
  | (?P<str>"(?:[^"\\\n]|\\.)*")
  | (?P<chr>'(?:[^'\\\n]|\\.)*')
  | (?P<num>(?:0[xX][0-9a-fA-F]+|\d+\.?\d*(?:[eE][+-]?\d+)?|\.\d+(?:[eE][+-]?\d+)?)[a-zA-Z]*)
  | (?P<id>[A-Za-z_$][\w$]*)
  | (?P<op>::|->|.)
''', re.S | re.X)

BUILTIN = {'int', 'short', 'char', 'long', 'float', 'double', 'unsigned', 'signed', 'bool', 'void', 'wchar_t'}
QUAL = {'const', 'volatile', 'register', 'struct', 'class', 'enum', 'union', 'typename'}
ACCESS = {'public', 'private', 'protected', 'virtual'}
PRELUDE = 'struct __dw2_vte { short delta, index; void *fn; };\n'
# (C++98: the units are compiled as gnu++98. A class has the member exactly when its own definition was given one,
# so the test names the member through the class itself.)
DELETE = (
    'template <class __dw2_T> struct __dw2_has_vdel {\n'
    '    template <class __dw2_U, void (__dw2_U::*)() const> struct __dw2_chk {};\n'
    '    template <class __dw2_U> static char __dw2_test(__dw2_chk<__dw2_U, &__dw2_U::__dw2_delete> *);\n'
    '    template <class __dw2_U> static char (&__dw2_test(...))[2];\n'
    '    enum { value = sizeof(__dw2_test<__dw2_T>(0)) == 1 };\n'
    '};\n'
    'template <bool> struct __dw2_del_sel { template <class __dw2_T> static void del(__dw2_T *__dw2_p) { delete __dw2_p; } };\n'
    'template <> struct __dw2_del_sel<true> { template <class __dw2_T> static void del(__dw2_T *__dw2_p) '
    '{ if (__dw2_p) __dw2_p->__dw2_delete(); } };\n'
    'template <class __dw2_T> inline void __dw2_del(__dw2_T *__dw2_p) '
    '{ __dw2_del_sel<__dw2_has_vdel<__dw2_T>::value>::del(__dw2_p); }\n')
VDELETE = (' public: void __dw2_delete() const { typedef void (*__dw2_df)(void *, int); '
           'const struct __dw2_vte *__dw2_e = &this->__vptr[%d]; '
           '((__dw2_df)__dw2_e->fn)((char *)this + __dw2_e->delta, 3); } ')


class Unit:
    def __init__(self, text):
        self.tok = [(m.lastgroup, m.group()) for m in TOKEN.finditer(text)]
        self.sig = [i for i, (k, t) in enumerate(self.tok) if k not in ('ws', 'pp')]
        self.pos = {i: n for n, i in enumerate(self.sig)}       # token index -> index in sig
        self.match = {}
        stack = []
        pairs = {'}': '{', ')': '(', ']': '['}
        for i in self.sig:
            k, t = self.tok[i]
            if k != 'op':
                continue
            if t in '{([':
                stack.append(i)
            elif t in pairs:
                # tolerate a stray closer rather than fail on odd input
                while stack and self.tok[stack[-1]][1] != pairs[t]:
                    stack.pop()
                if stack:
                    o = stack.pop()
                    self.match[o] = i
                    self.match[i] = o
        self.replace = {}          # token index -> (end index exclusive, text)
        self.before = {}           # token index -> text inserted before it
        self.after = {}            # token index -> text inserted after it
        self.vtables = {}          # alias -> symbol

    def t(self, i):
        return self.tok[i][1]

    def nxt(self, i, n=1):
        """the n-th significant token after token index i (None past the end)"""
        p = self.pos[i] + n
        return self.sig[p] if 0 <= p < len(self.sig) else None

    def text(self, a, b):
        """source text of the tokens a..b-1, white space collapsed"""
        return re.sub(r'\s+', ' ', ''.join(t for k, t in self.tok[a:b] if k != 'pp')).strip()

    def out(self):
        res, i, n = [], 0, len(self.tok)
        while i < n:
            if i in self.before:
                res.append(self.before[i])
            if i in self.replace:
                end, new = self.replace[i]
                res.append(new)
                # keep the line markers and line count of what is replaced
                res.append(''.join(t if k == 'pp' else '\n' * t.count('\n') for k, t in self.tok[i:end] if k in ('pp', 'ws')))
                for j in range(i, end):
                    if j in self.after:
                        res.append(self.after[j])
                i = end
                continue
            res.append(self.tok[i][1])
            if i in self.after:
                res.append(self.after[i])
            i += 1
        return ''.join(res)


def split_params(u, lp, rp):
    """the parameters between the parentheses at lp and rp: a list of token-index ranges (a, b)"""
    parts, start, i = [], u.nxt(lp), u.nxt(lp)
    if i == rp:
        return []
    while i is not None and i < rp:
        t = u.t(i)
        if t in '([{' and u.tok[i][0] == 'op' and i in u.match:
            i = u.nxt(u.match[i])
            continue
        if t == ',' and u.tok[i][0] == 'op':
            parts.append((start, i))
            start = u.nxt(i)
        i = u.nxt(i)
    parts.append((start, rp))
    if len(parts) == 1 and u.text(*parts[0]) in ('void', ''):
        return []
    return parts


def name_param(u, a, b, n):
    """(declaration with a name, the name, the type alone) of the parameter in tokens a..b-1"""
    toks = [(k, t) for k, t in u.tok[a:b] if k not in ('ws', 'pp')]
    # a default argument does not belong in a function pointer type
    for j, (k, t) in enumerate(toks):
        if t == '=' and k == 'op':
            toks = toks[:j]
            break
    texts = [t for k, t in toks]
    name = '__a%d' % n
    # (*name)[..] or (*)[..]: a pointer to array or function
    for j in range(len(toks) - 1):
        if texts[j] == '(' and texts[j + 1] in ('*', '&'):
            if j + 2 < len(toks) and toks[j + 2][0] == 'id':
                return ' '.join(texts), texts[j + 2], ' '.join(texts[:j + 2] + texts[j + 3:])
            return ' '.join(texts[:j + 2] + [name] + texts[j + 2:]), name, ' '.join(texts)
    # trailing array bounds: T name[4]
    end = len(toks)
    while end and texts[end - 1] == ']':
        end = max(j for j in range(end) if texts[j] == '[')
    last = toks[end - 1] if end else None
    types_before = [t for k, t in toks[:end - 1] if k == 'id' and t not in QUAL]
    if last and last[0] == 'id' and last[1] not in BUILTIN and last[1] not in QUAL and types_before:
        return ' '.join(texts), last[1], ' '.join(texts[:end - 1] + texts[end:])
    return ' '.join(texts[:end] + [name] + texts[end:]), name, ' '.join(texts)


def gcc2_class(names):
    """GCC 2.9's mangled name of a (nested) class: 8CScene00, Q29CClothObj10CClothPrim"""
    one = ''.join('%d%s' % (len(n), n) for n in names)
    return one if len(names) == 1 else 'Q%d%s' % (len(names), one)


def find_classes(u):
    """class definitions in source order: dicts with name, bases, the body's braces, the enclosing classes"""
    out = []
    for i in u.sig:
        if u.tok[i][0] != 'id' or u.t(i) not in ('class', 'struct'):
            continue
        j = u.nxt(i)
        while j is not None and u.t(j) == '__attribute__':
            j = u.nxt(u.match.get(u.nxt(j), u.nxt(j)))
        if j is None or u.tok[j][0] != 'id':
            continue
        k = u.nxt(j)
        if k is None:
            continue
        bases, text = [], []
        if u.t(k) == ':' and u.tok[k][0] == 'op':
            m = u.nxt(k)
            cur, cur_text = [], []
            ok = False
            while m is not None:
                t = u.t(m)
                if t == '{':
                    ok = True
                    break
                if t in (';', '(', ')', '=', '}'):
                    break
                if t == ',':
                    bases.append(cur)
                    text.append(' '.join(cur_text))
                    cur, cur_text = [], []
                elif t == '<' and u.nxt(m) is not None:      # template arguments: skip to the closing angle
                    depth = 1
                    cur_text.append(t)
                    while depth and u.nxt(m) is not None:
                        m = u.nxt(m)
                        depth += {'<': 1, '>': -1}.get(u.t(m), 0)
                        cur_text.append(u.t(m))
                elif t not in ACCESS:
                    if u.tok[m][0] == 'id':
                        cur.append(t)
                    cur_text.append(t)
                m = u.nxt(m)
            if not ok:
                continue
            bases.append(cur)
            text.append(' '.join(cur_text))
            k = m
        if u.t(k) != '{' or k not in u.match:
            continue
        out.append({'name': u.t(j), 'bases': [b[-1] for b in bases if b], 'base_text': [x for x in text if x],
                    'open': k, 'close': u.match[k], 'kw': i})
    spaces = []                 # named namespaces: (open, close, name)
    for i in u.sig:
        if u.tok[i][0] == 'id' and u.t(i) == 'namespace':
            j = u.nxt(i)
            k = u.nxt(j) if j is not None else None
            if j is not None and k is not None and u.tok[j][0] == 'id' and u.t(k) == '{' and k in u.match:
                spaces.append((k, u.match[k], u.t(j)))
    for c in out:
        around = [(o['open'], o['name']) for o in out if o['open'] < c['open'] and o['close'] > c['close']]
        around += [(a, n) for a, b, n in spaces if a < c['open'] and b > c['close']]
        c['outer'] = [n for a, n in sorted(around)]
    return out


def members(u, c):
    """significant token indices at depth 0 of the class body (nested braces, parentheses and brackets skipped)"""
    i = u.nxt(c['open'])
    while i is not None and i < c['close']:
        yield i
        if u.tok[i][0] == 'op' and u.t(i) in '{([' and i in u.match:
            i = u.nxt(u.match[i])
        else:
            i = u.nxt(i)


def defined_here(u, cls, name):
    """does the unit define cls::name out of class?"""
    for i in u.sig:
        if u.t(i) != cls or u.tok[i][0] != 'id':
            continue
        a, b, c = u.nxt(i), u.nxt(i, 2), u.nxt(i, 3)
        if a is None or b is None or c is None or u.t(a) != '::' or u.t(b) != name or u.t(c) != '(' or c not in u.match:
            continue
        e = u.nxt(u.match[c])
        while e is not None and u.t(e) in ('const', 'throw'):
            e = u.nxt(e)
            if e is not None and u.t(e) == '(' and e in u.match:
                e = u.nxt(u.match[e])
        if e is not None and u.t(e) == '{':
            return True
    return False


def body_open(u, rp):
    """the opening brace of a function body after its parameter list's ')', past a constructor's initialisers;
    None for a declaration"""
    e = u.nxt(rp)
    while e is not None and u.t(e) in ('const', 'throw', '__attribute__'):
        e = u.nxt(e)
        if e is not None and u.t(e) == '(' and e in u.match:
            e = u.nxt(u.match[e])
    if e is None:
        return None
    if u.t(e) == '{':
        return e
    if u.t(e) == ':' and u.tok[e][0] == 'op':
        e = u.nxt(e)
        while e is not None and u.t(e) not in ('{', ';'):
            e = u.nxt(u.match[e]) if u.t(e) == '(' and e in u.match else u.nxt(e)
        return e if e is not None and u.t(e) == '{' else None
    return None


def rewrite(text, report=None):
    if not re.search(r'\bvirtual\b', text):
        return text
    u = Unit(text)
    classes = find_classes(u)
    info = {}
    changed = False
    for c in classes:
        name = c['name']
        pbase = next((b for b in c['bases'] if info.get(b, {}).get('slots')), None)
        slots = list(info[pbase]['slots']) if pbase else []
        decls = []
        for i in members(u, c):
            if u.t(i) != 'virtual' or u.tok[i][0] != 'id':
                continue
            j = u.nxt(i)
            if j is None or u.t(j) == ':':
                continue
            # the declarator: up to the first '(' at this depth
            lp = j
            while lp is not None and lp < c['close'] and not (u.t(lp) == '(' and u.tok[lp][0] == 'op'):
                if u.t(lp) in (';', '{', '}'):
                    lp = None
                    break
                lp = u.nxt(lp)
            if lp is None or lp not in u.match:
                continue
            rp = u.match[lp]
            fn = u.sig[u.pos[lp] - 1]
            dtor = u.t(u.sig[u.pos[fn] - 1]) == '~'
            params = split_params(u, lp, rp)
            named = [name_param(u, a, b, n) for n, (a, b) in enumerate(params)]
            e = u.nxt(rp)
            const = False
            pure = None
            while e is not None and u.t(e) not in (';', '{'):
                if u.t(e) == 'const':
                    const = True
                if u.t(e) == '=' and u.nxt(e) is not None and u.t(u.nxt(e)) == '0':
                    pure = e
                if u.t(e) == '(' and e in u.match:
                    e = u.match[e]
                e = u.nxt(e)
            if e is None:
                continue
            key = '~' if dtor else '%s(%s)%s' % (u.t(fn), ','.join(re.sub(r'\s+', '', n[2]) for n in named), 'c' if const else '')
            if key not in slots:
                slots.append(key)
            decls.append({'virtual': i, 'fn': fn, 'lp': lp, 'rp': rp, 'end': e, 'dtor': dtor, 'named': named,
                          'const': const, 'pure': pure, 'slot': slots.index(key) + 1, 'body': u.t(e) == '{'})
        info[name] = {'slots': slots, 'root': bool(slots) and not pbase, 'base': pbase, 'outer': c['outer']}
        if not slots:
            continue
        changed = True
        if report is not None:
            report.append('%s%s: %s' % (name, ' : ' + pbase if pbase else ' (vptr at its end)',
                                        ', '.join('%d %s' % (n + 1, s) for n, s in enumerate(slots))))
        for d in decls:
            i = d['virtual']
            fname = u.t(d['fn'])
            if d['dtor'] or d['body'] or defined_here(u, name, fname):
                u.replace[i] = (i + 1, '')
                if d['pure'] is not None:
                    u.replace[d['pure']] = (u.nxt(d['pure']) + 1, '')
                continue
            ret = u.text(u.nxt(i), d['fn'])
            if re.fullmatch(r'(const )?[A-Za-z_]\w*', ret) and ret.split()[-1] in info:
                raise ValueError('cxx_virtual: %s::%s returns a class by value' % (name, fname))
            cv = 'const ' if d['const'] else ''
            plist = ', '.join(n[0] for n in d['named'])
            call = ''.join(', ' + n[1] for n in d['named'])
            u.replace[i] = (d['end'] + 1,
                            '%s %s(%s) %s{ typedef %s (*__dw2_f)(%svoid *%s); const struct __dw2_vte *__dw2_e = &this->__vptr[%d]; '
                            'return ((__dw2_f)__dw2_e->fn)((%schar *)this + __dw2_e->delta%s); }'
                            % (ret, fname, plist, cv, ret, cv, ''.join(', ' + n[0] for n in d['named']), d['slot'], cv, call))
        if not pbase:
            u.before[c['close']] = ' public: const struct __dw2_vte *__vptr; '
        if '~' in slots:
            u.before[c['close']] = u.before.get(c['close'], '') + VDELETE % (slots.index('~') + 1)
        if c['base_text']:
            base_text = c['base_text'][c['bases'].index(pbase)] if pbase in c['bases'] else c['base_text'][-1]
            u.after[c['open']] = ' char __dw2_tail[0] __attribute__((aligned(__alignof__(%s)))); ' % base_text
        # constructors and destructors with a body: in the class ...
        store = ' this->__vptr = __dw2_vt_%s; '
        mangled = gcc2_class(c['outer'] + [name])
        alias = re.sub(r'\W', '_', mangled)
        starts = {'{', '}', ';', ':', 'inline', 'explicit', '~', 'virtual'}
        for i in members(u, c):
            if u.t(i) != name or u.tok[i][0] != 'id':
                continue
            lp = u.nxt(i)
            prev = u.sig[u.pos[i] - 1]
            if lp is None or u.t(lp) != '(' or lp not in u.match or u.t(prev) not in starts:
                continue
            b = body_open(u, u.match[lp])
            if b is not None:
                u.after[b] = u.after.get(b, '') + store % alias
                u.vtables[alias] = '_vt$' + mangled
        # ... and out of it: name::name(  name::~name(
        for i in u.sig:
            if u.t(i) != name or u.tok[i][0] != 'id' or (c['open'] < i < c['close']):
                continue
            a, b = u.nxt(i), u.nxt(i, 2)
            if a is None or b is None or u.t(a) != '::':
                continue
            if u.t(b) == '~':
                b = u.nxt(b)
            lp = u.nxt(b) if b is not None else None
            if b is None or u.t(b) != name or lp is None or u.t(lp) != '(' or lp not in u.match:
                continue
            o = body_open(u, u.match[lp])
            if o is not None:
                u.after[o] = u.after.get(o, '') + store % alias
                u.vtables[alias] = '_vt$' + mangled
    if not changed:
        return text
    for i in u.sig:
        if u.tok[i][0] != 'id' or u.t(i) != 'delete':
            continue
        prev = u.sig[u.pos[i] - 1] if u.pos[i] else None
        j = u.nxt(i)
        if j is None or u.t(j) == '[' or (prev is not None and u.t(prev) == 'operator'):
            continue                                    # delete[] (arrays have no table), operator delete
        e = j                                           # the operand: up to the end of the expression
        while e is not None:
            k, t = u.tok[e]
            if k == 'op' and t in ('(', '[', '{') and e in u.match:
                e = u.nxt(u.match[e])
                continue
            if k == 'op' and t in (';', ',', ')', ']', '}', '?', ':'):
                break
            e = u.nxt(e)
        if e is None or e == j:
            continue
        u.replace[i] = (i + 1, '__dw2_del(')
        u.before[e] = ')' + u.before.get(e, '')
    log = os.environ.get('DW2_CXXV_LOG')         # which units were rewritten, and their classes
    if log:
        m = re.search(r'^# \d+ "([^"<][^"]*)"', text, re.M)
        with open(log, 'a') as f:
            f.write('%s: %s | tables: %s\n' % (m.group(1) if m else '?', ' '.join(n for n, i in info.items() if i['slots']),
                                              ' '.join(sorted(u.vtables.values()))))
    pre = PRELUDE + DELETE + ''.join('extern const struct __dw2_vte __dw2_vt_%s[] __asm__("%s");\n' % kv for kv in sorted(u.vtables.items()))
    res = pre + u.out()
    if log:                                      # and the rewritten text beside the log, to read
        m = re.search(r'^# \d+ "([^"<][^"]*)"', text, re.M)
        os.makedirs(log + '.d', exist_ok=True)
        with open(os.path.join(log + '.d', re.sub(r'[^\w.]', '_', m.group(1) if m else 'unit')[-120:] + '.ii'), 'w', encoding='latin1') as f:
            f.write(res)
    return res


if __name__ == '__main__':
    args = sys.argv[1:]
    rep = [] if args and args[0] == '--report' else None
    if rep is not None:
        args = args[1:]
    src = open(args[0], encoding='latin1').read()
    res = rewrite(src, rep)
    sys.stdout.write('\n'.join(rep) + '\n' if rep is not None else res)
