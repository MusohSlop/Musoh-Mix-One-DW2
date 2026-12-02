#include "frame_parity.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US-only: clears the three event frame rects and collapses their jr gouraud blocks. Types copied from Bri_set.c. */
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
/* briefing.c: Bri_set (per-frame update of the briefing GS packets: menu cursors, gauges,
   army-strength bars, general-label frames, selection blink). wave6/big2g typed rewrite of the
   big2d m2c draft. Packet layouts follow the out-of-line helpers of this file
   (g_set_SprtXYZ / g_set_GourXYZ / g_ivector_SetInitData / g_ivector_ADD_gScreen / g_ivector_SLL_4,
   legacy slot-D02/D03), expanded inline here. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;

typedef struct BriSprt {            /* 0x40: TEX0, PRIM, RGBAQ, UV/XYZ2 x2 */
    u64 tex0, prim;
    u64 rgba;                       /* 0x10 */
    u16 u0, v0;                     /* 0x18 */
    int pad1c;
    u16 x0, y0;                     /* 0x20 */
    int z0;
    u16 u1, v1;                     /* 0x28 */
    int pad2c;
    u16 x1, y1;                     /* 0x30 */
    int z1;
    u64 pad38;
} __attribute__((aligned(16))) BriSprt;

typedef struct BriGVtx {
    u64 rgba;
    u16 x, y;
    int z;
} BriGVtx;

typedef struct BriGour {            /* 0x50: 4-vertex gouraud strip */
    u64 prim;
    BriGVtx v[4];                   /* 0x08 */
    u64 pad48;
} BriGour;

typedef struct BriLine {            /* 0x80: closed 5-vertex line strip */
    unsigned int vif[4];
    u64 giftag[2], prim;
    BriGVtx v[5];                   /* 0x28 */
    u64 pad78;
} BriLine;

typedef struct BriPacket {          /* 0xd10 bytes per frame at brbuf+0x21c0 */
    unsigned int vif[4];
    u64 giftag[2] __attribute__((aligned(16)));
    BriSprt spr[14];                /* 0x020 */
    u64 tag3a0[2];
    BriSprt bar[18];                /* 0x3b0 */
    u64 tag830[2];
    BriGour gour[9];                /* 0x840 */
    u64 tagb10[2];
    BriGour sel[2];                 /* 0xb20 */
    u64 tagbc0[2];
    BriGour jr[BRI_EVENTS];                  /* 0xbd0 */
} BriPacket;

typedef struct BriRect {
    short x, y0, w, y;
} BriRect;

typedef struct BriefingBuf {
    u8 pad0[0x21c0 + BRI_BASE];
    BriPacket pk[2];                /* 0x21c0 */
    u8 pad3be0[0x3c00 - 0x3be0];
    BriGour back[2];                /* 0x3c00: 0x70 per frame */
    u8 pad3ca0[0x3cc0 - 0x3ca0];
    BriLine line[2][2];             /* 0x3cc0: 0x100 per frame */
    u8 pad3ec0[BRI_RECT_OFS - (0x3ec0 - BRI_SHIFT)];
    BriRect rect[BRI_EVENTS];                /* 0x63b0 */
    short col[4];                   /* 0x63d0 */
    u8 pad63d8[0x6618 + BRI_MID - BRI_TEXT_OFS];
    int mode;                       /* 0x6618 */
    int time;                       /* 0x661c */
    u8 pad6620[0x6628 - 0x6620];
    int stage;                      /* 0x6628 */
    u8 pad662c[0x6634 - 0x662c];
    int sel_anim;                   /* 0x6634 */
    int sel;                        /* 0x6638 */
    u8 pad663c[4];
    int wait;                       /* 0x6640 */
    int limit;                      /* 0x6644 */
    int start;                      /* 0x6648 */
    int page;                       /* 0x664c */
    u8 pad6650[4];
    int okuri;                      /* 0x6654 */
    u8 pad6658[0x667c - 0x6658];
    int power;                      /* 0x667c */
    int scroll;                     /* 0x6680 */
    u8 pad6684[0x6690 - 0x6684];
    int count;                      /* 0x6690 */
    u8 pad6694[0x66a8 - 0x6694 - BRI_MID + BRI_TAIL];
    int leader[2];                  /* 0x66a8 */
    u8 pad66b0[0x66b8 - 0x66b0];
    int lines[2];                   /* 0x66b8 */
    u8 pad66c0[0x6a38 - 0x66c0];
    int okuri_x, okuri_y;           /* 0x6a38 */
    int okuri_a, okuri_b;           /* 0x6a40 */
} BriefingBuf;

typedef struct BriGeneral {         /* maindata general, 0x290 */
    u8 pad0[0x258];
    int group;                      /* 0x258 */
    u8 pad25c[0x270 - 0x25c];
    short hp;                       /* 0x270 */
    u8 pad272[0x290 - 0x272];
} __attribute__((aligned(16))) BriGeneral;

typedef struct BriSide {
    BriGeneral general[12];         /* 0x1ec0 */
} BriSide;

typedef struct BriGroup {
    u8 pad[0x50];
} BriGroup;

extern BriefingBuf *brbuf;
extern BriSide maindata[2];
extern BriGroup group_info[2][255];
extern short bf_sp_data[14][9];
extern short bf_gaiyo_xy[][4];     /* original table uses a full address */
extern short bf_g_xy[5][4];
typedef struct { u8 r, g, b, a; } BriArmyColor;

extern BriArmyColor bf_seiryoku_color[7];
extern int selgifcnt;
extern int counter_345;
extern volatile int gScreenX, gScreenY, gResV_div;
extern int get_locus_id(BriGroup *group);
extern int g_get_blink(int frame, int period);

#define SPR_FRAME (DW2_FRAME_PARITY)
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define RGBAQ(r, g, b, a) SCE_GS_SET_RGBAQ(r, g, b, a, 1)
#define BLACK 0x100000000ULL

static __inline__ void set_init_data(int *out, short *in, int type)
{
    out[0] = in[0];
    out[2] = in[2];
    if (type < 1)
        type = 1;
    if (type == 1) {
        out[1] = in[1];
        out[3] = in[3];
    } else {
        out[1] = in[1] >> 1;
        out[3] = in[3] >> 1;
    }
}

static __inline__ void add_gscreen(int *v)
{
    v[0] += gScreenX;
    v[1] += gScreenY;
    v[2] += gScreenX;
    v[3] += gScreenY;
}

static __inline__ void sll_4(int *v)
{
    v[0] <<= 4;
    v[1] <<= 4;
    v[2] <<= 4;
    v[3] <<= 4;
}

static __inline__ void set_sprt_xyz(BriSprt *p, int *v, int z)
{
    p->x0 = v[0];
    p->y0 = v[1];
    p->z0 = z;
    p->x1 = v[2];
    p->y1 = v[3];
    p->z1 = z;
}

static __inline__ void set_gour_xyz(BriGour *p, int *v, int z)
{
    p->v[0].x = v[0];
    p->v[0].y = v[1];
    p->v[0].z = z;
    p->v[1].x = v[2];
    p->v[1].y = v[1];
    p->v[1].z = z;
    p->v[2].x = v[0];
    p->v[2].y = v[3];
    p->v[2].z = z;
    p->v[3].x = v[2];
    p->v[3].y = v[3];
    p->v[3].z = z;
}

static __inline__ void set_gour_col(BriGour *p, u64 c)
{
    p->v[3].rgba = c;
    p->v[2].rgba = c;
    p->v[1].rgba = c;
    p->v[0].rgba = c;
}

static __inline__ int get_blink(int frame, int period)
{
    int r = frame % period;

    return (frame / period) & 1 ? period - r : r;
}

static __inline__ void clip_ptr(int *value, int lo, int hi)
{
    if (*value > hi)
        *value = hi;
    if (*value < lo)
        *value = lo;
}


void moving_cut_disposal(void)
{
    BriPacket *pk = &brbuf->pk[SPR_FRAME];
    int rect[4];
    int i;

#if DW2_REGION >= DW2_REGION_EU
    /* Europe: the jr block address is the packet base plus a byte offset (jr at 0xbd0, 0x50 per block)
       formed separately, so the offset is its own induction variable and the add stays in the loop. */
    for (i = 0; i < BRI_EVENTS; i++) {
        int ofs = 0xbd0 + i * 0x50;
        u8 *p = (u8 *)pk;

        p += ofs;
        brbuf->rect[i].x = 0;
        brbuf->rect[i].y0 = 0;
        brbuf->rect[i].w = 0;
        brbuf->rect[i].y = 0;
        rect[0] = 0;
        rect[1] = 0;
        rect[3] = 0;
        rect[2] = 0;
        set_gour_xyz((BriGour *)p, rect, 0xfff8);
        set_gour_col((BriGour *)p, RGBAQ(0, 0, 0, 0));
    }
#else
    for (i = 0; i < BRI_EVENTS; i++) {
        brbuf->rect[i].x = 0;
        brbuf->rect[i].y0 = 0;
        brbuf->rect[i].w = 0;
        brbuf->rect[i].y = 0;
        rect[0] = 0;
        rect[1] = 0;
        rect[3] = 0;
        rect[2] = 0;
        set_gour_xyz(&pk->jr[i], rect, 0xfff8);
        set_gour_col(&pk->jr[i], RGBAQ(0, 0, 0, 0));
    }
#endif
}
#endif
