/* stopmess.c: SMES_StartMess */
typedef unsigned long long u64;
typedef unsigned short u16;

typedef struct SprtPacket {
    unsigned char pad0[0x20];
    u64 clamp;                  /* 0x20 */
    unsigned char pad28[0x90 - 0x28];
    u64 tex0;                   /* 0x90 */
    unsigned char pad98[0xa8 - 0x98];
    u16 u0, v0;                 /* 0xa8 */
    unsigned char padac[0xb8 - 0xac];
    u16 u1, v1;                 /* 0xb8 */
    unsigned char padbc[0xd0 - 0xbc];
} SprtPacket;
typedef struct SMesPacket {
    unsigned char head[0x220];
    SprtPacket font[2];         /* 0x220 */
    unsigned char line[0x160];  /* 0x3c0 */
} SMesPacket;

extern int gGameMode, SMES_Type;
typedef struct SMesTexUV {
    int u, v;
} SMesTexUV;

extern SMesTexUV SMES_TexUV[4];
/* The stage texture pair occupies the fourth row. */
extern u64 SMES_Tex0[4][2];
extern SMesPacket SMMesPkt[2];
extern int SMES_BaseXY[2], SMES_BaseWH[2], SMES_BaseCol[4];
extern int SMES_HideXY[2][2], SMES_HideWH[2], SMES_HideCol[4];
extern int SMES_LineXY[2][2], SMES_LineWH[2], SMES_LineCol[4];
extern int SMES_FontXY[2], SMES_FontWH[2], SMES_FontCol[4];

#define GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | \
     ((u64)(minv) << 24) | ((u64)(maxv) << 34))

static __inline__ void smes_set_uv(SprtPacket *p, int uv[2][4])
{
    p->u0 = uv[0][0] << 4;
    p->v0 = uv[0][1] << 4;
    p->u1 = uv[1][0] << 4;
    p->v1 = uv[1][1] << 4;
}

void SMES_StartMess(void)
{
    int uv[2][4];
    int type, u, v, i, j;
    SprtPacket *sprt;

    if (gGameMode & 0x80)
        type = 1;
    else if (gGameMode & 0x20)
        type = 0;
    else
        type = 2;
    u = SMES_TexUV[type].u;
    v = SMES_TexUV[type].v;
    SMES_Type = type;
    for (i = 0; i < 2; i++) {
        SMesPacket *frame = &SMMesPkt[i];
        const u64 *texture = SMES_Tex0[type];
        for (j = 0; j < 2; j++, texture++) {
            sprt = &frame->font[j];
            uv[0][0] = u + j * 256;
            uv[0][1] = v;
            uv[1][0] = u + j * 256 + 256;
            uv[1][1] = v + 64;
            sprt->tex0 = *texture;
            smes_set_uv(sprt, uv);
            sprt->clamp = GS_SET_CLAMP(2, 2, uv[0][0], uv[1][0] - 1, uv[0][1], uv[1][1] - 1);
        }
    }
    SMES_FontXY[0] = 128;
    SMES_FontXY[1] = 176;
    SMES_FontWH[0] = 0;
    SMES_FontWH[1] = 96;
    SMES_FontCol[0] = SMES_FontCol[1] = SMES_FontCol[2] = 128;
    SMES_FontCol[3] = 0;
    SMES_LineXY[0][0] = SMES_LineXY[1][0] = 320;
    SMES_LineXY[0][1] = SMES_LineXY[1][1] = 223;
    SMES_LineWH[0] = 0;
    SMES_LineWH[1] = 2;
    SMES_LineCol[0] = SMES_LineCol[1] = SMES_LineCol[2] = 255;
    SMES_LineCol[3] = 0;
    SMES_HideXY[0][0] = SMES_HideXY[0][1] = SMES_HideXY[1][0] = 0;
    SMES_HideXY[1][1] = 288;
    SMES_HideWH[0] = 0;
    SMES_HideWH[1] = 160;
    SMES_HideCol[0] = SMES_HideCol[1] = SMES_HideCol[2] = 255;
    SMES_HideCol[3] = 0;
    SMES_BaseXY[0] = 0;
    SMES_BaseXY[1] = 224;
    SMES_BaseWH[0] = 640;
    SMES_BaseWH[1] = 0;
    SMES_BaseCol[0] = SMES_BaseCol[1] = SMES_BaseCol[2] = 0;
    SMES_BaseCol[3] = 64;
}
