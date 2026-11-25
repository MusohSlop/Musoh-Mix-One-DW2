"""install.py UNIT(no suffix) SRCFILE KEY NOTE [cv av]: write a MATCH source + sidecar (state exact, no score/blocker)."""
import json,sys
u,src,key,note=sys.argv[1:5]; raw=open(u+'.unit.json').read(); d=json.loads(raw)
ext='.cpp' if 'c++' in d['compile'] else '.c'
open(u+ext,'w',newline='\n').write(open(src).read())
d['state']='exact'; d.pop('score',None); d.pop('blocker',None)
if len(sys.argv)>6:
    c=d['compile']; c[c.index('--compiler-version')+1]=sys.argv[5]; c[c.index('--assembler-version')+1]=sys.argv[6]
d[key]=note
open(u+'.unit.json','w',newline='\n').write(json.dumps(d,indent=1 if raw.startswith('{\n "') else 2)+'\n')
