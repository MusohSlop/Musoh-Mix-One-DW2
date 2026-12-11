#!/usr/bin/env python3
"""Demangle GCC 2.9 ("gnu" style, as the EE compilers emit) C++ symbol names. binutils >= 2.36 no longer can.

    python3 tools/pc_port/gcc2_demangle.py NAME...       (print each demangled name)

`demangle(name)` returns the signature in c++filt's Itanium output style ("CBaseScene::Create(short, short)",
"char const*", "Foo::Bar() const"), or None for a name that is not a GCC 2.9 C++ name or that this
demangler does not understand. Used by tools/pc_port/pc_link.py to pair the PC (Itanium) and EE names of the
same function.
"""
import re, sys

BUILTIN = {'v': 'void', 'c': 'char', 's': 'short', 'i': 'int', 'l': 'long', 'x': 'long long', 'f': 'float',
           'd': 'double', 'r': 'long double', 'b': 'bool', 'w': 'wchar_t', 'e': '...'}
OPS = {'nw': 'operator new', 'dl': 'operator delete', 'vn': 'operator new []', 'vd': 'operator delete []',
       'as': 'operator=', 'eq': 'operator==', 'ne': 'operator!=', 'lt': 'operator<', 'gt': 'operator>',
       'le': 'operator<=', 'ge': 'operator>=', 'pl': 'operator+', 'mi': 'operator-', 'ml': 'operator*',
       'dv': 'operator/', 'md': 'operator%', 'apl': 'operator+=', 'ami': 'operator-=', 'aml': 'operator*=',
       'adv': 'operator/=', 'amd': 'operator%=', 'ad': 'operator&', 'or': 'operator|', 'er': 'operator^',
       'aad': 'operator&=', 'aor': 'operator|=', 'aer': 'operator^=', 'co': 'operator~', 'nt': 'operator!',
       'aa': 'operator&&', 'oo': 'operator||', 'ls': 'operator<<', 'rs': 'operator>>', 'als': 'operator<<=',
       'ars': 'operator>>=', 'pp': 'operator++', 'mm': 'operator--', 'vc': 'operator[]', 'ix': 'operator[]',
       'cl': 'operator()', 'rf': 'operator->', 'rm': 'operator->*', 'cm': 'operator,'}


class Fail(Exception):
    pass


class P:
    def __init__(self, s):
        self.s, self.i, self.args = s, 0, []

    def peek(self, n=1):
        return self.s[self.i:self.i + n]

    def take(self, n=1):
        t = self.s[self.i:self.i + n]
        if len(t) < n:
            raise Fail('end')
        self.i += n
        return t

    def number(self):
        m = re.match(r'\d+', self.s[self.i:])
        if not m:
            raise Fail('number')
        self.i += m.end()
        return int(m.group())

    def name(self):
        n = self.number()
        t = self.take(n)
        if t.startswith('t') and False:
            pass
        return t

    def qualified(self):
        """<len><name> or Q<n><len><name>... or a template class t<len><name><n><args>."""
        c = self.peek()
        if c == 'Q':
            self.take()
            if self.peek() == '_':
                self.take()
                n = self.number()
                self.take()   # '_'
            else:
                n = int(self.take())
            return '::'.join(self.component() for _ in range(n))
        if c == 't':
            return self.template()
        if c.isdigit():
            return self.component()
        raise Fail('qualified')

    def component(self):
        if self.peek() == 't':
            return self.template()
        if self.peek() == 'Q':
            return self.qualified()
        return self.name()

    def template(self):
        self.take()                               # 't'
        base = self.name()
        n = self.number()
        args = []
        for _ in range(n):
            if self.peek() == 'Z':
                self.take()
                args.append(self.type())
            else:
                ty = self.type()
                m = re.match(r'm?\d+', self.s[self.i:])  # a value argument
                if not m:
                    raise Fail('template value')
                self.i += m.end()
                v = m.group().replace('m', '-')
                args.append(v)
        t = '%s<%s>' % (base, ', '.join(args))
        return t.replace('>>', '> >')

    def type(self):
        c = self.peek()
        quals = []
        while c in ('C', 'V', 'U', 'S', 'G'):
            self.take()
            if c == 'C':
                quals.append('const')
            elif c == 'V':
                quals.append('volatile')
            elif c == 'U':
                quals.append('unsigned')
            elif c == 'S':
                quals.append('signed')
            c = self.peek()
        if c == 'P':
            self.take()
            t = self.type() + '*'
        elif c == 'R':
            self.take()
            inner = self.type()
            m = re.match(r'(.*?) ((?:\[\d+\])+)$', inner)
            t = '%s (&) %s' % (m.group(1), m.group(2)) if m else inner + '&'
        elif c == 'A':
            self.take()
            n = self.number() + 1                   # GCC 2.x encodes the maximum index
            self.take()   # '_'
            inner = self.type()
            m = re.match(r'(.*?) ((?:\[\d+\])+)$', inner)
            t = '%s [%d]%s' % (m.group(1), n, m.group(2)) if m else '%s [%d]' % (inner, n)
        elif c == 'F':
            self.take()
            ps = self.arglist(stop='_')
            self.take()
            ret = self.type()
            t = '%s (%s)' % (ret, ', '.join(ps))
        elif c == 'M':
            self.take()
            cls = self.qualified()
            inner = self.type()
            t = '%s %s::*' % (inner, cls)
        elif c == 'T':
            self.take()
            k = int(self.take()) if not self.peek().isdigit() or True else 0
            t = self.args[k]
        elif c == 'I':
            self.take()
            if self.peek() == '_':
                self.take()
                bits = int(self.s[self.i:self.s.index('_', self.i)], 16)
                self.i = self.s.index('_', self.i) + 1
            else:
                bits = int(self.take(2), 16)
            t = {128: '__int128'}.get(bits, '__int%d' % bits)
        elif c in BUILTIN:
            self.take()
            t = BUILTIN[c]
        elif c.isdigit() or c in 'Qt':
            t = self.qualified()
        else:
            raise Fail('type ' + c)
        if 'unsigned' in quals:
            t = 'unsigned ' + ({'int': 'int', 'char': 'char', 'short': 'short', 'long': 'long', 'long long': 'long long',
                                '__int128': '__int128'}.get(t, t))
        if 'signed' in quals and t == 'char':
            t = 'signed char'
        if 'const' in quals:
            t = t + ' const'
        if 'volatile' in quals:
            t = t + ' volatile'
        return t

    def arglist(self, stop=None):
        out = []
        while self.i < len(self.s) and (stop is None or self.peek() != stop):
            if self.peek() == 'N':                  # N<count><index>: repeat argument index count times
                self.take()
                count = int(self.take())
                k = int(self.take())
                for _ in range(count):
                    out.append(self.args[k])
                    self.args.append(self.args[k])
                continue
            if self.peek() == 'T':
                self.take()
                k = int(self.take())
                out.append(self.args[k])
                self.args.append(self.args[k])
                continue
            t = self.type()
            out.append(t)
            self.args.append(t)
        return out


def fmt_args(args):
    if args == ['void'] or not args:
        return '()'
    return '(%s)' % ', '.join(a.replace(' const*', ' const*') for a in args)


def demangle(sym):
    try:
        return _demangle(sym)
    except (Fail, IndexError, ValueError):
        return None


def _demangle(sym):
    # CU::DeleteAll / FreeAll<T, N>(CU::CPtrArray<T, N>&) from PtrArray.hpp (template functions, H form)
    m = re.match(r'(DeleteAll|FreeAll)__H2Z(.+)i(\d+)__2CURQ22CUt9CPtrArray2ZX01iY11_v$', sym)
    if m:
        t = P(m.group(2)).type()
        return 'void CU::%s<%s, %s>(CU::CPtrArray<%s, %s>&)' % (m.group(1), t, m.group(3), t, m.group(3))
    m = re.match(r'_GLOBAL_\$([ID])\$(.*)$', sym)
    if m:
        return 'global %s keyed to %s' % ('constructors' if m.group(1) == 'I' else 'destructors', m.group(2))
    if sym.startswith('_vt$') or sym.startswith('_vt.'):
        p = P(sym[4:].replace('$', '').replace('.', ''))
        return 'vtable for ' + p.qualified()
    for pre, what in (('__tf', 'typeinfo fn for '), ('__ti', 'typeinfo for ')):
        if sym.startswith(pre) and len(sym) > 4 and (sym[4].isdigit() or sym[4] in 'Qt'):
            p = P(sym[4:])
            return what + p.qualified()
    for pre in ('_$_', '_._'):
        if sym.startswith(pre):
            p = P(sym[3:])
            cls = p.qualified()
            last = cls.split('::')[-1].split('<')[0]
            return '%s::~%s()' % (cls, last)
    m = re.match(r'_\d+(_GLOBAL_\$N\$\w+?)\$(\w+)$', sym)   # a variable of a file's anonymous namespace
    if m:
        return '%s::%s' % (m.group(1), m.group(2))
    m = re.match(r'_(\d+\w+)\$(\w+)$', sym)          # static data member _<class>$<member>
    if m:
        p = P(m.group(1))
        return '%s::%s' % (p.qualified(), m.group(2))
    if sym.startswith('__') and len(sym) > 2 and (sym[2].isdigit() or sym[2] in 'Qt'):
        p = P(sym[2:])
        cls = p.qualified()
        args = p.arglist()
        last = cls.split('::')[-1].split('<')[0]
        return '%s::%s%s' % (cls, last, fmt_args(args))
    # name__<suffix>: the last "__" that begins a valid suffix
    m = re.match(r'(.+?)__([CFQt0-9HS].*)$', sym)
    if not m:
        return None
    base, rest = m.group(1), m.group(2)
    if base.startswith('__op'):                       # conversion operator: __op<type>__<class>
        p = P(base[4:])
        conv = p.type()
        base = 'operator ' + conv
    elif base.startswith('__') and base[2:] in OPS:
        base = OPS[base[2:]]
    if base == '' or base.endswith('_'):
        return None
    p = P(rest)
    const = ''
    if rest.startswith('H'):                          # template function H<n><args>_<...>: not needed here
        raise Fail('template function')
    if rest.startswith('F'):
        p.take()
        args = p.arglist()
        return '%s%s' % (base, fmt_args(args))
    if rest.startswith('S'):                          # static member function marker
        p.take()
    if p.peek() == 'C':
        p.take()
        const = ' const'
    cls = p.qualified()
    p.args = [cls]                                    # back-references count the class as entry 0
    args = p.arglist()
    return '%s::%s%s%s' % (cls, base, fmt_args(args), const)


def normalize(sig):
    """Comparable form of a demangled signature (c++filt Itanium output or ours)."""
    if sig is None:
        return None
    s = re.sub(r'\s+', ' ', sig).strip()
    s = re.sub(r'_GLOBAL_\$N\$\w+?::', '(anonymous namespace)::', s)    # GCC 2.9's file-named anonymous namespace
    s = re.sub(r'\bdw2_anon_[0-9a-f]+::', '(anonymous namespace)::', s)   # the PC model's name for it (pc_model.py)
    s = s.replace('unsigned int __vector(4)', 'unsigned __int128').replace('int __vector(4)', '__int128')
    s = re.sub(r'\s*([*&,()<>\[\]])\s*', r'\1', s)
    s = re.sub(r'\bconst\b(\w)', r'const \1', s)
    return s


if __name__ == '__main__':
    for n in sys.argv[1:]:
        print(n, '->', demangle(n))
