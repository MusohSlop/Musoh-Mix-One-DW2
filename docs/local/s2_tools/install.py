"""install.py UNIT(no suffix) SRCFILE KEY NOTE [cv av]: write a MATCH source + sidecar (state exact, no score/blocker).
The source is read and checked before anything is written, so a missing or empty file never truncates the unit."""
import json,os,sys
u,src,key,note=sys.argv[1:5]; raw=open(u+'.unit.json').read(); d=json.loads(raw)
ext='.cpp' if 'c++' in d['compile'] else '.c'
text=open(src).read()
if len(text.strip())<40 or '{' not in text or '}' not in text:
    sys.exit('refused: %s is empty or has no function body (%d chars)'%(src,len(text)))
def put(path,s):
    t=path+'.new'
    with open(t,'w',newline='\n') as f: f.write(s)
    if os.path.getsize(t)==0: os.remove(t); sys.exit('refused: empty write '+path)
    os.replace(t,path)
d['state']='exact'; d.pop('score',None); d.pop('blocker',None)
if len(sys.argv)>6:
    c=d['compile']; c[c.index('--compiler-version')+1]=sys.argv[5]; c[c.index('--assembler-version')+1]=sys.argv[6]
d[key]=note
put(u+ext,text)
put(u+'.unit.json',json.dumps(d,indent=1 if raw.startswith('{\n "') else 2)+'\n')
