"""vr.py VARFILE: VARFILE defines UNIT, ARGS, BASE (path or None), V = {name: [(old,new),...]}. Prints score per variant."""
import sys,subprocess,re,os,tempfile
from concurrent.futures import ThreadPoolExecutor
ns={}; exec(open(sys.argv[1]).read(),ns)
R='/home/dw2/wt/s2/'; U=ns['UNIT']; ext=ns.get('EXT','.c')
src=open(ns.get('BASE') or R+U+ext).read()
D=os.path.dirname(os.path.abspath(sys.argv[1]))+'/'
def one(it):
    n,reps=it; s=src
    for a,b in reps:
        if s.count(a)!=1: return n,'REPL %d: %s'%(s.count(a),a[:50])
        s=s.replace(a,b)
    f=D+'v_'+n+ext; open(f,'w').write(s)
    r=subprocess.run(['python3','/home/dw2/dw2-cache/s2/t.py',U,'--src',f,'--quiet',*ns.get('ARGS',[])],capture_output=True,text=True)
    m=re.findall(r'score (\d+.*)',r.stdout)
    return n,(m[0] if m else 'ERR '+(r.stdout+r.stderr)[-200:])
with ThreadPoolExecutor(5) as ex:
    for n,r in ex.map(one,ns['V'].items()): print(n,r)
