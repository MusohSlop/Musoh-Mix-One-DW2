#!/usr/bin/env python3
"""PC port: do the calls' declarations agree with the definitions on i386 (or x86-64)? (pc_link.py, stage 2b)

On the EE every integer and pointer argument is one 64-bit register and 32-bit values are held sign-extended,
so a caller that declares `f(void*, int, int)` for a definition `f(void*, short, u64)` passes the right values:
the matched units carry many such pairs (a prototype is written to reproduce the original code, not to agree
with the definition). On the 32-bit PC (cdecl) arguments are stack words: a 64-bit argument takes two, and a
callee reading an int where the caller stored a short sees garbage upper bits. Such calls break.

The compile keeps DWARF (-g). For every object this module reads the external definitions and the declarations
that call sites name (DW_TAG_call_site's DW_AT_call_origin), reduces each signature to its i386 meaning, and
compares a caller's declaration with the callee's definition (names after pc_link's renaming). pc_link writes
every disagreement to abi_report.json and stops: the declaration is corrected in the source under the PC guard
(native plan, Step 10.3; until 2026-12-01 a generated shim with the caller's prototype converted the arguments).

Disagreements (`kind` in the report):
  reorder   int and float arguments interleave differently: on the EE integers fill $4.. and floats $f12.. each
            in order, so `f(int, float)` and `f(float, int)` are the same call there
  words     an argument takes a different number of stack words (64-bit against 32-bit, float against double)
  widen     the callee's integer argument is wider than the caller's (the EE caller had narrowed it)
  missing   the callee reads more arguments of a register file than the caller passes
  ret       the callee's return is narrower than what the caller reads, or float against integer
  struct    a by-value struct argument against another type or size
Unprototyped calls (`f()` in C) whose definition takes a 64-bit, float or struct argument are listed as
`unprototyped`. C++ declarations are always prototyped, and a C++ class with a copy constructor or a destructor
is passed by value as a pointer to a copy.

An unprototyped call that passes fewer arguments than the definition takes is refused (pc_link.py stops): on the
EE it works when the registers happen to hold the values, and matched code does that on purpose (BowAiming ends
in `BowLockOn()` with the player still in $a0); on the PC the callee reads stack words nobody wrote. The source
gives such a call its arguments under a PC guard. `short_calls` finds them from the unit's source text.

The 64-bit program (pc_link.py --m64) is checked with x86-64's rules instead (`compare(..., abi=)`):
  'sysv64'  Linux: integers and pointers in six general registers, floats in eight SSE registers, each file filled
            in order apart, as on the EE (so int and float arguments may interleave differently: no `reorder`); a
            structure of up to 16 bytes in registers by the classes of its eight-byte halves, a larger one on the
            stack; what does not fit goes to the stack in order. An argument is matched by where it lies.
  'win64'   the Windows program (Microsoft x64): four positional slots (rcx/xmm0, rdx/xmm1, ...), then the stack, a
            structure of 1, 2, 4 or 8 bytes by value and any other by a pointer to a copy; int and float arguments
            that interleave differently land in each other's slots (`reorder`, as on i386).
On both a 64-bit value is one register: `words` there means float against double, or int against float. `widen`
is a callee reading 8 bytes where the caller wrote fewer (the upper half is undefined); `pointer` a pointer passed
or returned where the other side has a narrower integer (the 32-bit pointer the EE's code took for granted). x86-64
returns floats in SSE registers, so a float return read as an integer, or not read, no longer unbalances anything:
only a value read that the callee did not return in that form is listed (`ret`).
"""
import re, subprocess

ABI64 = ('sysv64', 'win64')

TAG = re.compile(r'^ <(\d+)><([0-9a-f]+)>: Abbrev Number: (\d+)(?: \((\w+)\))?')
ATTR = re.compile(r'^    <[0-9a-f]+>\s+(DW_AT_\w+)\s*: (.*)$')


def parse(obj):
    """{offset: die} from readelf; a die is {'tag', 'attrs': {name: text}, 'children': [offset], 'parent'}."""
    out = subprocess.run(['readelf', '--debug-dump=info', '-wi', obj], capture_output=True, text=True,
                         errors='replace').stdout
    dies, stack, cur = {}, [], None
    for line in out.splitlines():
        m = TAG.match(line)
        if m:
            depth, off, num, tag = int(m.group(1)), int(m.group(2), 16), int(m.group(3)), m.group(4)
            if num == 0:
                cur = None
                continue
            while stack and stack[-1][0] >= depth:
                stack.pop()
            parent = stack[-1][1] if stack else None
            cur = dict(tag=tag, attrs={}, children=[], parent=parent)
            dies[off] = cur
            if parent is not None:
                dies[parent]['children'].append(off)
            stack.append((depth, off))
            continue
        m = ATTR.match(line)
        if m and cur is not None:
            cur['attrs'][m.group(1)] = m.group(2).strip()
    return dies


def ref(v):
    m = re.search(r'<0x([0-9a-f]+)>', v or '')
    return int(m.group(1), 16) if m else None


def sval(v):
    """A string attribute's text (indirect strings carry an offset prefix)."""
    if v is None:
        return None
    m = re.match(r'\((?:indirect |indexed )?(?:line )?string[^)]*\): (.*)$', v)
    return m.group(1) if m else v


def attr(dies, off, name, follow=('DW_AT_specification', 'DW_AT_abstract_origin')):
    seen = 0
    while off is not None and seen < 8:
        d = dies.get(off)
        if d is None:
            return None
        if name in d['attrs']:
            return d['attrs'][name]
        off = next((ref(d['attrs'][f]) for f in follow if f in d['attrs']), None)
        seen += 1
    return None


def by_reference(dies, off):
    """A C++ class with a copy constructor or a destructor of its own is passed "by value" as a pointer to a copy on
    i386 (the Itanium ABI), whatever its size; DWARF still gives the class with its size. True when the class's die,
    or the die of its full definition in the same object when this one only declares it, has such a member."""
    name = sval(dies[off]['attrs'].get('DW_AT_name'))
    cands = [off]
    if 'DW_AT_declaration' in dies[off]['attrs'] and name:
        cands += [o for o, d in dies.items()
                  if d['tag'] == dies[off]['tag'] and sval(d['attrs'].get('DW_AT_name')) == name
                  and 'DW_AT_declaration' not in d['attrs']]
    for c in cands:
        cname = sval(dies[c]['attrs'].get('DW_AT_name', ''))
        for k in dies[c]['children']:
            m = dies[k]
            if m['tag'] != 'DW_TAG_subprogram':
                continue
            mname = sval(m['attrs'].get('DW_AT_name', ''))
            if mname.startswith('~'):
                return True
            if mname == cname and cname:
                params = [p for p in m['children'] if dies[p]['tag'] == 'DW_TAG_formal_parameter'
                          and 'DW_AT_artificial' not in dies[p]['attrs']]
                if len(params) == 1 and dies.get(ref(dies[params[0]]['attrs'].get('DW_AT_type')), {}).get('tag') in \
                        ('DW_TAG_reference_type', 'DW_TAG_rvalue_reference_type'):
                    return True
    return False


def tclass(dies, off, depth=0):
    """The i386 meaning of a type: 'v', 'i<size><s|u>', 'p', 'f<size>', 's<size>'. For x86-64 (CLASSIFY64) a
    structure is 's<size>:<classes>' (eightbyte_classes) and a vector 'v<size>'."""
    if off is None:
        return 'v'
    d = dies.get(off)
    if d is None or depth > 20:
        return 'i4s'
    t = d['tag']
    if t in ('DW_TAG_typedef', 'DW_TAG_const_type', 'DW_TAG_volatile_type', 'DW_TAG_restrict_type',
             'DW_TAG_atomic_type'):
        return tclass(dies, ref(d['attrs'].get('DW_AT_type')), depth + 1)
    size = d['attrs'].get('DW_AT_byte_size')
    size = int(size.split()[0], 0) if size else None
    if t in ('DW_TAG_pointer_type', 'DW_TAG_reference_type', 'DW_TAG_rvalue_reference_type'):
        return 'p'
    if t == 'DW_TAG_base_type':
        enc = d['attrs'].get('DW_AT_encoding', '')
        if 'float' in enc:
            return 'f%d' % size
        return 'i%d%s' % (size, 'u' if ('unsigned' in enc or 'boolean' in enc) else 's')
    if t == 'DW_TAG_enumeration_type':
        return 'i%ds' % (size or 4)
    if t in ('DW_TAG_structure_type', 'DW_TAG_union_type', 'DW_TAG_class_type'):
        if by_reference(dies, off):
            return 'p'
        if size is None:
            spec = attr(dies, off, 'DW_AT_byte_size', follow=('DW_AT_specification', 'DW_AT_signature'))
            size = int(spec.split()[0], 0) if spec else 0
        if CLASSIFY64:
            return 's%d:%s' % (size, eightbyte_classes(dies, off, size))
        return 's%d' % size
    if t == 'DW_TAG_ptr_to_member_type':
        if CLASSIFY64:
            return 's16:ii' if dies.get(ref(d['attrs'].get('DW_AT_type')), {}).get('tag') == 'DW_TAG_subroutine_type' else 'i8s'
        return 's8' if dies.get(ref(d['attrs'].get('DW_AT_type')), {}).get('tag') == 'DW_TAG_subroutine_type' else 'p'
    if t == 'DW_TAG_array_type':
        if CLASSIFY64 and 'DW_AT_GNU_vector' in d['attrs']:
            return 'v%d' % (array_size(dies, off) or 16)
        return 'p'
    return 'i4s'


# x86-64 (pc_link.py --m64): structures by value are classified by their eight-byte halves
CLASSIFY64 = False


def strip(dies, off, depth=0):
    """the type behind typedefs and qualifiers"""
    while off is not None and depth < 20:
        d = dies.get(off)
        if d is None or d['tag'] not in ('DW_TAG_typedef', 'DW_TAG_const_type', 'DW_TAG_volatile_type',
                                         'DW_TAG_restrict_type', 'DW_TAG_atomic_type'):
            return off
        off = ref(d['attrs'].get('DW_AT_type'))
        depth += 1
    return off


def byte_size(dies, off):
    off = strip(dies, off)
    d = dies.get(off)
    if d is None:
        return 0
    if d['tag'] == 'DW_TAG_array_type':
        return array_size(dies, off)
    if d['tag'] in ('DW_TAG_pointer_type', 'DW_TAG_reference_type', 'DW_TAG_rvalue_reference_type'):
        return 8
    s = attr(dies, off, 'DW_AT_byte_size', follow=('DW_AT_specification', 'DW_AT_signature'))
    return int(s.split()[0], 0) if s else 0


def array_size(dies, off):
    d = dies[off]
    n = 1
    for k in d['children']:
        c = dies[k]
        if c['tag'] != 'DW_TAG_subrange_type':
            continue
        if 'DW_AT_count' in c['attrs']:
            n *= int(c['attrs']['DW_AT_count'].split()[0], 0)
        elif 'DW_AT_upper_bound' in c['attrs']:
            n *= int(c['attrs']['DW_AT_upper_bound'].split()[0], 0) + 1
        else:
            n = 0
    return n * byte_size(dies, ref(d['attrs'].get('DW_AT_type')))


def leaves(dies, off, at, out, depth=0):
    """(offset, size, 'i' or 'x') of every scalar in a type laid at `at`"""
    off = strip(dies, off)
    d = dies.get(off)
    if d is None or depth > 30:
        return
    t = d['tag']
    if t == 'DW_TAG_base_type':
        enc = d['attrs'].get('DW_AT_encoding', '')
        size = byte_size(dies, off)
        out.append((at, size, 'm' if 'float' in enc and size > 8 else 'x' if 'float' in enc else 'i'))
    elif t in ('DW_TAG_pointer_type', 'DW_TAG_reference_type', 'DW_TAG_rvalue_reference_type',
               'DW_TAG_enumeration_type', 'DW_TAG_ptr_to_member_type'):
        out.append((at, byte_size(dies, off) or 8, 'i'))
    elif t == 'DW_TAG_array_type':
        if 'DW_AT_GNU_vector' in d['attrs']:
            out.append((at, array_size(dies, off), 'x'))
            return
        el = ref(d['attrs'].get('DW_AT_type'))
        es = byte_size(dies, el)
        n = array_size(dies, off) // es if es else 0
        for k in range(min(n, 64)):
            leaves(dies, el, at + k * es, out, depth + 1)
    elif t in ('DW_TAG_structure_type', 'DW_TAG_union_type', 'DW_TAG_class_type'):
        for k in d['children']:
            m = dies[k]
            if m['tag'] not in ('DW_TAG_member', 'DW_TAG_inheritance'):
                continue
            if 'DW_AT_external' in m['attrs'] or 'DW_AT_declaration' in m['attrs']:
                continue                        # (a static member)
            loc = m['attrs'].get('DW_AT_data_member_location', '0')
            mm = re.match(r'(\d+)', loc) or re.search(r'DW_OP_plus_uconst: (\d+)', loc)
            o = int(mm.group(1)) if mm else 0
            if 'DW_AT_bit_size' in m['attrs'] or 'DW_AT_data_bit_offset' in m['attrs']:
                out.append((at + o, byte_size(dies, ref(m['attrs'].get('DW_AT_type'))) or 4, 'i'))
                continue
            leaves(dies, ref(m['attrs'].get('DW_AT_type')), at + o, out, depth + 1)


def eightbyte_classes(dies, off, size):
    """The System V x86-64 classes of a structure passed by value: one letter per eight bytes, 'i' (INTEGER: a
    general register) or 'x' (SSE: a vector register), 'X' the upper half of a 16-byte vector (SSEUP); 'm' for one
    passed in memory (larger than 16 bytes, a long double, or a member not at its natural alignment)."""
    if size > 16 or size == 0:
        return 'm'
    out = []
    leaves(dies, off, 0, out)
    cls = ['', ''][:(size + 7) // 8]
    for at, s, c in out:
        if c == 'm' or (s and at % min(s, 8)):
            return 'm'
        if s == 16 and c == 'x':
            if at != 0 or size != 16:
                return 'm'
            return 'xX'
        k = at // 8
        if k >= len(cls):
            continue
        cls[k] = 'i' if c == 'i' or cls[k] == 'i' else 'x'
    return ''.join(c or 'x' for c in cls)


def signature(dies, off):
    """(return class, [param classes], variadic, prototyped) of a subprogram die (definition or declaration)."""
    ret = tclass(dies, ref(attr(dies, off, 'DW_AT_type')))
    params, variadic = [], False
    kids = dies[off]['children']
    if not any(dies[k]['tag'] == 'DW_TAG_formal_parameter' for k in kids):
        # a definition with DW_AT_specification keeps its parameters on the definition; else look at the origin
        o = ref(dies[off]['attrs'].get('DW_AT_abstract_origin') or dies[off]['attrs'].get('DW_AT_specification'))
        if o in dies and any(dies[k]['tag'] == 'DW_TAG_formal_parameter' for k in dies[o]['children']):
            kids = dies[o]['children']
    for k in kids:
        t = dies[k]['tag']
        if t == 'DW_TAG_formal_parameter':
            params.append(tclass(dies, ref(attr(dies, k, 'DW_AT_type', follow=('DW_AT_abstract_origin',)))))
        elif t == 'DW_TAG_unspecified_parameters':
            variadic = True
    proto = attr(dies, off, 'DW_AT_prototyped') is not None or attr(dies, off, 'DW_AT_linkage_name') is not None
    return ret, params, variadic, proto


def name_of(dies, off):
    n = attr(dies, off, 'DW_AT_linkage_name') or attr(dies, off, 'DW_AT_MIPS_linkage_name') or attr(dies, off, 'DW_AT_name')
    return sval(n)


def object_sigs(obj):
    """({name: sig} of external definitions, {name: sig} of called declarations) for one object."""
    dies = parse(obj)
    # C++ declares every function with its parameters, but its DWARF has no DW_AT_prototyped: a C++ object's
    # signatures are prototyped (else its calls would be listed as unprototyped and never compared)
    cxx = any(d['tag'] == 'DW_TAG_compile_unit' and
              any(k in d['attrs'].get('DW_AT_language', '') for k in ('C++', 'C_plus_plus')) for d in dies.values())
    defs, calls = {}, {}
    for off, d in dies.items():
        if d['tag'] == 'DW_TAG_subprogram' and 'DW_AT_declaration' not in d['attrs'] and \
                ('DW_AT_low_pc' in d['attrs'] or 'DW_AT_ranges' in d['attrs']) and \
                attr(dies, off, 'DW_AT_external') is not None:
            n = name_of(dies, off)
            if n:
                defs[n] = signature(dies, off)
                if cxx:
                    defs[n] = defs[n][:3] + (True,)
        elif d['tag'] in ('DW_TAG_call_site', 'DW_TAG_GNU_call_site'):
            o = ref(d['attrs'].get('DW_AT_call_origin') or d['attrs'].get('DW_AT_abstract_origin'))
            if o in dies and 'DW_AT_declaration' in dies[o]['attrs']:
                n = name_of(dies, o)
                if n and n not in calls:
                    calls[n] = signature(dies, o)
                    if cxx:
                        calls[n] = calls[n][:3] + (True,)
    return defs, calls


def words(c):
    if c[0] == 's':
        return (int(c[1:]) + 3) // 4
    if c[0] in 'if':
        return 2 if int(re.sub(r'\D', '', c)) == 8 else (3 if c == 'f12' else 1)
    return 1


def isint(c):
    return c[0] in 'ip'


def width(c):
    return 4 if c == 'p' else int(re.sub(r'\D', '', c))


def ee_class(c):
    """'g' for an argument in a general register on the EE, 'f' for a floating register. The EE has a
    single-precision FPU: float goes to $f12.., double (soft float) and everything else to $4.. ."""
    return 'f' if c == 'f4' else 'g'


def ee_slots(params):
    """{'g': [index, ...], 'f': [index, ...]}: the EE assigns each register file in order, separately."""
    out = {'g': [], 'f': []}
    for i, c in enumerate(params):
        out[ee_class(c)].append(i)
    return out


def arg_map(d, c):
    """[(callee index, caller index or None)]: which caller argument lands in each callee argument on the EE.
    Variadic definitions keep plain positions."""
    dpar, cpar = d[1], c[1]
    if d[2]:
        return [(i, i if i < len(cpar) else None) for i in range(len(dpar))]
    ds, cs = ee_slots(dpar), ee_slots(cpar)
    m = {}
    for k in 'gf':
        for n, di in enumerate(ds[k]):
            m[di] = cs[k][n] if n < len(cs[k]) else None
    return [(i, m[i]) for i in range(len(dpar))]


def size64(c):
    """bytes of an argument class on x86-64"""
    if c == 'p':
        return 8
    if c[0] in 'sv':
        return int(c[1:].split(':')[0])
    return int(re.sub(r'\D', '', c))


def kind64(c):
    """'g' general register, 'x' SSE register, 'm' memory, or a structure's eight-byte classes"""
    if c in ('p',) or c[0] == 'i':
        return 'g'
    if c[0] == 'f':
        return 'x' if c in ('f4', 'f8') else 'm'
    if c[0] == 'v':
        return 'x' if size64(c) <= 16 else 'm'
    if c[0] == 's':
        return c.split(':')[1] if ':' in c else 'm'
    return 'g'


def locations(params, abi):
    """[[location, ...] per argument]: where each argument lies at the call, a location being ('g', n) or ('x', n)
    for the n-th general or vector argument register, ('k', n) for Microsoft x64's n-th slot as an integer or
    ('K', n) as a float, ('s', n) for the n-th eight bytes of the stack's arguments."""
    out, g, x, s = [], 0, 0, 0
    for i, c in enumerate(params):
        if abi == 'win64':
            k = kind64(c)
            byref = c[0] == 's' and size64(c) not in (1, 2, 4, 8) or c[0] == 'v' or k == 'm' and c[0] == 'f'
            if i < 4:
                out.append([('K' if k == 'x' and not byref else 'k', i)])
            else:
                out.append([('s', s)])
                s += 1
            continue
        k = kind64(c)
        if k in ('g', 'x') or (c[0] == 's' and k != 'm'):
            need_g = sum(1 for ch in k if ch in 'gi')
            need_x = sum(1 for ch in k if ch == 'x')
            if g + need_g <= 6 and x + need_x <= 8:
                loc = []
                for ch in k:
                    if ch in 'gi':
                        loc.append(('g', g))
                        g += 1
                    elif ch == 'x':
                        loc.append(('x', x))
                        x += 1
                out.append(loc)
                continue
        n = max(1, (size64(c) + 7) // 8)
        if c[0] in 'fs' and size64(c) > 8 and s % 2 and k == 'm' and c[0] == 'f':
            s += 1                                  # (a long double is 16-aligned on the stack)
        out.append([('s', s + j) for j in range(n)])
        s += n
    return out


def compare64(d, c, abi):
    """compare() with x86-64's rules (see the module text)"""
    dret, dpar, dvar, _ = d
    cret, cpar, cvar, cproto = c
    kinds = set()
    if not cproto:
        return kinds
    dl, cl = locations(dpar, abi), locations(cpar, abi)
    at = {}
    for j, locs in enumerate(cl):
        at.setdefault(locs[0], j)
    for i, a in enumerate(dpar):
        j = at.get(dl[i][0])
        if j is None:
            # Microsoft x64: the same slot written as the other kind of register
            other = {'k': 'K', 'K': 'k'}.get(dl[i][0][0])
            kinds.add('reorder' if other and (other, dl[i][0][1]) in at else 'missing')
            continue
        b = cpar[j]
        if a == b:
            continue
        if dl[i] != cl[j]:
            kinds.add('struct' if a[0] == 's' or b[0] == 's' else 'words')
            continue
        if a[0] == 's' or b[0] == 's' or a[0] == 'v' or b[0] == 'v':
            kinds.add('struct')
        elif (a[0] == 'f') != (b[0] == 'f') or (a[0] == 'f' and a != b):
            kinds.add('words')
        elif a == 'p' and b != 'p' and size64(b) < 8:
            kinds.add('pointer')                    # the callee takes a pointer, the caller passes an int
        elif b == 'p' and a != 'p' and size64(a) < 8:
            kinds.add('pointer')                    # a pointer passed where the callee reads an int
        elif size64(a) == 8 and size64(b) < 8:
            kinds.add('widen')
    if cret != 'v' and dret != 'v' and cret != dret:
        if kind64(cret) != kind64(dret) or cret[0] in 'sv' or dret[0] in 'sv':
            kinds.add('ret')
        elif cret[0] == 'f' or dret[0] == 'f':
            kinds.add('ret')                        # float against double
        elif (cret == 'p') != (dret == 'p') and min(size64(cret), size64(dret)) < 8:
            kinds.add('pointer')
        elif size64(cret) > size64(dret):
            kinds.add('ret')
    return kinds


# The C library's functions that take a size_t (8 bytes on x86-64), as definitions (return, parameters, variadic,
# prototyped): a game unit's own declaration with `unsigned int` there passes a 4-byte value whose upper half the
# library reads (pc_link.py --m64 compares calls with these where no object defines the name).
LIBC64 = {
    'memcpy': ('p', ['p', 'p', 'i8u'], False, True), 'memmove': ('p', ['p', 'p', 'i8u'], False, True),
    'memset': ('p', ['p', 'i4s', 'i8u'], False, True), 'memcmp': ('i4s', ['p', 'p', 'i8u'], False, True),
    'strncpy': ('p', ['p', 'p', 'i8u'], False, True), 'strncmp': ('i4s', ['p', 'p', 'i8u'], False, True),
    'strncat': ('p', ['p', 'p', 'i8u'], False, True), 'memchr': ('p', ['p', 'i4s', 'i8u'], False, True),
    'snprintf': ('i4s', ['p', 'i8u', 'p'], True, True), 'vsnprintf': ('i4s', ['p', 'i8u', 'p', 'p'], False, True),
    'qsort': ('v', ['p', 'i8u', 'i8u', 'p'], False, True), 'bsearch': ('p', ['p', 'p', 'i8u', 'i8u', 'p'], False, True),
    'fread': ('i8u', ['p', 'i8u', 'i8u', 'p'], False, True), 'fwrite': ('i8u', ['p', 'i8u', 'i8u', 'p'], False, True),
    'read': ('i8s', ['i4s', 'p', 'i8u'], False, True), 'write': ('i8s', ['i4s', 'p', 'i8u'], False, True),
    'strlen': ('i8u', ['p'], False, True), 'strcpy': ('p', ['p', 'p'], False, True),
    'strcmp': ('i4s', ['p', 'p'], False, True), 'strcat': ('p', ['p', 'p'], False, True),
    'strchr': ('p', ['p', 'i4s'], False, True), 'strrchr': ('p', ['p', 'i4s'], False, True),
    'strstr': ('p', ['p', 'p'], False, True), 'sprintf': ('i4s', ['p', 'p'], True, True),
    'printf': ('i4s', ['p'], True, True),
}


def compare(d, c, abi='i386'):
    """Kinds of disagreement between definition d and caller declaration c that need a shim (empty: none)."""
    if abi in ABI64:
        return compare64(d, c, abi)
    dret, dpar, dvar, _ = d
    cret, cpar, cvar, cproto = c
    kinds = set()
    if not cproto:
        return kinds
    for di, ci in arg_map(d, c):
        if ci is None:
            kinds.add('missing')
            continue
        a, b = dpar[di], cpar[ci]
        if di != ci:
            kinds.add('reorder')                   # int and float arguments interleaved differently
        if a == b:
            continue
        if a[0] == 's' or b[0] == 's':
            kinds.add('struct')                    # by-value struct against something else: listed, not shimmed
        elif words(a) != words(b) or (a[0] == 'f') != (b[0] == 'f'):
            kinds.add('words')
        elif a[0] == 'i' and b[0] in 'ip' and width(a) > width(b):
            kinds.add('widen')
    # i386 returns a float on the x87 register stack. A caller that declared the function void or integer never
    # pops it, and eight such calls later every float return overflows the stack and reads back as the default
    # NaN; a caller that expects a float from a void or integer function pops an empty stack. On the EE both are
    # harmless ($f0 is simply ignored or stale), and matched declarations do disagree this way.
    if (dret[0] == 'f') != (cret[0] == 'f'):
        kinds.add('ret')
    if cret != 'v' and cret != dret and dret != 'v':   # a void callee leaves garbage on the EE too
        if (cret[0] == 's') != (dret[0] == 's') or ee_class(cret) != ee_class(dret):
            kinds.add('ret')
        elif cret[0] == 's' or cret[0] == 'f' or dret[0] == 'f':
            kinds.add('ret')
        elif width(cret) > width(dret) or (width(cret) == 8) != (width(dret) == 8):
            kinds.add('ret')
    return kinds


def ctype(c):
    if c == 'v':
        return 'void'
    if c == 'p':
        return 'void *'
    if c[0] == 's':
        return 'struct dw2_s%s' % c[1:].split(':')[0]
    if c[0] == 'v':
        return 'int __attribute__((vector_size(%s)))' % c[1:]
    if c[0] == 'f':
        return {'f4': 'float', 'f8': 'double'}.get(c, 'long double')
    w, s = int(c[1:-1]), c[-1]
    base = {1: 'char', 2: 'short', 4: 'int', 8: 'long long'}.get(w, 'int')
    return ('unsigned ' if s == 'u' else 'signed ' if w == 1 else '') + base


def cu_source(obj):
    """the source file an object was compiled from (its compile unit's name), or None"""
    out = subprocess.run(['readelf', '--debug-dump=info', '--dwarf-depth=1', obj], capture_output=True, text=True,
                         errors='replace').stdout
    for line in out.splitlines():
        m = ATTR.match(line)
        if m and m.group(1) == 'DW_AT_name':
            return sval(m.group(2).strip())
    return None


def short_calls(text, fn, want):
    """[(line, arguments passed)] for the calls of fn in C source text that pass fewer than `want` arguments.
    A declaration (the name after a type name or `*`) is not a call."""
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group()), text, flags=re.S)
    text = re.sub(r'//[^\n]*', '', text)
    text = re.sub(r'"(?:[^"\\\n]|\\.)*"', '""', text)
    out = []
    for m in re.finditer(r'(?<![\w$])%s\s*\(' % re.escape(fn), text):
        before = text[max(0, m.start() - 80):m.start()].rstrip()
        w = re.search(r'([A-Za-z_]\w*|\*)$', before)
        if w and w.group(1) not in ('return', 'else', 'do', 'case', 'sizeof'):
            continue
        i, depth, n, any_ = m.end(), 1, 0, False
        while i < len(text) and depth:
            ch = text[i]
            if ch in '([{':
                depth += 1
            elif ch in ')]}':
                depth -= 1
            elif ch == ',' and depth == 1:
                n += 1
            elif not ch.isspace():
                any_ = True
            i += 1
        passed = n + 1 if any_ else 0
        if passed < want:
            out.append((text.count('\n', 0, m.start()) + 1, passed))
    return out


def struct_decls(classes):
    sizes = sorted({int(c[1:].split(':')[0]) for c in classes if c[0] == 's'})
    return ['struct dw2_s%d { unsigned char b[%d]; };' % (n, max(n, 1)) for n in sizes]
