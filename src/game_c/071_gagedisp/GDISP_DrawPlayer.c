#include "frame_parity.h"
/* gagedisp.c: player bars, ammunition digits and timed bonus gauges. */
#include "region.h"
#include "069_setprim.h"
#include "230_libvifpk.h"

#if DW2_REGION == DW2_REGION_DE /* Germany: longer name text, packet +0x700 */
#define GD_PL_NAME_US 0x1500
#define GD_PL_QWC 573
#elif DW2_REGION == DW2_REGION_FR /* France: longer name text, packet +0x600 */
#define GD_PL_NAME_US 0x1400
#define GD_PL_QWC 557
#else
#define GD_PL_NAME_US 0xe00
#define GD_PL_QWC 461
#endif
typedef struct PlayerGaugeSprite {
    GsprmSprtPacket gs;
    u_long64 padding;
} PlayerGaugeSprite;

typedef struct PlayerGaugePacket {
    unsigned int vif[4];
    PlayerGaugeSprite sprite[17];
    GsprmGourTexPacket name;
#if DW2_REGION >= DW2_REGION_US
    unsigned char name_us[GD_PL_NAME_US];   /* US: packet 0xee0 -> 0x1ce0 bytes (wider ASCII name text) */
#endif
} PlayerGaugePacket;

typedef struct Coord {
    int x, y, z, w;
} Coord;

extern PlayerGaugePacket GdPlPkt[2];
extern GsprmTexInfo GdPlTexInfo[17];
extern int GdPlMaxLenNow, GdPlLifeLenNow, GdPlLifeLenTimer, GdPlMusoLenNow;
extern int GdPlMusoRGB[4], GdPlTimeLen[3], GdPlYumiCount;
extern u_long64 (*gulClutData)[4], sprt_tex0;
extern sceVif1Packet gVif1Packet[2];

static __inline__ u_long64 palette_texture(int palette)
{
    return (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[palette + 80][0] >> 6) << 37);
}

static __inline__ void widen_bar(PlayerGaugeSprite *sprite, GsprmTexInfo *info, int delta)
{
    sprite->gs.xyz1.x = (gScreenX + ((unsigned short)info->x + ((unsigned short)info->w + delta))) << 4;
    sprite->gs.uv1.u = ((unsigned short)info->u + (unsigned short)info->w + delta) << 4;
}

static __inline__ void set_bar_length(PlayerGaugeSprite *sprite, GsprmTexInfo *info, int length)
{
    sprite->gs.xyz1.x = (gScreenX + ((unsigned short)info->x + (unsigned short)length)) << 4;
    sprite->gs.uv1.u = ((unsigned short)info->u + (unsigned short)length) << 4;
}

static __inline__ void move_end_cap(PlayerGaugeSprite *sprite, GsprmTexInfo *info, int delta)
{
    sprite->gs.xyz0.x = (gScreenX + ((unsigned short)info->x + delta)) << 4;
    sprite->gs.xyz1.x = (gScreenX + ((unsigned short)info->x + ((unsigned short)info->w + delta))) << 4;
}

static __inline__ void offset_end(PlayerGaugeSprite *sprite, GsprmTexInfo *info, int offset)
{
    sprite->gs.xyz1.x = (gScreenX + offset + (unsigned short)info->x) << 4;
}

static __inline__ void set_uv(PlayerGaugeSprite *sprite, Coord *uv)
{
    sprite->gs.uv0.u = (unsigned short)uv[0].x << 4;
    sprite->gs.uv0.v = (unsigned short)uv[0].y << 4;
    sprite->gs.uv1.u = (unsigned short)uv[1].x << 4;
    sprite->gs.uv1.v = (unsigned short)uv[1].y << 4;
}

void GDISP_DrawPlayer(void)
{
    Coord uv[2];
    PlayerGaugeSprite *s, *digit_sprite;
    GsprmTexInfo *t, *digit_info;
    int percent, delta = GdPlMaxLenNow - 64, i, place, index, arrows;
    PlayerGaugePacket *p = &GdPlPkt[DW2_FRAME_PARITY];
    u_long64 texture;
    GsprmTexInfo *tex = GdPlTexInfo, *tex2;

    s = &p->sprite[1];
    t = &tex[1];
    widen_bar(s, t, delta);
    s = &p->sprite[2];
    t = &tex[2];
    move_end_cap(s, t, delta);
    percent = GdPlLifeLenNow * 100 / GdPlMaxLenNow;
    if (percent >= 60)
        texture = palette_texture(19);
    else if (percent >= 30)
        texture = palette_texture(20);
    else
        texture = palette_texture(21);

    tex2 = GdPlTexInfo;
    s = &p->sprite[4];
    t = &tex2[4];
    set_bar_length(s, t, (unsigned short)GdPlLifeLenNow);
    s->gs.tex0 = texture;
    s = &p->sprite[3];
    t = &tex2[3];
    percent = GdPlLifeLenNow + GdPlLifeLenTimer / 2;
    set_bar_length(s, t, percent);
    s->gs.tex0 = texture;
    s = &p->sprite[5];
    t = &tex2[5];
    set_bar_length(s, t, (unsigned short)GdPlMusoLenNow);
    s->gs.rgbaq = GSPRM_RGBAQ(GdPlMusoRGB[0], GdPlMusoRGB[1], GdPlMusoRGB[2], GdPlMusoRGB[3], 1);

    arrows = GdPlYumiCount;
    place = 10;
    digit_sprite = &p->sprite[9];
    digit_info = &tex2[9];
    for (i = 0; i < 2; i++, digit_sprite++, digit_info++) {
        int digit;

        s = digit_sprite;
        if (arrows > place - 1)
            digit = arrows / place % 10;
        else
            digit = i == 1 ? 0 : 10;
        if (digit == 10) {
            /* FAKEMATCH: eight dead stores (flow deletes them) raise the loop's pass-1 insn count, so the
               DImode CLAMP constant is not worth moving in pass 1 and is hoisted in pass 2, after the
               digit_sprite giv init, as in the original preheader. */
            s->gs.xyz1.x = 0;
            s->gs.xyz1.x = 0;
            s->gs.xyz1.x = 0;
            s->gs.xyz1.x = 0;
            s->gs.xyz1.x = 0;
            s->gs.xyz1.x = 0;
            s->gs.xyz1.x = 0;
            s->gs.xyz1.x = 0;
            s->gs.xyz0.x = 0;
            s->gs.xyz0.y = 0;
            s->gs.xyz0.z = 65535;
            s->gs.xyz1.x = 0;
            s->gs.xyz1.y = 0;
            s->gs.xyz1.z = 65535;
        } else {
            u_long64 clamp;

            s->gs.xyz0.x = (gScreenX + (unsigned short)digit_info->x) << 4;
            s->gs.xyz0.y = (gScreenY + digit_info->y / gResV_div) << 4;
            s->gs.xyz0.z = 65535;
            s->gs.xyz1.x = (gScreenX + ((unsigned short)digit_info->x + (unsigned short)digit_info->w)) << 4;
            s->gs.xyz1.y = (gScreenY + (digit_info->y + digit_info->h) / gResV_div) << 4;
            s->gs.xyz1.z = 65535;
            uv[0].x = digit_info->u + digit_info->w * digit;
            uv[0].y = digit_info->v;
            uv[1].x = uv[0].x + digit_info->w;
            uv[1].y = uv[0].y + digit_info->h;
            clamp = GSPRM_CLAMP(2, 2, uv[0].x, uv[1].x - 1, uv[0].y, uv[1].y - 1);
            set_uv(s, uv);
            s->gs.env.clamp.data = clamp;
        }
        place /= 10;
    }
    for (i = 0; i < 3; i++) {
        if (!GdPlTimeLen[i]) {
            index = i + 11;
            s = &p->sprite[index];
            s->gs.xyz1.x = s->gs.xyz0.x;
            index = i + 14;
            s = &p->sprite[index];
            s->gs.xyz1.x = s->gs.xyz0.x;
        } else {
            index = i + 11;
            t = &GdPlTexInfo[index];
            s = &p->sprite[index];
            offset_end(s, t, 56);
            index = i + 14;
            t = &GdPlTexInfo[index];
            s = &p->sprite[index];
            s->gs.xyz1.x = (gScreenX + ((unsigned short)t->x + (unsigned short)GdPlTimeLen[i])) << 4;
        }
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the gauge as the renderer's draws: 17 sprites, then the name (US: a quad a letter) */
        int k;
        d2_open(p, sizeof(*p) / sizeof(u_long128));
        for (k = 0; k < 17; k++)
            d2s_sprite(&p->sprite[k].gs);
#if DW2_REGION >= DW2_REGION_US
        for (k = 0; k < 1 + GD_PL_NAME_US / sizeof(GsprmGourTexPacket); k++)  /* (MKNJ_SetCharaName's cells) */
#else
        for (k = 0; k < 1; k++)
#endif
            d2s_gourtex(&(&p->name)[k]);
        d2_close(&gVif1Packet[DW2_FRAME_PARITY]);
    }
#else
    sceVif1PkRef(&gVif1Packet[DW2_FRAME_PARITY], (u_long128 *)p,
                 sizeof(*p) / sizeof(u_long128), 0, 0, 0);
#endif
}
