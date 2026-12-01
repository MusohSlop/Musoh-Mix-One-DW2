/* render_pk.c: the game's references to its 2D packets, as the renderer's draws (DW2_NATIVE=2d; native plan,
   Step 4; port/src/render.c, dw2_render_direct). The library's sceVif1PkRef, with that in front of it. */
#include "dw2_render.h"
typedef unsigned int u_int;
typedef struct { u_int *pCurrent; void *pBase, *pDmaTag; u_int *pVifCode; u_int numlen, pad[3]; } sceVif1Packet;  /* (230_libvifpk.h) */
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
    *pPacket->pCurrent++ = flag | 0x30000000 | size;
    *pPacket->pCurrent++ = (u_int)addr & 0x9fffffff;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}

/* the GIF channel's chain (the frame's draw environment and its 2D on that path): the library's sceGifPkRef */
typedef struct { u_int *pCurrent; void *pBase, *pDmaTag; void *pGifTag; } sceGifPacket;   /* (220_libgifpk.h) */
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
    *pPacket->pCurrent++ = flag | 0x30000000 | size;
    *pPacket->pCurrent++ = (u_int)addr & 0x9fffffff;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}
