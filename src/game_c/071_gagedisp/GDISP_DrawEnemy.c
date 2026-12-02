#include "frame_parity.h"
#include "071_gagedisp.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif

#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | \
     ((u64)(minv) << 24) | ((u64)(maxv) << 34))

extern EnemyPacket GdEnPkt[2];
extern TextureInfo GdEnTexInfo[17];
extern int GdEnNameID, GdEnModelID, GdEnTeamID, GdEnUnitID, GdEnGroupeID, GdEnDispFlag;
extern int GdEnMaxLenNow, GdEnLifeLenNow, GdEnLifeLenTimer, GdEnCorpsNameID, GdEnCorpsMorale;
extern char gVif1Packet[2][32];
extern void MKNJ_ChgCharaName(GD_MKNJ_CHG_PARAMS);
extern void sceVif1PkRef(void *, void *, int, int, int, int);

typedef struct Coord {
    int x, y, z, w;
} Coord;

static __inline__ void set_uv(Sprite *sprite, Coord *uv)
{
    sprite->u0 = (unsigned short)uv[0].x << 4;
    sprite->v0 = (unsigned short)uv[0].y << 4;
    sprite->u1 = (unsigned short)uv[1].x << 4;
    sprite->v1 = (unsigned short)uv[1].y << 4;
}

void GDISP_DrawEnemy(void)
{
    Coord uv[2];
    int i, level, x, model;
    u64 texture, clamp;
    EnemyPacket *packet;
    TextureInfo *tex, *info;
    Sprite *sprite;
    char *gage;

    if (!GdEnDispFlag)
        return;
    model = GdEnModelID;
    tex = GdEnTexInfo;
    info = &tex[7];
    packet = &GdEnPkt[DW2_FRAME_PARITY];
    sprite = &packet->sprites[7];
    texture = gdisp_texture_word(model + info->palette);
    uv[0].x = info->u + (model % 8) * info->width;
    uv[0].y = info->v + (model / 8) * info->height;
    uv[1].x = uv[0].x + info->width;
    uv[1].y = uv[0].y + info->height;
    clamp = 10 | ((u64)uv[0].x << 4) | ((u64)(uv[1].x - 1) << 14) | ((u64)uv[0].y << 24) | ((u64)(uv[1].y - 1) << 34);
    sprite->tex0 = texture;
    set_uv(sprite, uv);
    sprite->clamp = clamp;

    info = tex;
    packet->sprites[0].tex0 = gdisp_texture_word(GdEnTeamID + info->palette);
    info = &tex[3];
    sprite = &packet->sprites[3];
    sprite->x1 = (gScreenX + (info->x + (GdEnMaxLenNow + info->width))) << 4;
    sprite->u1 = (GdEnMaxLenNow + (info->u + info->width)) << 4;
    sprite = &packet->sprites[4];
    sprite->x0 = (gScreenX + (tex[4].x + GdEnMaxLenNow)) << 4;
    sprite->x1 = (gScreenX + (tex[4].x + (GdEnMaxLenNow + tex[4].width))) << 4;
    packet->sprites[6].x1 = (gScreenX + (tex[6].x + GdEnLifeLenNow)) << 4;
    level = GdEnLifeLenNow + GdEnLifeLenTimer / 2;
    packet->sprites[5].x1 = (gScreenX + (tex[5].x + level)) << 4;
    MKNJ_ChgCharaName(packet->name, GdEnNameID, GD_EN_NAME_CHG, 0);
    MKNJ_ChgCharaName(packet->corps, GdEnCorpsNameID, GD_EN_CORPS_CHG, 3);

    level = 100;
    for (i = 0; i < 8; i++, level += 100) {
        info = &tex[GD_EN_MORALE0 + i];
        sprite = &packet->sprites[GD_EN_MORALE0 + i];
        if (GdEnCorpsMorale >= level)
            sprite->x1 = sprite->x0 + (info->width << 4);
        else
            sprite->x1 = sprite->x0;
    }
    gage = packet->gage;
    level = ((GdEnCorpsMorale % 100) << 6) / 100 + GD_EN_MORALE_X;
    *(unsigned short *)(gage + 0xd0) = *(unsigned short *)(gage + 0xb0) = (gScreenX + level) << 4;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the gauge as the renderer's draws: the sprites, the name's and the corps' letters, the partial pip */
        d2_open(packet, sizeof(EnemyPacket) / 16);
        for (i = 0; i < GD_EN_SPRITES; i++)
            d2s_sprite(&packet->sprites[i]);
        for (i = 0; i < GD_EN_TEXT / 256; i++)
            d2s_gourtex(packet->name + i * 256);
        for (i = 0; i < GD_EN_TEXT / 256; i++)
            d2s_gourtex(packet->corps + i * 256);
        d2s_gour(packet->gage);
        d2_close(gVif1Packet[DW2_FRAME_PARITY]);
    }
#else
    sceVif1PkRef(gVif1Packet[DW2_FRAME_PARITY], packet, sizeof(EnemyPacket) / 16, 0, 0, 0);
#endif
}
