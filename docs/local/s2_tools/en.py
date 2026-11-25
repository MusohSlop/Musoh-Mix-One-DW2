import itertools,subprocess,re,os,sys
from concurrent.futures import ThreadPoolExecutor
U='src/game_cpp/098_feffect/AddStripSpr__9CEffect2DPUiUi'
S=open('/home/dw2/wt/s2/'+U+'.cpp').read()
a=S.index('*pkt++ = DmaCnt'); b=S.index('        j = 0;\n'); c=b+len('        j = 0;\n')
W='/home/dw2/dw2-cache/s2/r110/en'; os.makedirs(W,exist_ok=True)
jobs=[]
for pn,pre in {'lit':'*pkt++ = 0;\n','u':'u1 = 0;\n*pkt++ = u1;\n','v':'*(void **)pkt++ = 0;\n','z':'*pkt++ = 0;\n'}.items():
  for items in (['U','T0','T1','D','A','J'],['U','T0','T1','D','A2','B2','J']):
    for o in itertools.permutations(items):
      if o.index('U')>o.index('D'): continue
      if 'A2' in o and o.index('A2')>o.index('B2'): continue
      if 'A2' in o and not(o.index('A2')<o.index('D')<o.index('B2')): continue
      if 'J' in o and o.index('J') not in (len(o)-1,0): continue
      cur=4; out=['unsigned int u1;','*pkt++ = DmaCnt | StripQwords;',pre.strip(),'*pkt++ = VifFlusha;','unsigned int *direct = pkt++;']
      for t in o:
        if t=='U': out.append('u1 = VifDirect | StripQwords;' if pn!='z' else 'u1 = VifDirect; u1 |= StripQwords;')
        elif t=='T0': out.append('((u64 *)pkt)[%d] = StripTag;'%((4-cur)//2))
        elif t=='T1': out.append('((u64 *)pkt)[%d] = StripRegisters;'%((6-cur)//2))
        elif t=='D': out.append('*direct = u1;')
        elif t=='A': out.append('pkt += 4;'); cur=8
        elif t in('A2','B2'): out.append('pkt += 2;'); cur+=2
        else: out.append('j = 0;')
      jobs.append((pn+'_'+'.'.join(o),S[:a]+'\n'.join(out)+'\n'+S[c:]))
def one(x):
    n,s=x; f=W+'/%d.cpp'%jobs.index(x); open(f,'w').write(s)
    r=subprocess.run(['nice','python3','/home/dw2/dw2-cache/s2/t.py',U,'--src',f,'--full'],capture_output=True,text=True).stdout
    m=re.search(r'score (\d+)',r); os.remove(f)
    hdr=[]
    for l in r.split('\n'):
        k=re.search(r'\b(5[89a-f][0-9a-f]|60[0-9a-f]) [0-9a-f]{8} (.*?)(?:  |$)',l[58:])
        if k: hdr.append(k.group(2))
    t=' ; '.join(hdr)
    nl=len(re.findall(r'lw \w+,113\d\d\(sp\)',t))
    seq=' '.join('sd' if h.startswith('sd') else 'sw' for h in hdr if re.match(r'sd|sw \w+,0\(a\d\)',h))
    return int(m.group(1)) if m else 99999,nl,seq,n
with ThreadPoolExecutor(5) as ex: R=sorted(ex.map(one,jobs))
open('/home/dw2/dw2-cache/s2/r110/en.out','w').write('\n'.join('%d %d [%s] %s'%x for x in R))
print(len(R))
