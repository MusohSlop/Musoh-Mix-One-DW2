/* OpeningManager.cpp: configure the GS buffers, depth format and display offsets. */
#pragma interface
#include "168_SceneManager.h"
#include "region.h"
/* SLES_500.57 (PAL): InitGraphics no longer sets the screen height, the GS runs in PAL mode (3) and the
   display origin moves to DX 656, DY 72 (NTSC 636, 50). */
#if DW2_REGION >= DW2_REGION_EU
#define GS_VMODE 3
#define DISP_DX 656
#define DISP_DY 72
#else
#define GS_VMODE 2
#define DISP_DX 636
#define DISP_DY 50
#endif
typedef unsigned long u_long;
extern "C" {
#if DW2_REGION >= DW2_REGION_EU
    /* SLES_500.57: sceGsResetPath declared void; with the int return the field temporary takes v1 (the original has v0). */
    int sceGsSyncV(int),sceGsSyncPath(int,unsigned short);
    void sceGsResetPath(void);
#else
    int sceGsSyncV(int),sceGsSyncPath(int,unsigned short),sceGsResetPath(void);
#endif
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
struct tGS_PMODE { unsigned EN1:1, EN2:1, CRTMD:3, MMOD:1, AMOD:1, SLBG:1, ALP:8, p0:16; unsigned p1:32; };
struct tGS_SMODE2 { unsigned INT:1, FFMD:1, DPMS:2, p0:28; unsigned p1:32; };
struct tGS_DISPFB2 { unsigned FBP:9, FBW:6, PSM:5, p0:12; unsigned DBX:11, DBY:11, p1:10; };
struct tGS_DISPLAY2 { unsigned DX:12, DY:11, MAGH:4, MAGV:2, p0:3; unsigned DW:12, DH:11, p1:9; };
struct tGS_BGCOLOR { unsigned R:8, G:8, B:8, p0:8; unsigned p1:32; };
struct sceGsDispEnv { tGS_PMODE pmode; tGS_SMODE2 smode2; tGS_DISPFB2 dispfb; tGS_DISPLAY2 display; tGS_BGCOLOR bgcolor; };
struct sceGsFrame { u_long FBP:9, p0:7, FBW:6, p1:2, PSM:6, p2:2, FBMSK:32; };
struct sceGsZbuf { u_long ZBP:9, p0:15, PSM:4, p1:4, ZMSK:1, p2:31; };
struct sceGsDrawEnv1 { sceGsFrame frame1; u_long frame1addr; sceGsZbuf zbuf1; u_long zbuf1addr; u_long rest[12]; };
struct sceGsClear { u_long data[12]; };
struct sceGifTag { u_long tag[2]; };
struct sceGsDBuff { sceGsDispEnv disp[2]; sceGifTag giftag0; sceGsDrawEnv1 draw0; sceGsClear clear0; sceGifTag giftag1; sceGsDrawEnv1 draw1; sceGsClear clear1; };
extern "C" sceGsDBuff g_gsDBuff;
extern "C" CSceneManager*_16_GLOBAL_$N$g_pad$g_pScene;
#define H _16_GLOBAL_$N$g_pad$g_nScreenHeight
#define PF _16_GLOBAL_$N$g_pad$g_nPixelFormat
#define MAXZ _16_GLOBAL_$N$g_pad$g_fMaxZ
#define ASP _16_GLOBAL_$N$g_pad$g_fAspect
#define DL _16_GLOBAL_$N$g_pad$g_pDisplayList
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: a command list (port/src/render.c): what is drawn is recorded into it, nothing written into the buffer */
extern "C" void r_list_begin(void *base, unsigned int bytes);
extern "C" void r_send(int chan, const void *tag);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"
#endif
extern "C" void InitGraphics__16_GLOBAL_$N$g_padbib(bool interlace,int wait,bool depth32) {
    int mode;
    int field;
    int zformat,bytes;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_vsync();                          /* PC: the renderer's display (port/src/display.c) */
#else
    sceGsSyncV(0);
    sceGsResetPath();
#endif
    field=wait==1;
#if DW2_REGION < DW2_REGION_EU
    H=wait==1?224:448;
#endif
    if(interlace)mode=0;
    else mode=1;
    if(depth32)PF=0;
    else PF=10;
    int t=58;
    if(!depth32)zformat=t;
    else zformat=48;
    _16_GLOBAL_$N$g_pad$g_nWaitCount=wait;
    if(depth32)MAXZ=8388499.0f;
    else MAXZ=32767.0f;
    ASP=H*1.3f/640.0f;
    Trace__FPCce("g_fMaxZ = %f\n",(double)MAXZ);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_display_reset(mode,1,GS_VMODE,field);
    r_dbuff1_init(&g_gsDBuff,PF,640,(short)H,2,zformat,1);
#else
    sceGsResetGraph(mode,1,GS_VMODE,field);
    sceGsSetDefDBuff(&g_gsDBuff,PF,640,(short)H,2,zformat,1);
#endif
    bytes=H*(PF==0?2560:1280);
    if(!field) {
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
        g_gsDBuff.draw0.frame1.FBP=g_gsDBuff.disp[1].dispfb.FBP=(unsigned)bytes>>12;
        g_gsDBuff.disp[1].display.DH=H-1;
        bytes*=3;
    }
    else bytes+=(int)(g_gsDBuff.draw0.zbuf1.ZBP*8192);
    Trace__FPCce("--- GS setting ---\n");
    Trace__FPCce("FBP 1 %d (%d KB)\n",g_gsDBuff.draw0.frame1.FBP,g_gsDBuff.draw0.frame1.FBP*8);
    Trace__FPCce("FBP 2 %d (%d KB)\n",g_gsDBuff.draw1.frame1.FBP,g_gsDBuff.draw1.frame1.FBP*8);
    Trace__FPCce("ZBP %d (%d KB)\n",g_gsDBuff.draw0.zbuf1.ZBP,g_gsDBuff.draw0.zbuf1.ZBP*8);
    Trace__FPCce("Texture Buffer %d KB\n",bytes/1024);
    g_gsDBuff.clear1.data[4]=g_gsDBuff.clear0.data[4]=0x3f80000080000000ULL;
    _16_GLOBAL_$N$g_pad$g_pScene->SetDisplayInfo(640,H,2048,2048,ASP,MAXZ,PF);
    if(!depth32) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_list_begin(DL,0x80000);   /* (PC: the list the dither set-up is recorded into: port/src/render.c) */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        SetupDefaultDTHE__2PUPUi(DL);  /* (PC: recorded into the list; nothing written into it) */
#else
        unsigned*p=(unsigned*)SetupDefaultDTHE__2PUPUi(DL);
        p[0]=0x70000000;
        p[1]=0;
        p[2]=0;
        p[3]=0;
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_send(0,DL);   /* (the render thread plays the list: port/src/render.c) */
#else
        sceDmaSend(g_pDmaVif,DL);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_sync(0);
#else
        sceGsSyncPath(0,0);
#endif
    }
    for(int i=0;i<2;i++) {
        g_gsDBuff.disp[i].display.DX=_16_GLOBAL_$N$g_pad$nOffsetX*4+DISP_DX;
        g_gsDBuff.disp[i].display.DY=_16_GLOBAL_$N$g_pad$nOffsetY/2*2+DISP_DY;
    }
}
