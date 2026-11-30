#!/usr/bin/env python3
"""PC port: argument shims between callers and callees whose prototypes disagree (used by pc_link.py).

On the EE every integer and pointer argument is one 64-bit register and 32-bit values are held sign-extended,
so a caller that declares `f(void*, int, int)` for a definition `f(void*, short, u64)` passes the right values:
the matched units carry many such pairs (a prototype is written to reproduce the original code, not to agree
with the definition). On the 32-bit PC (cdecl) arguments are stack words: a 64-bit argument takes two, and a
callee reading an int where the caller stored a short sees garbage upper bits. Such calls break.

The compile keeps DWARF (-g). For every object this module reads the external definitions and the declarations
that call sites name (DW_TAG_call_site's DW_AT_call_origin), reduces each signature to its i386 meaning, and
compares a caller's declaration with the callee's definition (names after pc_link's renaming). Where they
disagree, a generated C shim with the caller's prototype converts the arguments as the EE would have and calls
the definition; the caller object's reference is redirected to the shim. Game sources are not changed.

Needs a shim (`kinds` in the report):
  reorder   int and float arguments interleave differently: on the EE integers fill $4.. and floats $f12.. each
            in order, so `f(int, float)` and `f(float, int)` are the same call there (the shim maps them so)
  words     an argument takes a different number of stack words (64-bit against 32-bit, float against double)
  widen     the callee's integer argument is wider than the caller's (the EE would have extended it)
  missing   the callee reads more arguments of a register file than the caller passes (the shim passes 0)
  ret       the callee's return is narrower than what the caller reads, or float against integer
  struct    a by-value struct argument against another type or size (listed for review, not shimmed)
Unprototyped calls (`f()` in C) cannot be shimmed by signature; those whose definition takes a 64-bit, float or
struct argument are listed as `unprototyped` for review.

An unprototyped call that passes fewer arguments than the definition takes is refused (pc_link.py stops): on the
EE it works when the registers happen to hold the values, and matched code does that on purpose (BowAiming ends
in `BowLockOn()` with the player still in $a0); on the PC the callee reads stack words nobody wrote. The source
gives such a call its arguments under a PC guard. `short_calls` finds them from the unit's source text.
"""
import hashlib, os, re, subprocess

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


def tclass(dies, off, depth=0):
    """The i386 meaning of a type: 'v', 'i<size><s|u>', 'p', 'f<size>', 's<size>'."""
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
        if size is None:
            spec = attr(dies, off, 'DW_AT_byte_size', follow=('DW_AT_specification', 'DW_AT_signature'))
            size = int(spec.split()[0], 0) if spec else 0
        return 's%d' % size
    if t == 'DW_TAG_ptr_to_member_type':
        return 's8' if dies.get(ref(d['attrs'].get('DW_AT_type')), {}).get('tag') == 'DW_TAG_subroutine_type' else 'p'
    if t == 'DW_TAG_array_type':
        return 'p'
    return 'i4s'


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
    defs, calls = {}, {}
    for off, d in dies.items():
        if d['tag'] == 'DW_TAG_subprogram' and 'DW_AT_declaration' not in d['attrs'] and \
                ('DW_AT_low_pc' in d['attrs'] or 'DW_AT_ranges' in d['attrs']) and \
                attr(dies, off, 'DW_AT_external') is not None:
            n = name_of(dies, off)
            if n:
                defs[n] = signature(dies, off)
        elif d['tag'] in ('DW_TAG_call_site', 'DW_TAG_GNU_call_site'):
            o = ref(d['attrs'].get('DW_AT_call_origin') or d['attrs'].get('DW_AT_abstract_origin'))
            if o in dies and 'DW_AT_declaration' in dies[o]['attrs']:
                n = name_of(dies, o)
                if n and n not in calls:
                    calls[n] = signature(dies, o)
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


def compare(d, c):
    """Kinds of disagreement between definition d and caller declaration c that need a shim (empty: none)."""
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
        return 'struct dw2_s%s' % c[1:]
    if c[0] == 'f':
        return {'f4': 'float', 'f8': 'double'}.get(c, 'long double')
    w, s = int(c[1:-1]), c[-1]
    base = {1: 'char', 2: 'short', 4: 'int', 8: 'long long'}.get(w, 'int')
    return ('unsigned ' if s == 'u' else 'signed ' if w == 1 else '') + base


def convert(expr, src, dst):
    """C expression converting a value of class src to class dst, as the EE's registers would."""
    if src == dst:
        return expr
    if dst[0] == 's' or src[0] == 's':
        return expr if src == dst else '(%s){0}' % ctype(dst)
    if dst == 'p':
        return '(void *)(int)%s' % expr if src[0] == 'i' else '(void *)(int)(%s)' % expr
    if src == 'p':
        return '(%s)(int)%s' % (ctype(dst), expr)
    if dst[0] == 'i' and width(dst) == 8 and src[0] == 'i' and width(src) == 4:
        return '(%s)(int)%s' % (ctype(dst), expr)      # 32-bit values are held sign-extended in EE registers
    return '(%s)%s' % (ctype(dst), expr)


def zero(c):
    return '(%s){0}' % ctype(c) if c[0] == 's' else '(%s)0' % ctype(c)


def shim_name(target, csig, forward=None):
    key = (target, csig, sorted(forward.items())) if forward else (target, csig)
    h = hashlib.sha1(repr(key).encode()).hexdigest()[:8]
    return 'dw2_abi_%s_%s' % (re.sub(r'[^A-Za-z0-9_]', '_', target)[:60], h)


def forward_map(dsig, csig, osig):
    """{callee parameter index: stack word of the calling function's own arguments} for the parameters a call
    does not pass but the calling function received in the same EE register.

    On the EE a function can hand its incoming $a0.. or $f12.. to a callee without naming them: nothing touched
    the registers in between. Matched units do this (`void ChargeOfView_Target(void)` calls
    `ChaseOfView(-220, 500, 700, 12)`, whose first two parameters are the pointers set_camera_player passed to
    ChargeOfView_Target). osig is the calling function as other units declare it, with the parameters its
    definition leaves out; on i386 those callers pushed them, and the shim reads them from the calling function's
    frame (game units are compiled with frame pointers and without sibling calls for this)."""
    if not osig:
        return {}
    out = {}
    ds, os_ = ee_slots(dsig[1]), ee_slots(osig[1])
    for di, ci in arg_map(dsig, csig):
        if ci is not None:
            continue
        k = ee_class(dsig[1][di])
        n = ds[k].index(di)
        if n >= len(os_[k]):
            continue
        oi = os_[k][n]
        if words(osig[1][oi]) != 1 or words(dsig[1][di]) != 1:
            continue
        out[di] = sum(words(p) for p in osig[1][:oi])
    return out


def calling_functions(obj, symbol):
    """Names of the functions in object file obj whose code calls symbol."""
    r = subprocess.run(['objdump', '-dr', '--no-show-raw-insn', obj], capture_output=True, text=True,
                       env=dict(os.environ, LC_ALL='C'))
    found, cur = [], None
    for line in r.stdout.splitlines():
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', line)
        if m:
            cur = m.group(1)
            continue
        m = re.search(r'R_386_(?:PC32|PLT32)\s+(\S+)', line)
        if m and m.group(1) == symbol and cur and cur not in found:
            found.append(cur)
    return found


def shim_code(target, dsig, csig, shim, forward=None):
    dret, dpar, dvar, _ = dsig
    cret, cpar, cvar, _ = csig
    k = shim[len('dw2_abi_'):]
    proto = ', '.join(ctype(p) for p in dpar) or 'void'
    if dvar:
        proto = (proto + ', ...') if dpar else '...'
    lines = ['%s dw2_t_%s(%s) __asm__("%s");' % (ctype(dret), k, proto, target)]
    params = ', '.join('%s a%d' % (ctype(p), i) for i, p in enumerate(cpar)) or 'void'
    args = []
    for di, ci in arg_map(dsig, csig):
        if ci is not None:
            args.append(convert('a%d' % ci, cpar[ci], dpar[di]))
        elif forward and di in forward:               # the calling function's own argument (forward_map)
            word = '((unsigned int *)__builtin_frame_address(1))[%d]' % (2 + forward[di])
            args.append('(*(float *)&%s)' % word if dpar[di] == 'f4' else '(%s)%s' % (ctype(dpar[di]), word))
        else:
            args.append(zero(dpar[di]))
    if dvar:
        args += ['a%d' % i for i in range(len(dpar), len(cpar))]
    call = 'dw2_t_%s(%s)' % (k, ', '.join(args))
    lines.append('%s %s(%s) __asm__("%s");' % (ctype(cret), 'dw2_s_' + k, params, shim))
    if cret == 'v':
        body = '%s;' % call
    elif dret == 'v' or ee_class(cret) != ee_class(dret) or (cret[0] == 's') != (dret[0] == 's'):
        body = '%s; return %s;' % (call, zero(cret))    # the EE caller read a register the callee never set
    else:
        body = 'return %s;' % convert(call, dret, cret)
    lines.append('%s %s(%s) { %s }' % (ctype(cret), 'dw2_s_' + k, params, body))
    return lines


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
    sizes = sorted({int(c[1:]) for c in classes if c[0] == 's'})
    return ['struct dw2_s%d { unsigned char b[%d]; };' % (n, max(n, 1)) for n in sizes]
