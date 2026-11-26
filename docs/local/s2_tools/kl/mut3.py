_old_mutate2 = mutate
TOK = r'[A-Za-z_][\w.]*(?:\[[^\]]*\])?(?:\.[\w]+|->[\w]+)*'
def mutate(lines):
    k = random.random()
    if k < 0.15:
        L = lines[:]; i = random.randrange(len(L)); l = L.pop(i)
        if l.count('{') != l.count('}'): return None
        L.insert(random.randrange(len(L) + 1), l); return L
    if k < 0.30:
        L = lines[:]
        occ = [(j, m) for j, l in enumerate(L) if not l.strip().startswith(('__asm__', '{ int dmy', '{ int t, dmy'))
               for m in re.finditer(r'(%s|\([^()]*\)) \+ (%s|\([^()]*\))' % (TOK, TOK), l)]
        if not occ: return None
        j, m = random.choice(occ)
        l = L[j]; L[j] = l[:m.start()] + m.group(2) + ' + ' + m.group(1) + l[m.end():]
        if '/* FAKEMATCH */' not in L[j]: L[j] = L[j].rstrip('\n') + ' /* FAKEMATCH */\n'
        return L
    return _old_mutate2(lines)
