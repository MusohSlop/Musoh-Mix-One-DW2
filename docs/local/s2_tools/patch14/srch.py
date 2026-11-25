import itertools,subprocess,sys,re,os
H='/home/dw2/dw2-cache/s2/hE/'
src=open(H+'b0.c').read()
top=src[src.index(' mosaic=FramePacket'):src.index(' for(id=0;id<256')]
f={'m':'mosaic','n':'normal','f':'fixed','r':'restore'}
fld={'m':'mosaic','n':'normal','f':'fixed_dither','r':'restore_dither'}
forms={
 'A':lambda k:f"{f[k]}=FramePacket(view->{fld[k]},frame);",
 'B':lambda k:f"{f[k]}=view->{fld[k]}+frame;",
 'C':lambda k:f"{f[k]}=&view->{fld[k]}[frame];",
 'D':lambda k:f"{f[k]}=view->{fld[k]};{f[k]}+=frame;",
}
def run(s,tag):
    p=H+'s_%s.c'%tag
    open(p,'w').write(s)
    r=subprocess.run(['python3','/home/dw2/dw2-cache/s2/t.py','src/game_c/044_kanji/KPutsVifTrans','--src',p,'--cc1',H+'cc1_e','--quiet'],capture_output=True,text=True,env=dict(os.environ,DW2_EQDEAD='1'))
    m=re.search(r'score (\d+)',r.stdout)
    return (int(m.group(1)) if m else 9999), r.stdout.strip()[-110:]
if __name__=='__main__':
    res=[]
    for fm in sys.argv[1:]:
        for o in itertools.permutations('mnfr'):
            st=' '.join(forms[fm](k) for k in o)
            sc,t=run(src.replace(top,' '+st+'\n'),'x')
            res.append((sc,fm,''.join(o),t))
    res.sort()
    for x in res[:14]: print(x)
