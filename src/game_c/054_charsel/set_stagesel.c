#include "frame_parity.h"
#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define SSEL_TITLE_N 6
#define SSEL_SUB_N 12
#define SSEL_MODE_N 10
#elif DW2_REGION == DW2_REGION_DE
#define SSEL_TITLE_N 9
#define SSEL_SUB_N 6
#define SSEL_MODE_N 12
#else
#define SSEL_TITLE_N 5    /* 144-byte font packets per frame (as 054_charsel.h) */
#define SSEL_SUB_N 6
#define SSEL_MODE_N 10
#endif
#if DW2_REGION == DW2_REGION_FR
#define SSEL_TEAM_W 504   /* team-name line width */
#elif DW2_REGION == DW2_REGION_DE
#define SSEL_TEAM_W 564
#else
#define SSEL_TEAM_W 480
#endif
#define SSEL_MODE_OFS (5440 + 288 * (SSEL_TITLE_N + SSEL_SUB_N))
#define SSEL_TIMER_OFS (SSEL_MODE_OFS + 288 * SSEL_MODE_N + 400)   /* 11888 in JP/US/EU */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;

typedef struct { u64 color; char pad[16]; } ColorVertex;
typedef struct { u64 texture, pad; ColorVertex v[4]; } Gour;
typedef struct SpritePacket {
    u64 texture, primitive, color, uv0, xyz0, uv1, xyz1, pad;
} Sprite;
typedef struct GourPacket {
    u64 primitive;
    struct { u64 rgba, xyz; } vertex[4];
    u64 pad;
} GourPacket;
typedef struct {
    char pad[16];
    u16 x0, y0;
    unsigned z0;
    char pad1[8];
    u16 x1, y1;
    unsigned z1;
    char pad2[8];
    u16 x2, y2;
    unsigned z2;
} Triangle;
typedef struct {
    char environment[2][144];
    char packets[2][0xa10];
    char title[2][SSEL_TITLE_N][144], subtitle[2][SSEL_SUB_N][144], mode[2][SSEL_MODE_N][144];
    struct FontSlots {
        int handles[50], active[50];
    } font;
    int timer, previous, current, direction, frame, reserved;
    u64 texture[8];
} Select;

extern Select *ssel_buff;
extern u8 can_use_stage[8];
extern int blink;
extern volatile int gResV_div, gScreenX, gScreenY;
extern short ss_init_data[144], stage_point_data[8][2];
extern char *stage_team_data[8];
extern void ss_set_stname_marker_def(int *, int), g_ivector_SLL_4(int *);
extern void g_set_SprtXYZ(Sprite *, int *, int), g_ivector_SetInitData(int *, short *, int);
extern void g_set_SprtUV(Sprite *, int *), g_ivector_ADD_gScreen(int *), ss_set_waku_def(int *);
extern void g_set_GourXYZ(GourPacket *, int *, int), g_all_clear_font_moji(struct FontSlots *);
extern void KWindowPutType(int), g_kWindowCol(int, int);
#if DW2_REGION >= DW2_REGION_US
/* US only (SLUS_200.79 0x3719f0): x offset of each stage's team-name line, {-110, -150, -170, -160,
   -180, -180, -170, -130}; the US line is 480 wide (JP 176 at x + 9). */
extern int stnm_usa_xy[8];
#endif
extern int g_set_font_moji(struct FontSlots *, const char *, int, int, int, int, int);
#if DW2_REGION >= DW2_REGION_EU
extern int g_set_font_mojiF(struct FontSlots *, const char *, int, int, int, int, int, int, int, int);
#endif

static __inline__ void colors(Gour *p, u64 color)
{
    p->v[3].color = color;
    p->v[2].color = color;
    p->v[1].color = color;
    p->v[0].color = color;
}

static __inline__ u64 rgba(int value, int alpha)
{
    return (u64)value | ((u64)value << 8) | ((u64)value << 16) | ((u64)alpha << 24) | 0x100000000ULL;
}

static __inline__ void triangle_rect(int *triangle, Triangle *tri)
{
    triangle[0] = stage_point_data[ssel_buff->current][0];
    triangle[1] = stage_point_data[ssel_buff->current][1] / gResV_div;
    triangle[2] = ss_init_data[99] - 8;
    triangle[3] = (ss_init_data[100] - 8) / gResV_div;
    g_ivector_ADD_gScreen(triangle);
    g_ivector_SLL_4(triangle);
    tri->x0 = triangle[0];
    tri->y0 = triangle[1];
    tri->z0 = 65528;
    tri->x1 = triangle[2];
    tri->y1 = triangle[3];
    tri->z1 = 65528;
    tri->x2 = triangle[2] + 384;
    tri->y2 = triangle[3];
    tri->z2 = 65528;
}

void set_stagesel(void)
{
    int i, shade, rect[4], triangle[4], cx, cy;
    char *p = ssel_buff->packets[DW2_FRAME_PARITY];
    Sprite *spr;
    Triangle *tri;
    GourPacket *waku;
    Sprite *last;
    Sprite *first;

    if (ssel_buff->timer > 0) {
        ssel_buff->timer--;
        if (ssel_buff->timer > 5)
            shade = 10 - ssel_buff->timer;
        else
            shade = ssel_buff->timer;
        {
            u64 color = rgba(shade * 192 / 5 + 64, 128);
            first = (Sprite *)(p + 208);
            tri = (Triangle *)(p + 1392);
            for (i = 0; i < 2; i++) {
                Gour *a = (Gour *)(p + 928 + i * 112), *b = (Gour *)(p + 1152 + i * 112);
                if (ssel_buff->direction == 2) {
                    a = (Gour *)(p + 1152 + i * 112);
                    b = (Gour *)(p + 928 + i * 112);
                }
                colors(a, color);
                colors(b, 0x180404040ULL);
            }
        }
    } else {
        ssel_buff->previous = ssel_buff->current;
        first = (Sprite *)(p + 208);
        tri = (Triangle *)(p + 1392);
        for (i = 0; i < 4; i++)
            colors((Gour *)(p + 928 + i * 112), 0x180404040ULL);
    }

    spr = first;
    for (i = 1; i < 12; i++, spr++) {
        if (i == 11) {
            u64 texture = ssel_buff->texture[ssel_buff->current];
            spr->texture = texture;
        }
#if DW2_REGION >= DW2_REGION_US
        if (i == 9) {
#else
        if ((unsigned)(i - 9) < 2) {
#endif
            ss_set_stname_marker_def(rect, i);
            g_ivector_SLL_4(rect);
            g_set_SprtXYZ(spr, rect, 65528);
        }
        if ((unsigned)(i - 1) < 8) {
            int alpha = 128;
            if (i == ssel_buff->current + 1) {
                int count = blink;
                if (count & 128)
                    shade = 255 - ((count & 127) << 1);
                else
                    shade = (count & 127) << 1;
            } else {
                shade = 96;
                if (!can_use_stage[i - 1]) {
                    shade = 48;
                    alpha = 0;
                }
            }
            spr->color = rgba(shade, alpha);
            blink++;
        }
        if (i == 9) {
            shade = (ss_init_data[88] - ss_init_data[86]) * ssel_buff->current;
            g_ivector_SetInitData(rect, ss_init_data + 85, 1);
            rect[1] += shade;
            rect[3] += shade;
            g_ivector_SLL_4(rect);
            g_set_SprtUV(spr, rect);
        }
    }

    if (ssel_buff->timer == 0) {
        triangle_rect(triangle, tri);
    } else {
        tri->x0 = 65535;
        tri->y0 = 65535;
        tri->z0 = 65528;
        tri->x1 = 65535;
        tri->y1 = 65535;
        tri->z1 = 65528;
        tri->x2 = 65535;
        tri->y2 = 65535;
        tri->z2 = 65528;
    }

    shade = ssel_buff->timer + 1;
    cx = gScreenX + stage_point_data[ssel_buff->current][0];
    cy = gScreenY + stage_point_data[ssel_buff->current][1] / gResV_div;
    ss_set_waku_def(rect);
    if (ssel_buff->timer) {
        int *r = rect;    /* Europe (rect at sp+16): r[1..3] read through the pointer; JP/US same code */
        r[0] = cx + (r[0] - cx) / shade;
        r[1] = cy + (r[1] - cy) / shade;
        r[2] = cx + (r[2] - cx) / shade;
        r[3] = cy + (r[3] - cy) / shade;
    }
    g_ivector_SLL_4(rect);
    waku = (GourPacket *)(p + 112);
    last = (Sprite *)(p + 848);
    spr = last;
    g_set_GourXYZ(waku, rect, 65528);
    g_ivector_SetInitData(rect, ss_init_data + 99, gResV_div);
    g_ivector_ADD_gScreen(rect);
    if (ssel_buff->timer) {
        int *r = rect;    /* Europe (rect at sp+16): r[1..3] read through the pointer; JP/US same code */
        r[0] = cx + (r[0] - cx) / shade;
        r[1] = cy + (r[1] - cy) / shade;
        r[2] = cx + (r[2] - cx) / shade;
        r[3] = cy + (r[3] - cy) / shade;
    }
    g_ivector_SLL_4(rect);
    g_set_SprtXYZ(spr, rect, 65528);
    g_all_clear_font_moji(&ssel_buff->font);
#if DW2_REGION < DW2_REGION_US
    KWindowPutType(2);
#endif
    g_kWindowCol(15, 15);
#if DW2_REGION >= DW2_REGION_US
    {
        int x = stage_point_data[ssel_buff->current][0] + stnm_usa_xy[ssel_buff->current];
#if DW2_REGION >= DW2_REGION_EU
        /* Europe: g_set_font_mojiF with a 12 x 22 glyph size, y + 16 (PAL). */
        g_set_font_mojiF(&ssel_buff->font, stage_team_data[ssel_buff->current], x,
                         stage_point_data[ssel_buff->current][1] + 16, SSEL_TEAM_W, 22, 12, 22, 0, 0);
#else
        g_set_font_moji(&ssel_buff->font, stage_team_data[ssel_buff->current], x,
                        stage_point_data[ssel_buff->current][1] + 12, 480, 22, 1);
#endif
    }
#else
    g_set_font_moji(&ssel_buff->font, stage_team_data[ssel_buff->current],
                    stage_point_data[ssel_buff->current][0] + 9,
                    stage_point_data[ssel_buff->current][1] + 12, 176, 22, 0);
#endif
#if DW2_REGION < DW2_REGION_US
    KWindowPutType(0);
#endif
}
