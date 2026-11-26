import json,glob,collections,sys
for tu in sys.argv[1:]:
    c=collections.defaultdict(list)
    for f in glob.glob(f'src/{tu}/*.unit.json'):
        d=json.load(open(f,encoding='utf8'))
        if d['state']=='exact': c[' '.join(d['compile'])].append(f.replace(chr(92),'/').split('/')[-1][:-10])
    print(tu)
    for k,v in c.items(): print('  ',len(v),k,v[:5])
