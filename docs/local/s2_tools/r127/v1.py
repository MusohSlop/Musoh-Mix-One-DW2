import sys,subprocess,re,os
B="/home/dw2/dw2-cache/s2/r127/"
s=open(B+"b101.c").read()
V={}
V['ly17']=s.replace("{ int w, q, ly;","{ int w, q; register int ly asm(\"$17\");")
V['ly17u']=s.replace("{ int w, q, ly;","{ int w, q; register unsigned int ly asm(\"$17\");")
for k,v in V.items():
    assert v!=s,k
    open(B+k+".c","w").write(v)
    r=subprocess.run(['python3','/home/dw2/dw2-cache/s2/t.py','src/game_c/044_kanji/KMakeSp','--src',B+k+'.c','--cv','2.9-ee-990721-divnop-1104-edetach'],capture_output=True,text=True,cwd='/home/dw2/wt/s2')
    sc=re.findall(r'score (\d+)',r.stdout); sz=re.findall(r'compiled size (\d+)',r.stdout)
    print(k,sc,sz,r.stderr[-300:] if not sc else '')
