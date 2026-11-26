import sys,subprocess,re
f=sys.argv[1]; cv=sys.argv[2] if len(sys.argv)>2 else '2.9-ee-990721-divnop-1104-edetach'
lo=int(sys.argv[3],16) if len(sys.argv)>3 else 0x15c; hi=int(sys.argv[4],16) if len(sys.argv)>4 else 0x2d0
r=subprocess.run(['python3','/home/dw2/dw2-cache/s2/t.py','src/game_c/044_kanji/KMakeSp','--src',f,'--cv',cv],capture_output=True,text=True,cwd='/home/dw2/wt/s2')
for l in r.stdout.splitlines():
    if l.startswith("score") or "compiled size" in l: print(l[:150]); continue
    if len(l)<70: continue
    a=l[:6].strip(); b=l[60:67].strip()
    try: ad=int(a or b.split()[0] if False else (a if a else l[62:67]),16)
    except: continue
    if lo<=ad<hi:
        L=l[16:58].rstrip(); R=l[78:118].rstrip(); m=l[60]
        print('%-34s %s %s'%(L[:34],m,R[:34]))
