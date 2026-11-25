import json,subprocess,sys,os,tempfile,concurrent.futures as cf
V=json.load(open(sys.argv[1])); unit=sys.argv[2]; pat=sys.argv[3] if len(sys.argv)>3 else None
D=tempfile.mkdtemp()
def f(k):
    ext='.cpp' if 'game_cpp' in unit else '.c'
    q=D+'/'+k+ext; open(q,'w').write(V[k])
    o=subprocess.run(['python3','/home/dw2/dw2-cache/s2/t.py',unit,'--src',q,'--full']+sys.argv[4:],capture_output=True,text=True)
    open('/home/dw2/dw2-cache/s2/r114/o2_%s.txt'%k,'w').write(o.stdout+o.stderr)
    L=o.stdout.strip().split('\n')
    return k,L[0].split('orig')[-1].strip(),L[-1],[x for x in L if pat and pat in x]
with cf.ThreadPoolExecutor(6) as ex:
    for k,a,b,m in ex.map(f,V):
        print(k,'|',a[-40:],'|',b)
        for x in m: print('     ',x[:125])
