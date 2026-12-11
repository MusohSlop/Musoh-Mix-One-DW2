#!/usr/bin/env python3
"""File-scope `static` variables that are really one shared object (PC port), as a rewrite of preprocessed source.

Some matched units define a variable `static` that other units reach by its address: the PS2 link places the
unit's .bss or .data over the storage those units name (`static ItemBuf gItemBuf[64];` in five 049_item files;
`static int bUseTexture[58];` in the opening's SelectUseData, read by SetupObjects as `extern int bUseTexture[]`).
That is how the original bytes are reproduced, and on the PS2 it is one object. A PC compile gives every such
definition storage of its own, so one unit's writes were never seen by the others (the opening found nothing to
load; items set by one file were not the ones another moved or drew).

The PS2 objects and the link evidence say which statics these are and where they live (tools/pc_port/pc_link.py
static_binds: the unit's local symbols in a writable section that the link bound to an address). For those names
this module turns the definition into a declaration,

    static T name[N] = { ... };      ->      extern T name[N];

and pc_link's stage 2 binds the name to the canonical object at that address, whose bytes the data units hold.
Function-local statics and constants are left alone. The game's sources are not changed.

In C++ an initialiser may be computed at start-up (`static unsigned uiUV[2][2] = {{0, 0}, {g_pDisplayInfo[0], ...}};`:
GCC 2.9 stored it from the unit's start-up function, and the PS2 image holds zeros). There the initialiser is kept:
a private object takes it, and a start-up object of the unit copies it into the shared one.
"""
import re
import sys

from cxx_virtual import Unit


def rewrite(text, names, cxx=False):
    """`names`: the unit's shared statics. Returns (text, the names rewritten)."""
    if not names or not re.search(r'\bstatic\b', text):
        return text, set()
    u = Unit(text)
    # brace depth of every token, counting only braces that open a function body, class or initialiser
    # (namespace and extern "C" blocks are still file scope)
    scope_open = set()
    for i in u.sig:
        if u.t(i) == '{' and u.tok[i][0] == 'op':
            p = u.pos[i]
            prev = [u.t(u.sig[p - k]) for k in (1, 2) if p - k >= 0]
            if prev and (prev[0] in ('namespace',) or (len(prev) > 1 and prev[1] == 'namespace') or
                         (u.tok[u.sig[p - 1]][0] == 'str' and len(prev) > 1 and prev[1] == 'extern')):
                scope_open.add(i)
    done = set()
    depth = 0
    closes = {}
    p = 0
    while p < len(u.sig):
        i = u.sig[p]
        k, t = u.tok[i]
        if k == 'op' and t == '{' and i in u.match:
            if i in scope_open:
                closes[u.match[i]] = True
            else:
                p = u.pos[u.match[i]] + 1       # a body: nothing inside is file scope
                continue
        if k == 'id' and t == 'static':
            # the statement: to the ';' at this level
            e = u.nxt(i)
            ok = True
            while e is not None and not (u.t(e) == ';' and u.tok[e][0] == 'op'):
                if u.tok[e][0] == 'op' and u.t(e) in '{([' and e in u.match:
                    # a '{' straight after ')' is a function body: not a variable
                    if u.t(e) == '{' and u.t(u.sig[u.pos[e] - 1]) == ')':
                        ok = False
                        break
                    e = u.match[e]
                e = u.nxt(e)
            if e is None or not ok:
                p += 1
                continue
            # declarators: split at top-level commas; each may end in `= initialiser`
            parts, start, j = [], u.nxt(i), u.nxt(i)
            while j is not None and j < e:
                if u.tok[j][0] == 'op' and u.t(j) in '{([' and j in u.match:
                    j = u.nxt(u.match[j])
                    continue
                if u.tok[j][0] == 'op' and u.t(j) == ',':
                    parts.append((start, j))
                    start = u.nxt(j)
                j = u.nxt(j)
            parts.append((start, e))
            decl, found, plain, inits = [], [], True, []
            for a, b in parts:
                # cut the initialiser
                eq, j = None, a
                while j is not None and j < b:
                    if u.tok[j][0] == 'op' and u.t(j) in '{([' and j in u.match:
                        j = u.nxt(u.match[j])
                        continue
                    if u.tok[j][0] == 'op' and u.t(j) == '=':
                        eq = j
                        break
                    j = u.nxt(j)
                end = eq if eq is not None else b
                # the declared name: the last identifier before the array bounds / closing parentheses / attributes
                name, name_at, j = None, None, a
                while j is not None and j < end:
                    if u.t(j) in ('__attribute__', '__asm__'):
                        break
                    if u.tok[j][0] == 'op' and u.t(j) == '[' and j in u.match:
                        j = u.nxt(u.match[j])
                        continue
                    if u.tok[j][0] == 'id':
                        name, name_at = u.t(j), j
                    j = u.nxt(j)
                if eq is not None and name in names:
                    private = ''.join('__dw2_iv_' + name if k == name_at else t for k, (kind, t) in
                                      enumerate(u.tok[a:end], a) if kind != 'pp')
                    inits.append((name, re.sub(r'\s+', ' ', private).strip(), u.text(u.nxt(eq), b)))
                if name in names:
                    found.append(name)
                else:
                    plain = False
                decl.append(u.text(a, end))
            if found and plain:
                new = 'extern ' + ', '.join(decl) + ';'
                if cxx and inits:
                    if len(parts) != 1:
                        raise ValueError('pc_statics: %s initialised in a list of declarators' % ', '.join(found))
                    name, private, init = inits[0]
                    new += (' static %s = %s; static struct __dw2_ic_%s { __dw2_ic_%s() { __builtin_memcpy((void *)&%s, '
                            '(const void *)&__dw2_iv_%s, sizeof __dw2_iv_%s); } } __dw2_io_%s;'
                            % (private, init, name, name, name, name, name, name))
                u.replace[i] = (e + 1, new)
                done |= set(found)
            elif found:
                raise ValueError('pc_statics: %s declared together with other names' % ', '.join(found))
            p = u.pos[e] + 1
            continue
        p += 1
    if not done:
        return text, done
    return u.out(), done


if __name__ == '__main__':
    src = open(sys.argv[1], encoding='latin1').read()
    res, got = rewrite(src, set(sys.argv[2:]))
    sys.stderr.write('rewritten: %s\n' % ' '.join(sorted(got)))
    sys.stdout.write(res)
