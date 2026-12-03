#include "frame_parity.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define DW2_GS_MODE 3
#else
#define DW2_GS_MODE 2
#endif
#include "003_system.h"
#include "ee_macros.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"
#include "dw2_draw2d.h"
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the packet as d2_packet_init (port/src/draw2d.c) and sceGifPacket have it: where it is written up
   to, where it begins, its open tag, its GIF tag (four pointers; 16 bytes in 32-bit as on the PS2) */
typedef struct GifPacket { u32 *current; void *base; void *tag; void *giftag; } GifPacket;
#else
typedef struct GifPacket { u32 word[4]; } GifPacket;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a frame packet keeps 32 bytes (gVif1Packet[2], whose other views are 32-byte arrays); the port uses
   its first three pointers (port/src/draw2d.c d2_packet_init) */
typedef struct Vif1Packet { void *base; unsigned short *current; u32 rest[__SIZEOF_POINTER__ == 8 ? 4 : 6]; } Vif1Packet;
#else
typedef struct Vif1Packet { void *base; unsigned short *current; u32 rest[6]; } Vif1Packet;
#endif
typedef struct PadData { unsigned short data, trg, rep; char pad[28]; } PadData;
typedef struct Pmode { unsigned en1:1, en2:1, rest:30; } Pmode;
typedef struct GsDthe { u64 dthe:1, pad:63; } GsDthe;
typedef struct DmaChan { int chcr; } DmaChan;
extern GifPacket gPacket[2];
extern Vif1Packet gVif1Packet[2];
extern PadData g_aPadData[2];
extern u64 gDither[];
extern DmaChan *gDrawDmaChan, *gVU1DmaChan;
extern int giDispFrame;
static void (*gUserCallBack)(void);
extern int sceGsSyncPath(int, int);
extern void sceDmaPause(DmaChan *), sceDevVif1Pause(int), sceDevVif1Reset(void), sceDevVu1Reset(void);
extern void sceGsResetPath(void), sceGsResetGraph(int, int, int, short);
extern void sceGsSetHalfOffset(void *, int, int, short), sceGsSetHalfOffset2(void *, int, int, short);
extern int sceGsSwapDBuffDc(Config *, int);
extern void sceDmaSend(DmaChan *, void *);
extern void sceGifPkReset(GifPacket *), sceVif1PkReset(Vif1Packet *);
extern void sceVif1PkCnt(Vif1Packet *, int), sceVif1PkAlign(Vif1Packet *, int, int);
extern void sceVif1PkOpenDirectCode(Vif1Packet *, int), sceVif1PkCloseDirectCode(Vif1Packet *);
extern void sceVif1PkAddDirectDataN(Vif1Packet *, u64 *, int), sceVif1PkTerminate(Vif1Packet *);
extern void init_dprint(int), CheckPadVSyncCallBack(void), CheckPadData(void);

#define SPR_FRAME (DW2_FRAME_PARITY)

int main_callback(int cause)
{
    Config *db;
    u64 *regs;
    Pmode *pmode;
    Vif1Packet *vif;
    int frame;
    int off;
    u64 tag[2];

    if (cause != 2) {
        EE_EXIT_HANDLER();
        return 0;
    }
    giVSyncCnt++;
    do {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        giDispFrame = r_display_field();    /* PC: the renderer's display (port/src/display.c) */
#else
        giDispFrame = (*(volatile u64 *)0x12001000 >> 13) & 1;
#endif
    } while (giDispFrame == (giVSyncCnt & 1));
    if (!gbDrawFlag) {
        EE_EXIT_HANDLER();
        return 0;
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (r_sync(1)) {
#else
    if (sceGsSyncPath(1, 0)) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* (PC: no DMA, VIF or VU to stop) */
#else
        sceDmaPause(gDrawDmaChan);
        sceDmaPause(gVU1DmaChan);
        sceDevVif1Pause(0);
        sceDevVif1Reset();
        sceDevVu1Reset();
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
        sceGsResetPath();               /* (PC: no drawing path to reset, nothing to flush) */
        sceGsResetGraph(1, 1, DW2_GS_MODE, gInterraceMode);
#endif
    }
    if (gInterraceMode == 1) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_half_offset(giDispFrame ? (char *)gpDBuffPtr + 0x1d0 : (char *)gpDBuffPtr + 0x60, 0x800, 0x800, giDispFrame);
        r_half_offset2(giDispFrame ? (char *)gpDBuffPtr + 0x250 : (char *)gpDBuffPtr + 0xe0, 0x800, 0x800, giDispFrame);
#else
        sceGsSetHalfOffset(giDispFrame ? (char *)gpDBuffPtr + 0x1d0 : (char *)gpDBuffPtr + 0x60, 0x800, 0x800, giDispFrame);
        sceGsSetHalfOffset2(giDispFrame ? (char *)gpDBuffPtr + 0x250 : (char *)gpDBuffPtr + 0xe0, 0x800, 0x800, giDispFrame);
#endif
    }
    db = gpDBuffPtr;
    regs = (u64 *)db;
    *(u64 *)((char *)db + 0x180) = gClearColor;
    ((GsDthe *)&regs[24])->dthe = 0;
    ((GsDthe *)&regs[40])->dthe = 0;
    ((GsDthe *)&regs[70])->dthe = 0;
    ((GsDthe *)&regs[86])->dthe = 0;
    *(u64 *)((char *)db + 0x2f0) = gClearColor;
    off = giDispFrame ? 40 : 0;
    pmode = (Pmode *)((char *)db + off);
    pmode->en2 = gbCrtOnFlag != 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_dbuff_swap(db, giDispFrame);
#else
    sceGsSwapDBuffDc(db, giDispFrame);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (gbMainRun) {
        if (r_list_entries(gPacket[SPR_FRAME ^ 1].base))   /* (PC: the frame's command list) */
            r_send(1, gPacket[SPR_FRAME ^ 1].base);
        if (r_list_entries(gVif1Packet[SPR_FRAME ^ 1].current))
            r_send(0, gVif1Packet[SPR_FRAME ^ 1].current);
    } else {
        if (r_list_entries(gPacket[SPR_FRAME].base))
            r_send(1, gPacket[SPR_FRAME].base);
        if (r_list_entries(gVif1Packet[SPR_FRAME].current))
            r_send(0, gVif1Packet[SPR_FRAME].current);
        SPR_FRAME ^= 1;
        d2_packet_reset(&gPacket[SPR_FRAME], 1);
        d2_packet_reset(&gVif1Packet[SPR_FRAME], 0);
        frame = giDispFrame;
        vif = &gVif1Packet[SPR_FRAME];
        d2_open_inline();                /* (the frame's header block: DTHE, DIMX) */
        d2_tag(0, 0);
        d2_ad(0x45, 1);
        d2_ad(0x44, gDither[frame]);
        d2_tag_end();
        d2_close(vif);
        (void)tag;
#else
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
#endif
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
    EE_EXIT_HANDLER();
    return 0;
}
