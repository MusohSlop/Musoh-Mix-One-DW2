# mut4.py (s3): register-pin mutations for hcp.py. Exec'd after mut3.py.
# Var pins live as marker lines "    //PIN v N\n" in the region; render() turns each into a
# `register <type> v asm("$N"); /* FAKEMATCH */` declaration next to v's own declaration.
# HI pins rewrite a shifted store line into a `register unsigned short h_ asm("$N")` block.
import re, random
PINVARS = ['ly', 'left', 'top', 'right', 'bottom', 'q', 'id', 'first', 'last', 'u0', 'v0', 'u1', 'v1',
           'fr', 'fc', 'lr', 'lc', 'w']
ORIGREG = {'ly': 17, 'left': 6, 'top': 9, 'right': 2, 'bottom': 3, 'q': 7, 'id': 11, 'first': 4, 'last': 2,
           'fr': 4, 'fc': 5}
REGS = [2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 17, 24, 25]
PIN_P = float(os.environ.get('HC_PIN', '0.3'))
MARK = re.compile(r'^\s*//PIN (\w+) (\d+)\s*$')
STORE = re.compile(r'^(\s*)((?:sprite->vertex\[\d\]\.(?:xyz\.[xy]|uv\.[uv]) = )+)(.+ << 4);(.*)$')
HIPIN = re.compile(r'^(\s*)\{ register unsigned short h_ asm\("\$(\d+)"\) = (.+ << 4); /\* FAKEMATCH \*/ (.*= )h_; \}(.*)$')

def render(full):
    pins = {}
    keep = []
    for l in full.splitlines(True):
        m = MARK.match(l)
        if m: pins[m.group(1)] = int(m.group(2))
        else: keep.append(l)
    full = ''.join(keep)
    f0 = full.index('{', full.index('void KMakeSp(')) + 1
    for v, r in pins.items():
        m = re.compile(r'(?<![\w])((?:unsigned )?int) ([\w ,]*?(?<![\w])%s(?![\w])[\w ,]*);' % v).search(full, f0)
        if not m: return None
        rest = [x.strip() for x in m.group(2).split(',') if x.strip() != v]
        new = ('%s %s; ' % (m.group(1), ', '.join(rest)) if rest else '') + \
              'register %s %s asm("$%d"); /* FAKEMATCH */' % (m.group(1), v, r)
        full = full[:m.start()] + new + full[m.end():]
    return full

_old_mutate3 = mutate
def mutate(lines):
    if random.random() >= PIN_P:
        return _old_mutate3(lines)
    L = lines[:]
    pins = {MARK.match(l).group(1): j for j, l in enumerate(L) if MARK.match(l)}
    k = random.random()
    if os.environ.get('HC_NOVAR'): k = 0.6 + 0.4 * k   # HI pins only (s2 owns int var pins)
    if k < 0.45:                         # add or change a var pin
        v = random.choice(PINVARS)
        r = ORIGREG[v] if v in ORIGREG and random.random() < 0.5 else random.choice(REGS)
        if v in pins: L[pins[v]] = '    //PIN %s %d\n' % (v, r)
        else: L.insert(random.randrange(len(L) + 1), '    //PIN %s %d\n' % (v, r))
        return L
    if k < 0.6:                          # drop a var pin
        if not pins: return None
        del L[random.choice(list(pins.values()))]
        return L
    if k < 0.85:                         # HI pin a shifted store (or change its register)
        idx = [j for j, l in enumerate(L) if STORE.match(l) or HIPIN.match(l)]
        if not idx: return None
        j = random.choice(idx); r = random.choice(REGS)
        m = HIPIN.match(L[j])
        if m:
            L[j] = '%s{ register unsigned short h_ asm("$%d") = %s; /* FAKEMATCH */ %sh_; }%s\n' % (m.group(1), r, m.group(3), m.group(4), m.group(5).rstrip('\n'))
        else:
            m = STORE.match(L[j].rstrip('\n'))
            L[j] = '%s{ register unsigned short h_ asm("$%d") = %s; /* FAKEMATCH */ %sh_; }%s\n' % (m.group(1), r, m.group(3), m.group(2), m.group(4))
        return L
    idx = [j for j, l in enumerate(L) if HIPIN.match(l)]   # undo a HI pin
    if not idx: return None
    j = random.choice(idx); m = HIPIN.match(L[j].rstrip('\n'))
    L[j] = '%s%s%s;%s\n' % (m.group(1), m.group(4), m.group(3), m.group(5))
    return L
