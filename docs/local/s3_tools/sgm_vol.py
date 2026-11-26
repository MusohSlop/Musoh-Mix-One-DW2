import sys, itertools; sys.argv = ['x', '../sgm/d52.sched2']; import dsx, sgm_s2x as s2x
ch = dsx.M0['chain']; MEM = [u for u in ch if dsx.M0['T'][u]['unit'] == 'memory' and u != 267]
ST = {352, 308, 322, 330, 344}
def edges(V, ldld):
    V = [u for u in ch if u in V]; m = []
    for i, a in enumerate(V):
        for b in V[i + 1:]:
            if a in ST and b in ST: k = 'A'
            elif a in ST: k = 'T'
            elif b in ST: k = 'A'
            else:
                if not ldld: continue
                k = 'A'
            m.append(('add', a, b, k))
    return m
prems = {'bar': [('mv', 260, 5), ('bar', 279)], 'ph': [('add', 279, u, 'A') for u in (289, 260, 299)], 'none': []}
def main():
    best = []
    
    for alat in (1, None):
        s2x.ALAT = alat
        for pn, pre in prems.items():
            for r in range(1, len(MEM) + 1):
                for V in itertools.combinations(MEM, r):
                    for ldld in (0, 1):
                        n, kt, o, L = dsx.run(pre + edges(V, ldld))
                        best.append((n, -kt, str(alat), pn, V, ldld))
    best.sort(reverse=True)
    for b in best[:15]: print(b)
if __name__ == "__main__": main()
