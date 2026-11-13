/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D521.cpp (wave 2, n5c). */
#pragma interface
typedef unsigned long long U64;
extern "C" {
int sceGsSyncV(int),sceGsResetPath(),sceGsResetGraph(int,int,int,int),sceGsSetDefDBuff(void*,short,short,short,int,short,short),sceGsSyncPath(int,int);void FlushCache(int),sceDmaSend(void*,void*);
void*SetupDefaultDTHE__2PUPUi(void*);
void Trace__FPCce(const char*,...);
extern int _16_GLOBAL_$N$g_pad$g_nScreenHeight,_16_GLOBAL_$N$g_pad$g_nWaitCount,_16_GLOBAL_$N$g_pad$nOffsetX,_16_GLOBAL_$N$g_pad$nOffsetY;
extern short _16_GLOBAL_$N$g_pad$g_nPixelFormat;
extern float _16_GLOBAL_$N$g_pad$g_fMaxZ,_16_GLOBAL_$N$g_pad$g_fAspect;
extern void*g_pDmaVif;extern unsigned*_16_GLOBAL_$N$g_pad$g_pDisplayList;
}
struct Disp518{U64 pmode,smode2,dispfb;int display[2];U64 bgcolor;};union DB518{U64 fields[70];Disp518 disp[2];};extern "C" DB518 g_gsDBuff;
class Scene518{public:virtual~Scene518();virtual void Setup(int,int,int,int,float,float,short);};extern "C" Scene518*_16_GLOBAL_$N$g_pad$g_pScene;
extern "C" void InitGraphics__16_GLOBAL_$N$g_padbib(bool interlace,int wait,bool depth32){
 int mode;int field;int zformat,bytes;if(interlace)mode=0;else mode=1;
 sceGsSyncV(0);sceGsResetPath();field=wait==1;
 _16_GLOBAL_$N$g_pad$g_nScreenHeight=wait==1?224:448;
 if(depth32)_16_GLOBAL_$N$g_pad$g_nPixelFormat=0;else _16_GLOBAL_$N$g_pad$g_nPixelFormat=10;
 if(!depth32)zformat=58;else zformat=48;_16_GLOBAL_$N$g_pad$g_nWaitCount=wait;
 if(depth32)_16_GLOBAL_$N$g_pad$g_fMaxZ=8388499.0f;else _16_GLOBAL_$N$g_pad$g_fMaxZ=32767.0f;
 _16_GLOBAL_$N$g_pad$g_fAspect=_16_GLOBAL_$N$g_pad$g_nScreenHeight*1.3f/640.0f;
 Trace__FPCce("g_fMaxZ = %f\n",(double)_16_GLOBAL_$N$g_pad$g_fMaxZ);
 sceGsResetGraph(mode,1,2,field);
 sceGsSetDefDBuff(&g_gsDBuff,_16_GLOBAL_$N$g_pad$g_nPixelFormat,640,(short)_16_GLOBAL_$N$g_pad$g_nScreenHeight,2,zformat,1);
 bytes=_16_GLOBAL_$N$g_pad$g_nScreenHeight*(_16_GLOBAL_$N$g_pad$g_nPixelFormat==0?2560:1280);
 if(!field){FlushCache(0);g_gsDBuff.fields[7]=(g_gsDBuff.fields[7]&~(U64)511)|(((unsigned)bytes>>12)&511);g_gsDBuff.fields[12]=(g_gsDBuff.fields[12]&~(U64)511)|(((unsigned)bytes>>12)&511);g_gsDBuff.fields[8]=(g_gsDBuff.fields[8]&~((U64)2047<<44))|((U64)((_16_GLOBAL_$N$g_pad$g_nScreenHeight-1)&2047)<<44);bytes*=3;}
 else bytes+=(int)((g_gsDBuff.fields[14]&511)*8192);
 Trace__FPCce("--- GS setting ---\n");Trace__FPCce("FBP 1 %d (%d KB)\n",g_gsDBuff.fields[12]&511,(g_gsDBuff.fields[12]&511)*8);Trace__FPCce("FBP 2 %d (%d KB)\n",g_gsDBuff.fields[42]&511,(g_gsDBuff.fields[42]&511)*8);Trace__FPCce("ZBP %d (%d KB)\n",g_gsDBuff.fields[14]&511,(g_gsDBuff.fields[14]&511)*8);Trace__FPCce("Texture Buffer %d KB\n",bytes/1024);
 g_gsDBuff.fields[62]=g_gsDBuff.fields[32]=0x3f80000080000000ULL;
 _16_GLOBAL_$N$g_pad$g_pScene->Setup(640,_16_GLOBAL_$N$g_pad$g_nScreenHeight,2048,2048,_16_GLOBAL_$N$g_pad$g_fAspect,_16_GLOBAL_$N$g_pad$g_fMaxZ,_16_GLOBAL_$N$g_pad$g_nPixelFormat);
 if(!depth32){unsigned*p=(unsigned*)SetupDefaultDTHE__2PUPUi(_16_GLOBAL_$N$g_pad$g_pDisplayList);p[0]=0x70000000;p[1]=0;p[2]=0;p[3]=0;FlushCache(0);sceDmaSend(g_pDmaVif,_16_GLOBAL_$N$g_pad$g_pDisplayList);sceGsSyncPath(0,0);}
 for(int i=0;i<2;i++){g_gsDBuff.disp[i].display[0]=(g_gsDBuff.disp[i].display[0]&~0xfff)|((_16_GLOBAL_$N$g_pad$nOffsetX*4+636)&4095);g_gsDBuff.disp[i].display[0]=(g_gsDBuff.disp[i].display[0]&~0x7ff000)|(((_16_GLOBAL_$N$g_pad$nOffsetY/2*2+50)&2047)<<12);}
}
