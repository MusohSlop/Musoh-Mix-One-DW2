#include "frame_parity.h"
/* killcnt.c: KCNT_DrawCombo */
#include "069_setprim.h"
#include "230_libvifpk.h"
#include "region.h"
#if DW2_PAL
#define KCNT_SETTLED_TIMER 96           /* EU (50 Hz): slti v1,a2,97; KCNT_SetCombo sets 104 */
#else
#define KCNT_SETTLED_TIMER 112
#endif

typedef unsigned long long u64;

enum {
    COMBO_DIGITS = 2,
    COMBO_TRAILS = 4,
    COMBO_MINIMUM = 5,
    COMBO_SETTLED_TIMER = KCNT_SETTLED_TIMER,
    BLANK_DIGIT = 10
};

typedef struct Vertex { u64 rgba; unsigned short u, v; int unused; unsigned short x, y; unsigned int z; } Vertex;
typedef struct GourTex { GsprmEnv env; u64 tex0, prim; Vertex vertex[4]; } GourTex;
typedef struct Packet {
    unsigned int vif[4];
    GsprmSprtPacket label;
    u64 label_padding;
    GourTex digits[COMBO_DIGITS * COMBO_TRAILS];
} Packet;
typedef union Coord { int i[4]; unsigned short h[8]; } Coord;
typedef struct { int x, y; } ComboPosition;
typedef struct { int red, green, blue, offset; } ComboColor;

extern Packet KComPkt[2];
extern GsprmTexInfo KComTexInfoGtex;
extern int KComTimer, KComBackUp;
extern ComboPosition KComNumXYPos[COMBO_DIGITS][4];
extern ComboColor KComNumColor[COMBO_TRAILS][4];
extern sceVif1Packet gVif1Packet[2];

#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | \
     ((u64)(minv) << 24) | ((u64)(maxv) << 34))

#define set_position(s, c, X, Y, Z) { \
    (s)->vertex[c].x = (gScreenX + (X)) << 4; \
    (s)->vertex[c].y = (gScreenY + (Y) / gResV_div) << 4; \
    (s)->vertex[c].z = (Z); \
}
#define RGBA(r, g, b, a) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | 0x100000000ULL)

static __inline__ void set_texture(GourTex *s, Coord *a, Coord *b)
{
    s->vertex[0].u = a->h[0] << 4;
    s->vertex[0].v = a->h[2] << 4;
    s->vertex[1].u = b->h[0] << 4;
    s->vertex[1].v = a->h[2] << 4;
    s->vertex[2].u = a->h[0] << 4;
    s->vertex[2].v = b->h[2] << 4;
    s->vertex[3].u = b->h[0] << 4;
    s->vertex[3].v = b->h[2] << 4;
    s->env.clamp.data = SCE_GS_SET_CLAMP(2, 2, a->i[0], b->i[0] - 1, a->i[1], b->i[1] - 1);
}

void KCNT_DrawCombo(void)
{
    Packet *packet;
    GourTex *s;
    GsprmTexInfo *t;
    Coord a, b;
    int power, count, fade, digit, offset, i, j;

    packet = &KComPkt[DW2_FRAME_PARITY];
    if (KComTimer == 0)
        return;
    if (KComBackUp < COMBO_MINIMUM)
        return;
    fade = 0;
    if (KComTimer > COMBO_SETTLED_TIMER)
        fade = KComTimer - COMBO_SETTLED_TIMER;
    power = 10;
    count = KComBackUp;
    for (i = 0; i < COMBO_DIGITS; i++) {
        if (count > power - 1)
            digit = count / power % 10;
        else
            digit = (i == COMBO_DIGITS - 1) ? 0 : BLANK_DIGIT;
        t = &KComTexInfoGtex;
        for (j = 0; j < COMBO_TRAILS; j++) {
            s = &packet->digits[i * COMBO_TRAILS + j];
            if (digit == BLANK_DIGIT || (KComTimer <= COMBO_SETTLED_TIMER && j != COMBO_TRAILS - 1)) {
                s->vertex[0].x = 0;
                s->vertex[0].y = 0;
                s->vertex[0].z = 0xffff;
                s->vertex[1].x = 0;
                s->vertex[1].y = 0;
                s->vertex[1].z = 0xffff;
                s->vertex[2].x = 0;
                s->vertex[2].y = 0;
                s->vertex[2].z = 0xffff;
                s->vertex[3].x = 0;
                s->vertex[3].y = 0;
                s->vertex[3].z = 0xffff;
            } else {
                offset = fade * (j * -4 + 12);
                set_position(s, 0, KComNumXYPos[i][0].x - offset * 2, KComNumXYPos[i][0].y, 0xffff);
                set_position(s, 1, KComNumXYPos[i][1].x + offset, KComNumXYPos[i][1].y, 0xffff);
                set_position(s, 2, KComNumXYPos[i][2].x - offset * 3, KComNumXYPos[i][2].y, 0xffff);
                set_position(s, 3, KComNumXYPos[i][3].x, KComNumXYPos[i][3].y, 0xffff);
                a.i[0] = t->u + t->w * digit;
                a.i[1] = t->v;
                b.i[0] = a.i[0] + t->w;
                b.i[1] = a.i[1] + t->h;
                set_texture(s, &a, &b);
                if (j == COMBO_TRAILS - 1) {
                    offset = fade ? 0 : 128;
                    s->env.alpha.data = 0x8000000044ULL;
                } else {
                    s->env.alpha.data = 0x8000000048ULL;
                    offset = 64 - fade * 8;
                }
                s->vertex[0].rgba = RGBA(KComNumColor[j][0].red, KComNumColor[j][0].green, KComNumColor[j][0].blue, offset);
                s->vertex[1].rgba = RGBA(KComNumColor[j][1].red, KComNumColor[j][1].green, KComNumColor[j][1].blue, offset);
                s->vertex[2].rgba = RGBA(KComNumColor[j][2].red, KComNumColor[j][2].green, KComNumColor[j][2].blue, offset);
                s->vertex[3].rgba = RGBA(KComNumColor[j][3].red, KComNumColor[j][3].green, KComNumColor[j][3].blue, offset);
            }
        }
        power /= 10;
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the combo as the renderer's draws: the label, then the digits' quads */
        int k;
        d2_open(packet, sizeof(*packet) / sizeof(u_long128));
        d2s_sprite(&packet->label);
        for (k = 0; k < COMBO_DIGITS * COMBO_TRAILS; k++)
            d2s_gourtex(&packet->digits[k]);
        d2_close(&gVif1Packet[DW2_FRAME_PARITY]);
    }
#else
    sceVif1PkRef(&gVif1Packet[DW2_FRAME_PARITY], (u_long128 *)packet,
                 sizeof(*packet) / sizeof(u_long128), 0, 0, 0);
#endif
}
