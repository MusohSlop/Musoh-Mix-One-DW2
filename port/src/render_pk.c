/* render_pk.c: the game's references to its 2D packets, as the renderer's draws (DW2_NATIVE=2d; native plan,
   Step 4; port/src/render.c, dw2_render_direct). The library's sceVif1PkRef, with that in front of it. */
#include "dw2_render.h"
void r_list_ref(const void *at, const void *data, unsigned int qwc);
typedef unsigned int u_int;
typedef struct { u_int *pCurrent; void *pBase, *pDmaTag; u_int *pVifCode; u_int numlen, pad[3]; } sceVif1Packet;  /* (230_libvifpk.h) */
typedef struct { u_int *pCurrent; void *pBase, *pDmaTag; void *pGifTag; } sceGifPacket;   /* (220_libgifpk.h) */
u_int *sceVif1PkTerminate(sceVif1Packet *pPacket);

int dw2_native_on(const char *family);
int dw2_render_direct(const void *data, unsigned int qwc);

static const void *ref_data(u_int a)
{
    if (a & 0x80000000u)                            /* the scratchpad */
        return (const void *)(0x70000000u + (a & 0x3fffu));
    if ((a & 0xf0000000u) == 0x70000000u)
        return (const void *)a;
    return (const void *)(a & 0x01ffffffu);
}

void sceVif1PkRef(sceVif1Packet *pPacket, void *addr, u_int size, u_int opt1, u_int opt2, u_int flag)
{
    static int on = -1;
    if (on < 0)
        on = dw2_native_on("2d");
    if (on && !opt1 && !opt2 && size) {
        r_record_begin();
        if (dw2_render_direct(ref_data((u_int)addr), size)) {
            r_record_mark(pPacket);
            return;
        }
        r_record_cancel();
    }
    sceVif1PkTerminate(pPacket);
    r_list_ref(pPacket->pCurrent, ref_data((u_int)addr), size);
    *pPacket->pCurrent++ = flag | 0x30000000 | size;
    *pPacket->pCurrent++ = (u_int)addr & 0x9fffffff;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}

/* the GIF channel's chain (the frame's draw environment and its 2D on that path): the library's sceGifPkRef */
u_int *sceGifPkTerminate(sceGifPacket *pPacket);
int dw2_render_gif(const void *data, unsigned int qwc);
void r_record_mark_gif(void *gif_packet);

void sceGifPkRef(sceGifPacket *pPacket, void *addr, u_int size, u_int opt1, u_int opt2, u_int flag)
{
    static int on = -1;
    if (on < 0)
        on = dw2_native_on("2d");
    if (on && size && !(flag & 0x80000000u)) {
        r_record_begin();
        if (dw2_render_gif(ref_data((u_int)addr), size)) {
            r_record_mark_gif(pPacket);
            return;
        }
        r_record_cancel();
    }
    sceGifPkTerminate(pPacket);
    r_list_ref(pPacket->pCurrent, ref_data((u_int)addr), size);
    *pPacket->pCurrent++ = flag | 0x30000000 | size;
    *pPacket->pCurrent++ = (u_int)addr & 0x9fffffff;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}

/* ---------------------------------------------------------------- the frame's command lists (render.c)

   The libraries' calls that begin a packet and close the data the stream hands on, with their list entries. */
void r_list_open(void *packet, int gif);
void r_list_direct(const void *at, const void *data, unsigned int qwc);
void r_list_ref(const void *at, const void *data, unsigned int qwc);
void r_list_gif(const void *at, unsigned int n);

void sceVif1PkInit(sceVif1Packet *pPacket, void *pBase)
{
    pPacket->pBase = pBase;
    pPacket->pCurrent = (u_int *)pBase;
    pPacket->pDmaTag = 0;
    r_list_open(pPacket, 0);
}

void sceVif1PkReset(sceVif1Packet *pPacket)
{
    pPacket->pCurrent = (u_int *)pPacket->pBase;
    pPacket->pDmaTag = 0;
    r_list_open(pPacket, 0);
}

void sceVif1PkCloseDirectCode(sceVif1Packet *pPacket)
{
    u_int *end = pPacket->pCurrent - 1, *code = pPacket->pVifCode;
    *code += (u_int)(end - code) / 4;
    pPacket->pVifCode = 0;
    r_list_direct(code, code + 1, *code & 0xffff);
}

void sceGifPkInit(sceGifPacket *pPacket, void *pBase)
{
    pPacket->pBase = pBase;
    pPacket->pCurrent = (u_int *)pBase;
    pPacket->pDmaTag = 0;
    r_list_open(pPacket, 1);
}

void sceGifPkReset(sceGifPacket *pPacket)
{
    pPacket->pCurrent = (u_int *)pPacket->pBase;
    pPacket->pDmaTag = 0;
    r_list_open(pPacket, 1);
}

void sceGifPkCloseGifTag(sceGifPacket *pPacket)
{
    unsigned long long *t = (unsigned long long *)pPacket->pGifTag, tag = *t;
    u_int n = (u_int)((unsigned long long *)pPacket->pCurrent - t) - 2, nreg = 16, m = n / 2, *p;
    if (tag >> 60)
        nreg = (u_int)(tag >> 60);
    if (tag & 0x0c00000000000000ull)                /* FLG not PACKED: a 64-bit word a register */
        m = n;
    *t = tag + (m + nreg - 1) / nreg;
    pPacket->pGifTag = 0;
    p = pPacket->pCurrent;
    while ((u_int)p & 0xc)
        *p++ = 0;
    pPacket->pCurrent = p;
    r_list_gif(t, 0);
}

/* sceVif1PkReserve: room the caller fills itself (DW2_LIST=check notes who, for a block the lists do not have) */
int r_list_mode(void);
void r_list_reserved(const void *at, unsigned int words, unsigned int caller);
u_int *sceVif1PkReserve(sceVif1Packet *pPacket, u_int count)
{
    u_int *p = pPacket->pCurrent;
    pPacket->pCurrent += count;
    if (r_list_mode() == 2)
        r_list_reserved(p, count, (u_int)__builtin_return_address(0));
    return p;
}
