#include "frame_parity.h"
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

void Bri_set(void)
{
    int rect[4];
    BriPacket *pk;
    BriSprt *spr;
    BriGour *sel;
    BriGour *g;
    BriLine *l;
    u64 c;
    int t0, t1, t2, t3;
    int i, j, side, n, a, b, shade, x;

    pk = &brbuf->pk[SPR_FRAME];
    pk->spr[13].rgba = BLACK;
    spr = &pk->spr[3];
    spr[0].rgba = BLACK;
    spr[1].rgba = BLACK;
    spr = &pk->spr[5];
    for (i = 0; i < 8; i++, spr++)
        spr->rgba = BLACK;
    g = &pk->gour[5];
    set_gour_col(g, BLACK);
    g = &pk->gour[0];
    set_gour_col(g, BLACK);
    for (i = 0; i < 2; i++) {
        set_gour_col(&pk->gour[7 + i], BLACK);
        l = &brbuf->line[SPR_FRAME][i];
        l->v[0].rgba = BLACK;
        l->v[1].rgba = BLACK;
        l->v[2].rgba = BLACK;
        l->v[3].rgba = BLACK;
        l->v[4].rgba = BLACK;
    }
    g = &pk->gour[6];
    set_gour_col(g, BLACK);
    for (i = 0; i < 18; i++)
        pk->bar[i].rgba = BLACK;
    /* FAKEMATCH: the g++ is dead (g is set again at the top of the body) */
    for (i = 0; i < BRI_EVENTS; i++, g++) {
        g = &pk->jr[i];
        set_gour_col(g, BLACK);
    }
    switch (brbuf->stage + (brbuf->stage > 0 && brbuf->mode == 1)) {
    case 1:
        if (brbuf->wait != 0)
            brbuf->wait--;
        if (brbuf->start != 0 && brbuf->wait == 0) {
            brbuf->okuri = 2;
            shade = 128;
#if DW2_REGION >= DW2_REGION_US
        } else if (brbuf->limit == 8 && brbuf->wait == 0) {
#else
        } else if (*(long long *)&brbuf->wait == 0xa00000000LL) {
#endif
            shade = 128;
            brbuf->okuri = 1;
        } else {
            shade = 0;
            brbuf->okuri = 0;
        }
        spr = &pk->spr[13];
        set_init_data(rect, bf_sp_data[13], gResV_div);
        i = brbuf->page;
        if (i >= 10)
            i = 9;
        rect[1] += bf_gaiyo_xy[0][3] * i / gResV_div;
        rect[3] = rect[1] + 24 / gResV_div;
        brbuf->okuri_x = rect[0];
        brbuf->okuri_y = rect[1] * gResV_div;
        add_gscreen(rect);
        sll_4(rect);
        set_sprt_xyz(spr, rect, 0xfff8);
        if (shade > 0)
            j = get_blink(brbuf->time * 8, 128) + 32;
        else
            j = 0;
        brbuf->okuri_a = shade;
        brbuf->okuri_b = j;
        spr->rgba = RGBAQ(shade, shade, shade, j);
        break;
    case 3:
        side = 0;
        goto army;
    case 4:
        side = 1;
    army:
        if (brbuf->sel_anim != 0) {
            if (brbuf->sel_anim >= 6)
                shade = (10 - brbuf->sel_anim) * 25 + 64;
            else
                shade = brbuf->sel_anim * 25 + 64;
        } else
            shade = 64;
        spr = &pk->spr[3];
        if (brbuf->sel == 1)
            spr->rgba = RGBAQ(shade, shade, shade, 128);
        else
            spr->rgba = RGBAQ(64, 64, 64, 128);
        spr++;
        if (brbuf->sel == 2)
            spr->rgba = RGBAQ(shade, shade, shade, 128);
        else
            spr->rgba = RGBAQ(64, 64, 64, 128);
        j = maindata[side].general[brbuf->leader[side]].hp / 100;
        clip_ptr(&j, 0, 8);
        spr = &pk->spr[5];
        for (i = 0; i < j; i++, spr++)
            spr->rgba = RGBAQ(128, 128, 128, 128);
        g = &pk->gour[5];
        set_init_data(rect, bf_g_xy[1], gResV_div);
        {
            int p = brbuf->power;

            j = p <= 256 ? p : 256;
        }
        j /= 2;
        rect[2] = rect[0] + j;
        add_gscreen(rect);
        sll_4(rect);
        set_gour_xyz(g, rect, 0xfff8);
        g->v[0].rgba = RGBAQ(0, 128, 160, 128);
        g->v[1].rgba = RGBAQ(0, j * 80 / 128 + 128, j * 80 / 128 + 160, 128);
        g->v[2].rgba = RGBAQ(0, 32, 64, 128);
        g->v[3].rgba = RGBAQ(0, 32, 64, 128);
        g = &pk->gour[0];
        g->v[0].rgba = RGBAQ(160, 160, 255, 128);
        g->v[1].rgba = RGBAQ(0, 0, 96, 128);
        g->v[2].rgba = RGBAQ(160, 160, 255, 128);
        g->v[3].rgba = RGBAQ(0, 0, 96, 128);
        for (j = 0; j < 2; j++) {
            l = &brbuf->line[SPR_FRAME][j];
            g = &pk->gour[7 + j];
            if (j == 1) {
                int *lines;
                short *xy = bf_g_xy[4];

                set_init_data(rect, xy, gResV_div);
                lines = brbuf->lines;
                lines += side;
                add_gscreen(rect);
                rect[3] += *lines * 28 / gResV_div;
                sll_4(rect);
                g->v[0].x = rect[0];
                g->v[0].y = rect[1];
                g->v[0].z = 0xfff0;
                g->v[1].x = rect[2];
                g->v[1].y = rect[1];
                g->v[1].z = 0xfff0;
                g->v[2].x = rect[0];
                g->v[2].y = rect[3];
                g->v[2].z = 0xfff0;
                g->v[3].x = rect[2];
                g->v[3].y = rect[3];
                brbuf->col[0] = bf_g_xy[4][0];
                brbuf->col[1] = bf_g_xy[4][1];
                g->v[3].z = 0xfff0;
                brbuf->col[2] = bf_g_xy[4][2];
                brbuf->col[3] = bf_g_xy[4][3] + *lines * 28;
                if (*lines == 0)
                    brbuf->col[3] -= 2;
                {
                short *c = brbuf->col;
                int x, y;

                x = gScreenX + c[0];
                y = gScreenY + c[1] / gResV_div;
                l->v[0].x = x << 4;
                l->v[0].y = y << 4;
                l->v[0].z = 0xfff8;
                l->v[4].x = x << 4;
                l->v[4].y = y << 4;
                l->v[4].z = 0xfff8;
                x = gScreenX + c[2];
                l->v[1].x = x << 4;
                l->v[1].y = y << 4;
                l->v[1].z = 0xfff8;
                y = gScreenY + c[3] / gResV_div;
                l->v[2].x = x << 4;
                l->v[2].y = y << 4;
                l->v[2].z = 0xfff8;
                x = gScreenX + c[0];
                l->v[3].x = x << 4;
                l->v[3].y = y << 4;
                l->v[3].z = 0xfff8;
                }
            }
            i = get_locus_id(&group_info[side][maindata[side].general[brbuf->leader[side]].group]);
            set_gour_col(g, RGBAQ(bf_seiryoku_color[i].r, bf_seiryoku_color[i].g,
                          bf_seiryoku_color[i].b, bf_seiryoku_color[i].a));
            brbuf->col[0] = (signed char)bf_seiryoku_color[i].r < 0 ? 255 : bf_seiryoku_color[i].r * 2;
            brbuf->col[1] = (signed char)bf_seiryoku_color[i].g < 0 ? 255 : bf_seiryoku_color[i].g * 2;
            brbuf->col[2] = (signed char)bf_seiryoku_color[i].b < 0 ? 255 : bf_seiryoku_color[i].b * 2;
            l->v[4].rgba = l->v[3].rgba = l->v[2].rgba = l->v[1].rgba = l->v[0].rgba =
                RGBAQ(brbuf->col[0], brbuf->col[1], brbuf->col[2], 128);
        }
        break;
    case 5:
        g = &pk->gour[6];
        g->v[0].rgba = RGBAQ(160, 160, 255, 128);
        g->v[2].rgba = RGBAQ(160, 160, 255, 128);
        g->v[1].rgba = RGBAQ(0, 0, 96, 128);
        g->v[3].rgba = RGBAQ(0, 0, 96, 128);
        for (i = 0; i < 18; i++)
            pk->bar[i].rgba = RGBAQ(128, 128, 128, 128);
        break;
    case 6:
        for (i = 0; i < brbuf->count; i++) {
            rect[0] = brbuf->rect[i].x;
#if DW2_REGION >= DW2_REGION_US
            /* US: the frame rect is x, y, w, h (JP: the 4th short is the y used, height fixed at 18) */
            rect[1] = brbuf->rect[i].y0 / gResV_div;
            rect[2] = brbuf->rect[i].x + brbuf->rect[i].w;
            rect[3] = rect[1] + brbuf->rect[i].y / gResV_div + 1;
#else
            rect[1] = brbuf->rect[i].y / gResV_div;
            rect[2] = brbuf->rect[i].x + brbuf->rect[i].w;
            rect[3] = rect[1] + 18 / gResV_div + 1;
#endif
            add_gscreen(rect);
            sll_4(rect);
            g = &pk->jr[i];
            set_gour_xyz(g, rect, 0xfff8);
            set_gour_col(g, RGBAQ(0, 0, 0, 48));
        }
        break;
    }

    spr = &pk->spr[0];
    {
        int y0 = (gScreenY + (brbuf->scroll + 60) / gResV_div) << 4;
        int y1;

        spr[0].y0 = spr[1].y0 = spr[2].y0 = y0;
        y1 = (gScreenY + (brbuf->scroll + 92) / gResV_div) << 4;
        spr[0].y1 = spr[1].y1 = spr[2].y1 = y1;
    }
    rect[0] = bf_sp_data[0][0] + 2;
    t0 = brbuf->scroll + 4;
    rect[1] = (bf_sp_data[0][1] + t0) / gResV_div;
    rect[2] = bf_sp_data[2][2] - 2;
    t1 = brbuf->scroll + 16;
    rect[3] = (bf_sp_data[0][1] + t1) / gResV_div;
    add_gscreen(rect);
    sll_4(rect);
    g = &pk->gour[3];
    set_gour_xyz(g, rect, 0xfff8);
    t2 = brbuf->scroll - 16;
    rect[1] = ((bf_sp_data[0][3] + t2) / gResV_div + gScreenY) << 4;
    t3 = brbuf->scroll - 2;
    rect[3] = ((bf_sp_data[0][3] + t3) / gResV_div + gScreenY) << 4;
    set_gour_xyz(&pk->gour[4], rect, 0xfff8);

    {
    int i;
    a = brbuf->sel_anim;
    b = brbuf->sel;
    sel = pk->sel;
    for (i = 0; i < selgifcnt * 2; i++)
        set_gour_col(&sel[i], BLACK);
    x = counter_345;
    if ((unsigned)(b - 1) < 2 && a != 0) {
        int c0, c1, c2;

        c0 = a;
        c1 = ((10 - c0) << 7) / 9;
        c0 = (c0 << 7) / 9;
        c2 = c0 - 64;
        if (c2 < 0)
            c2 = 0;
        if (b == 2)
            sel += selgifcnt;
        for (i = 0; i < selgifcnt; i++, sel++) {
            sel->v[0].rgba = RGBAQ(224, 224, 255, c2);
            sel->v[1].rgba = RGBAQ(240, 240, 255, c0);
            sel->v[2].rgba = RGBAQ(255, 255, 255, c1);
            sel->v[3].rgba = RGBAQ(224, 224, 255, c2);
        }
    }

    }
    {
        BriGour *g;
        u64 c = RGBAQ(0, 0, 0, 128);
        int t = x >> 3;

        g = (BriGour *)((char *)brbuf + SPR_FRAME * 0x70 + 0x3c00 - BRI_SHIFT + BRI_BASE);
        g->v[0].rgba = (u64)(g_get_blink(t, 64) + 16) << 16 | c;
        g->v[1].rgba = (u64)(g_get_blink(t + 32, 64) + 16) << 16 | c;
        g->v[2].rgba = (u64)(g_get_blink(t + 64, 64) + 16) << 16 | c;
        g->v[3].rgba = (u64)(g_get_blink(t + 96, 64) + 16) << 16 | c;
    }
    counter_345++;
}
