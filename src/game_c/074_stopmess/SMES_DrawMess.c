#include "frame_parity.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
/* stopmess.c: SMES_DrawMess */
typedef unsigned long long u64;

typedef struct TilePacket {
    unsigned char data[176];
} TilePacket;
typedef struct SprtPacket {
 unsigned char prefix[160];
 u64 rgba;
 unsigned short u0,v0;unsigned uvpad;
 unsigned short x0,y0;unsigned z0;
 unsigned short u1,v1;unsigned uvpad1;
 unsigned short x1,y1;unsigned z1;
 unsigned char tail[8];
} SprtPacket;
typedef struct SMesPacket {
    unsigned char vif[16];
    TilePacket base;            /* 0x010 */
    TilePacket hide[2];         /* 0x0c0 */
    SprtPacket font[2];         /* 0x220 */
    TilePacket line[2];         /* 0x3c0 */
} SMesPacket;

typedef struct Vif1Packet {
    unsigned char data[32];
} Vif1Packet;

#define GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))

extern volatile int gScreenX, gScreenY, gResV_div;
extern SMesPacket SMMesPkt[2];
extern int SMES_BaseXY[2], SMES_BaseWH[2], SMES_BaseCol[4];
extern int SMES_HideXY[2][2], SMES_HideWH[2], SMES_HideCol[4];
extern int SMES_FontXY[2], SMES_FontWH[2], SMES_FontCol[4];
extern int SMES_LineXY[2][2], SMES_LineWH[2], SMES_LineCol[4];
extern Vif1Packet gVif1Packet[2];
extern void sceVif1PkRef(void *packet, void *data, unsigned qwc, unsigned opt1, unsigned opt2, unsigned irq);

#define SMES_SET_TILE(d, xy, wh, col) \
    { \
        *(short *)&(d)[160] = (gScreenX + (xy)[0]) << 4; \
        *(short *)&(d)[162] = (gScreenY + (xy)[1] / gResV_div) << 4; \
        *(int *)&(d)[164] = 0xffff; \
        *(short *)&(d)[168] = (gScreenX + ((xy)[0] + (wh)[0])) << 4; \
        *(short *)&(d)[170] = (gScreenY + ((xy)[1] + (wh)[1]) / gResV_div) << 4; \
        *(int *)&(d)[172] = 0xffff; \
        *(u64 *)&(d)[152] = GS_SET_RGBAQ((col)[0], (col)[1], (col)[2], (col)[3], 1); \
    }

void SMES_DrawMess(void)
{
    int i;
    SMesPacket *p;
    unsigned char *d;

    p = &SMMesPkt[DW2_FRAME_PARITY];
    d = p->base.data;
    SMES_SET_TILE(d, SMES_BaseXY, SMES_BaseWH, SMES_BaseCol)
    for (i = 0; i < 2; i++) {
        d = p->hide[i].data;
        SMES_SET_TILE(d, SMES_HideXY[i], SMES_HideWH, SMES_HideCol)
    }
    for (i = 0; i < 2; i++) {
        SprtPacket *sprt=&p->font[i];
        sprt->x0 = (gScreenX + SMES_FontXY[0]) << 4;
        sprt->y0 = (gScreenY + SMES_FontXY[1] / gResV_div) << 4;
        sprt->z0 = 0xffff;
        sprt->x1 = (gScreenX + (SMES_FontXY[0] + SMES_FontWH[0])) << 4;
        sprt->y1 = (gScreenY + (SMES_FontXY[1] + SMES_FontWH[1]) / gResV_div) << 4;
        sprt->z1 = 0xffff;
        sprt->rgba = GS_SET_RGBAQ(SMES_FontCol[0], SMES_FontCol[1], SMES_FontCol[2], SMES_FontCol[3] / (2 - i), 1);
    }
    for (i = 0; i < 2; i++) {
        d = p->line[i].data;
        SMES_SET_TILE(d, SMES_LineXY[i], SMES_LineWH, SMES_LineCol)
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the message as the renderer's draws: the base tile, two hiding tiles, two text sprites, two lines */
        d2_open(p, 82);
        d2s_tile(&p->base);
        for (i = 0; i < 2; i++)
            d2s_tile(&p->hide[i]);
        for (i = 0; i < 2; i++)
            d2s_sprite(&p->font[i]);
        for (i = 0; i < 2; i++)
            d2s_tile(&p->line[i]);
        d2_close(&gVif1Packet[DW2_FRAME_PARITY]);
    }
#else
    sceVif1PkRef(&gVif1Packet[DW2_FRAME_PARITY], p, 82, 0, 0, 0);
#endif
}
