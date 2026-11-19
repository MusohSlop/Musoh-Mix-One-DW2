/* OpeningManager.cpp: configure the GS buffers, depth format and display offsets. */
#pragma interface
#include "168_SceneManager.h"
typedef unsigned long U64;
extern "C" {
    int sceGsSyncV(int),sceGsSyncPath(int,unsigned short),sceGsResetPath(void);
    void sceGsResetGraph(short,short,short,short),sceGsSetDefDBuff(void*,short,short,short,short,short,short);
    void FlushCache(int),sceDmaSend(void*,void*);
    unsigned *SetupDefaultDTHE__2PUPUi(unsigned *);
    void Trace__FPCce(const char*,...);
    extern int _16_GLOBAL_$N$g_pad$g_nScreenHeight,_16_GLOBAL_$N$g_pad$g_nWaitCount,_16_GLOBAL_$N$g_pad$nOffsetX,_16_GLOBAL_$N$g_pad$nOffsetY;
    extern short _16_GLOBAL_$N$g_pad$g_nPixelFormat;
    extern float _16_GLOBAL_$N$g_pad$g_fMaxZ,_16_GLOBAL_$N$g_pad$g_fAspect;
    extern void*g_pDmaVif;
    extern unsigned*_16_GLOBAL_$N$g_pad$g_pDisplayList;
}
/* Native GS FRAME/DISPFB and DISPLAY register views. */
struct GSFrame {
    struct {
        U64 base:9, reserved:55;
    } fields;
};
union GSDisplay {
    U64 value;
    unsigned int words[2];
    struct {
        U64 x:12, y:11, magh:4, magv:2, pad29:3, width:12, height:11, pad55:9;
    } fields;
};
struct GSDisplayEnvironment {
    U64 pmode,smode2;
    GSFrame dispfb;
    GSDisplay display;
    U64 bgcolor;
};
struct GSDrawEnvironment {
    GSFrame frame;
    U64 frameAddress;
    GSFrame depth;
    U64 rest[13];
};
struct GSClearPacket {
    U64 words[12];
};
struct GSDBuff {
    struct {
        GSDisplayEnvironment disp[2];
        U64 tag0[2];
        GSDrawEnvironment draw0;
        GSClearPacket clear0;
        U64 tag1[2];
        GSDrawEnvironment draw1;
        GSClearPacket clear1;
    } registers;
};
extern "C" GSDBuff g_gsDBuff;
extern "C" CSceneManager*_16_GLOBAL_$N$g_pad$g_pScene;
extern "C" void InitGraphics__16_GLOBAL_$N$g_padbib(bool interlace,int wait,bool depth32) {
    int mode;
    int field;
    int zformat,bytes;
    if(interlace)mode=0;
    else mode=1;
    sceGsSyncV(0);
    sceGsResetPath();
    field=wait==1;
    _16_GLOBAL_$N$g_pad$g_nScreenHeight=wait==1?224:448;
    if(depth32)_16_GLOBAL_$N$g_pad$g_nPixelFormat=0;
    else _16_GLOBAL_$N$g_pad$g_nPixelFormat=10;
    if(!depth32)zformat=58;
    else zformat=48;
    _16_GLOBAL_$N$g_pad$g_nWaitCount=wait;
    if(depth32)_16_GLOBAL_$N$g_pad$g_fMaxZ=8388499.0f;
    else _16_GLOBAL_$N$g_pad$g_fMaxZ=32767.0f;
    _16_GLOBAL_$N$g_pad$g_fAspect=_16_GLOBAL_$N$g_pad$g_nScreenHeight*1.3f/640.0f;
    Trace__FPCce("g_fMaxZ = %f\n",(double)_16_GLOBAL_$N$g_pad$g_fMaxZ);
    sceGsResetGraph(mode,1,2,field);
    sceGsSetDefDBuff(&g_gsDBuff,_16_GLOBAL_$N$g_pad$g_nPixelFormat,640,(short)_16_GLOBAL_$N$g_pad$g_nScreenHeight,2,zformat,1);
    bytes=_16_GLOBAL_$N$g_pad$g_nScreenHeight*(_16_GLOBAL_$N$g_pad$g_nPixelFormat==0?2560:1280);
    if(!field) {
        GSDBuff *buffer = &g_gsDBuff;
        FlushCache(0);
        GSDisplayEnvironment &display = buffer->registers.disp[1];
        unsigned base = (unsigned)bytes >> 12;
        GSDrawEnvironment &draw = buffer->registers.draw0;
        int height = _16_GLOBAL_$N$g_pad$g_nScreenHeight - 1;
        display.dispfb.fields.base = base;
        display.display.fields.height = height;
        draw.frame.fields.base = base;
        bytes*=3;
    }
    else bytes+=(int)((g_gsDBuff.registers.draw0.depth.fields.base)*8192);
    Trace__FPCce("--- GS setting ---\n");
    Trace__FPCce("FBP 1 %d (%d KB)\n",g_gsDBuff.registers.draw0.frame.fields.base,(g_gsDBuff.registers.draw0.frame.fields.base)*8);
    Trace__FPCce("FBP 2 %d (%d KB)\n",g_gsDBuff.registers.draw1.frame.fields.base,(g_gsDBuff.registers.draw1.frame.fields.base)*8);
    Trace__FPCce("ZBP %d (%d KB)\n",g_gsDBuff.registers.draw0.depth.fields.base,(g_gsDBuff.registers.draw0.depth.fields.base)*8);
    Trace__FPCce("Texture Buffer %d KB\n",bytes/1024);
    g_gsDBuff.registers.clear1.words[4]=g_gsDBuff.registers.clear0.words[4]=0x3f80000080000000ULL;
    _16_GLOBAL_$N$g_pad$g_pScene->SetDisplayInfo(640,_16_GLOBAL_$N$g_pad$g_nScreenHeight,2048,2048,_16_GLOBAL_$N$g_pad$g_fAspect,_16_GLOBAL_$N$g_pad$g_fMaxZ,_16_GLOBAL_$N$g_pad$g_nPixelFormat);
    if(!depth32) {
        unsigned*p=(unsigned*)SetupDefaultDTHE__2PUPUi(_16_GLOBAL_$N$g_pad$g_pDisplayList);
        p[0]=0x70000000;
        p[1]=0;
        p[2]=0;
        p[3]=0;
        FlushCache(0);
        sceDmaSend(g_pDmaVif,_16_GLOBAL_$N$g_pad$g_pDisplayList);
        sceGsSyncPath(0,0);
    }
    GSDisplayEnvironment *disp=g_gsDBuff.registers.disp;
    GSDisplayEnvironment *end=disp+2;
    do {
        disp->display.words[0]=(disp->display.words[0]&~0xfff)|((_16_GLOBAL_$N$g_pad$nOffsetX*4+636)&4095);
        disp->display.words[0]=(disp->display.words[0]&~0x7ff000)|(((_16_GLOBAL_$N$g_pad$nOffsetY/2*2+50)&2047)<<12);
        disp++;
    }
    while((int)disp<(int)end);
}
