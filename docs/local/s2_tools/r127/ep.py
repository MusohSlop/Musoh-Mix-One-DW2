import sys,re,subprocess,itertools,os
from concurrent.futures import ThreadPoolExecutor
B='/home/dw2/dw2-cache/s2/r127/'
sys.path.insert(0,'/home/dw2/dw2-cache/s2/kl'); import sem
T=open('/home/dw2/wt/s2/src/game_c/044_kanji/KMakeSp.c').read(); REF=sem.region(T); DREF=sem.decls(T)
def sc(src,tag):
    f=B+'ep/'+tag+'.c'; open(f,'w').write(src)
    if not sem.check(REF,sem.region(src),DREF,sem.strip(sem.decls(src)))[0]: return (10**6,tag)
    r=subprocess.run(['python3','/home/dw2/dw2-cache/s2/t.py','src/game_c/044_kanji/KMakeSp','--src',f,'--cv','2.9-ee-990721-divnop-1104-edetach'],capture_output=True,text=True,cwd='/home/dw2/wt/s2')
    s=re.findall(r'score (\d+)',r.stdout); z=re.findall(r'compiled size (\d+)',r.stdout)
    return (int(s[0])+(0 if z and z[0]=='840' else 1000) if s else 10**6, tag)
os.makedirs(B+'ep',exist_ok=True)
V={}
for base in ['bk126','b101','bly']:
    s=open(B+base+'.c').read(); a=s.index('    KPutsSetRGBAll'); a=s.index('\n',a)+1; b=s.index('    if (mode)')
    for F,regs in [('kc.last_x',[14,12]),('kc.moji_h',[8]),('kc.moji_w',[10,8]),('kc.cursor_y',[15]),('kc.sp_enabled',[11])]:
        occ=[m.start() for m in re.finditer(re.escape(F)+r'(?![\w])',s[a:b])]
        for i,o in enumerate(occ):
            for r in regs:
                typ='unsigned int' if 'moji' in F else 'int'
                rep='({ register %s t_ asm("$%d") = %s; __asm__("" : "+r"(t_)); t_; })'%(typ,r,F)
                p=a+o; V['%s_%s%d_%d'%(base,F[3:],i,r)]=s[:p]+rep+s[p+len(F):]
with ThreadPoolExecutor(8) as ex: res=sorted(ex.map(lambda kv: sc(kv[1],kv[0]),V.items()))
for x in res[:15]: print(x)
print(len(res))
