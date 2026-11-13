#include "003_system.h"

/* BLOCKER: the original ends each path with `sync; ei` (ExitHandler(), an inline-asm
   sequence in eekernel.h) that has no macro in ee_macros.h yet; modelled here as a call. */
typedef struct GifPacket { u32 word[4]; } GifPacket;
typedef struct Vif1Packet { void *base; unsigned short *current; u32 rest[6]; } Vif1Packet;
typedef struct PadData { unsigned short data, trg, rep; char pad[28]; } PadData;
typedef struct DmaChan { int chcr; } DmaChan;
extern GifPacket gPacket[2];
extern Vif1Packet gVif1Packet[2];
extern PadData g_aPadData[2];
extern u64 gDither[];
extern u64 pad_data, pad_tr, pad_rp;
extern DmaChan *gDrawDmaChan, *gVU1DmaChan;
extern int giDispFrame;
extern u64 gClearColor;
extern int gbCrtOnFlag;
static void (*gUserCallBack)(void);
extern void ExitHandler(void);
extern int sceGsSyncPath(int, int);
extern void sceDmaPause(DmaChan *), sceDevVif1Pause(int), sceDevVif1Reset(void), sceDevVu1Reset(void);
extern void sceGsResetPath(void), sceGsResetGraph(int, int, int, short);
extern void sceGsSetHalfOffset(void *, int, int, short), sceGsSetHalfOffset2(void *, int, int, short);
extern void sceGsSwapDBuffDc(Config *, int);
extern void sceDmaSend(DmaChan *, void *);
extern void sceGifPkReset(GifPacket *), sceVif1PkReset(Vif1Packet *);
extern void sceVif1PkCnt(Vif1Packet *, int), sceVif1PkAlign(Vif1Packet *, int, int);
extern void sceVif1PkOpenDirectCode(Vif1Packet *, int), sceVif1PkCloseDirectCode(Vif1Packet *);
extern void sceVif1PkAddDirectDataN(Vif1Packet *, u64 *, int), sceVif1PkTerminate(Vif1Packet *);
extern void init_dprint(int), CheckPadVSyncCallBack(void), CheckPadData(void);

#define SPR_FRAME (*(int *)0x70003ffc)

int main_callback(int cause)
{
    Config *db;
    u64 *regs;
    u32 *pmode;
    Vif1Packet *vif;
    int frame;
    u64 tag[2];

    if (cause != 2) {
        ExitHandler();
        return 0;
    }
    giVSyncCnt++;
    do {
        giDispFrame = (*(volatile u64 *)0x12001000 >> 13) & 1;
    } while (giDispFrame == (giVSyncCnt & 1));
    if (!gbDrawFlag) {
        ExitHandler();
        return 0;
    }
    if (sceGsSyncPath(1, 0)) {
        sceDmaPause(gDrawDmaChan);
        sceDmaPause(gVU1DmaChan);
        sceDevVif1Pause(0);
        sceDevVif1Reset();
        sceDevVu1Reset();
        sceGsResetPath();
        sceGsResetGraph(1, 1, 2, gInterraceMode);
    }
    if (gInterraceMode == 1) {
        sceGsSetHalfOffset(giDispFrame ? (char *)gpDBuffPtr + 0x1d0 : (char *)gpDBuffPtr + 0x60, 0x800, 0x800, giDispFrame);
        sceGsSetHalfOffset2(giDispFrame ? (char *)gpDBuffPtr + 0x250 : (char *)gpDBuffPtr + 0xe0, 0x800, 0x800, giDispFrame);
    }
    db = gpDBuffPtr;
    regs = (u64 *)db;
    regs[48] = gClearColor;
    regs[24] &= ~1;
    regs[40] &= ~1;
    regs[70] &= ~1;
    regs[86] &= ~1;
    regs[94] = gClearColor;
    pmode = (u32 *)((char *)db + (giDispFrame ? 40 : 0));
    *pmode = (*pmode & ~2) | ((gbCrtOnFlag != 0) << 1);
    sceGsSwapDBuffDc(db, giDispFrame);
    if (gbMainRun) {
        if (*(unsigned short *)gPacket[SPR_FRAME ^ 1].word[1])
            sceDmaSend(gDrawDmaChan, (void *)gPacket[SPR_FRAME ^ 1].word[1]);
        if (*gVif1Packet[SPR_FRAME ^ 1].current)
            sceDmaSend(gVU1DmaChan, gVif1Packet[SPR_FRAME ^ 1].current);
    } else {
        if (*(unsigned short *)gPacket[SPR_FRAME].word[1])
            sceDmaSend(gDrawDmaChan, (void *)gPacket[SPR_FRAME].word[1]);
        if (*gVif1Packet[SPR_FRAME].current)
            sceDmaSend(gVU1DmaChan, gVif1Packet[SPR_FRAME].current);
        SPR_FRAME ^= 1;
        sceGifPkReset(&gPacket[SPR_FRAME]);
        sceVif1PkReset(&gVif1Packet[SPR_FRAME]);
        frame = giDispFrame;
        vif = &gVif1Packet[SPR_FRAME];
        sceVif1PkCnt(vif, 0);
        sceVif1PkAlign(vif, 2, 0);
        sceVif1PkAlign(vif, 2, 3);
        sceVif1PkOpenDirectCode(vif, 0);
        tag[0] = 0x1000000000008002ULL;
        tag[1] = 0xe;
        sceVif1PkAddDirectDataN(vif, tag, 1);
        tag[0] = 1;
        tag[1] = 0x45;
        sceVif1PkAddDirectDataN(vif, tag, 1);
        tag[1] = 0x44;
        tag[0] = gDither[frame];
        sceVif1PkAddDirectDataN(vif, tag, 1);
        sceVif1PkCloseDirectCode(vif);
        sceVif1PkTerminate(vif);
        init_dprint(SPR_FRAME);
        CheckPadVSyncCallBack();
        CheckPadData();
        pad_data = (u32)(g_aPadData[0].data | (g_aPadData[1].data << 16));
        pad_tr = (u32)(g_aPadData[0].trg | (g_aPadData[1].trg << 16));
        pad_rp = (u32)(g_aPadData[0].rep | (g_aPadData[1].rep << 16));
        giFrameCnt++;
    }
    if (gUserCallBack)
        gUserCallBack();
    else
        gbMainRun = 1;
    ExitHandler();
    return 0;
}
