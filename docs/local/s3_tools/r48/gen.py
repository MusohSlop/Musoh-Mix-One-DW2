import sys, itertools
S=r"C:/Users/grays/AppData/Local/Temp/claude/d0106eca2cdaa095/1fb0bf07-6ac6-4226-ae80-bec11041757b/scratchpad"
src=open(r"F:/Claude Decomps/DW2/worktrees/s3/docs/census/notes_s3_setgraphicmode_xj50.c.txt").read()
hdr='''typedef struct { u_long DX:12; u_long DY:11; u_long MAGH:4; u_long MAGV:2; u_long p0:3; u_long DW:12; u_long DH:11; u_long p1:9; } GsDisplayF;
typedef struct { u_long FBP:9; u_long FBW:6; u_long PSM:5; u_long p0:12; u_long DBX:11; u_long DBY:11; u_long p1:10; } GsDispfbF;
typedef struct { u_long FBP:9; u_long p0:7; u_long FBW:6; u_long p1:2; u_long PSM:6; u_long p2:2; u_long FBMSK:32; } GsFrameF;
typedef struct { u_long ZBP:9; u_long p0:15; u_long PSM:4; u_long p1:4; u_long ZMSK:1; u_long p2:31; } GsZbufF;
typedef struct { u_long pmode; u_long smode2; GsDispfbF dispfb; GsDisplayF display; u_long bgcolor; } GsDispEnvF;
typedef struct { GsFrameF frame1; u_long frame1addr; GsZbufF zbuf1; u_long rest[13]; } GsDrawEnv1F;
typedef struct { GsFrameF frame2; u_long frame2addr; u_long rest[14]; } GsDrawEnv2F;
typedef struct { GsDispEnvF disp[2]; u_long giftag0[2]; GsDrawEnv1F draw01; GsDrawEnv2F draw02; } GsDBuffDcF;
'''
src=src.replace('extern void FlushCache(int);','extern void FlushCache(int);\n'+hdr)
a=src.index('        mk = 0xff');b=src.index('    }\n    {\n        Config')
head=src[:a]; tail=src[b:]
ST={'f1':'frame->draw01.frame1.FBP = %(F)s;','f2':'frame->draw02.frame2.FBP = %(F)s;',
    'd0':'frame->disp[0].display.DH = %(H)s;','fb':'frame->disp[1].dispfb.FBP = %(B)s;',
    'd1':'frame->disp[1].display.DH = %(H)s;'}
def mk(name, stores, pin=True, fbpdecl='long', F='fbp', B='(int)fbp', H='height - 1', pre='', fbpx=None):
    s=head
    if pin: s+='        __asm__ __volatile__(""); // FAKEMATCH: sched1 pin\n'
    s+=pre
    s+='        frame = (GsDBuffDcF *)gpDBuffPtr;\n'
    s+='        fbp = %s;\n' % (fbpx or 'frame->draw01.zbuf1.ZBP + ((w * hs) >> 11)')
    for st in stores: s+='        '+ST[st]%dict(F=F,B=B,H=H)+'\n'
    s+=tail
    s=s.replace('sceGsDBuffDc *frame;','GsDBuffDcF *frame;').replace('long fbp;','%s fbp;'%fbpdecl)
    open(S+'/sgm/'+name+'.c','w').write(s)
if __name__=='__main__':
    exec(open(sys.argv[1]).read())
