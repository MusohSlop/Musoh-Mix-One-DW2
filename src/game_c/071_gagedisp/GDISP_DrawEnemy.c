#include "071_gagedisp.h"

#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | \
     ((u64)(minv) << 24) | ((u64)(maxv) << 34))

extern EnemyPacket GdEnPkt[2];
extern TextureInfo GdEnTexInfo[17];
extern int GdEnNameID, GdEnModelID, GdEnTeamID, GdEnUnitID, GdEnGroupeID, GdEnDispFlag;
extern int GdEnMaxLenNow, GdEnLifeLenNow, GdEnLifeLenTimer, GdEnCorpsNameID, GdEnCorpsMorale;
extern volatile int gScreenX;
extern char gVif1Packet[2][32];
extern void MKNJ_ChgCharaName(void *, int, int, int, int);
extern void sceVif1PkRef(void *, void *, int, int, int, int);

void GDISP_DrawEnemy(void)
{
    int uv0[4], uv1[4];
    int i, level, x;
    EnemyPacket *packet;
    TextureInfo *tex, *info;
    Sprite *sprite;

    if (!GdEnDispFlag)
        return;
    tex = GdEnTexInfo;
    info = &tex[7];
    packet = &GdEnPkt[*(int *)0x70003ffc];
    sprite = &packet->sprites[7];
    uv0[0] = info->u + GdEnModelID % 8 * info->width;
    uv0[1] = info->v + GdEnModelID / 8 * info->height;
    sprite->tex0 = gdisp_texture_word(GdEnModelID + info->palette);
    sprite->u0 = uv0[0] << 4;
    sprite->v0 = uv0[1] << 4;
    uv1[0] = uv0[0] + info->width;
    sprite->u1 = uv1[0] << 4;
    uv1[1] = uv0[1] + info->height;
    sprite->v1 = uv1[1] << 4;
    sprite->clamp = SCE_GS_SET_CLAMP(2, 2, uv0[0], uv1[0] - 1, uv0[1], uv1[1] - 1);

    info = tex;
    packet->sprites[0].tex0 = gdisp_texture_word(GdEnTeamID + info->palette);
    info = &tex[3];
    sprite = &packet->sprites[3];
    sprite->x1 = (gScreenX + info->x + (GdEnMaxLenNow + info->width)) << 4;
    sprite->u1 = (GdEnMaxLenNow + (info->u + info->width)) << 4;
    sprite = &packet->sprites[4];
    sprite->x0 = (gScreenX + (tex[4].x + GdEnMaxLenNow)) << 4;
    sprite->x1 = (gScreenX + tex[4].x + (GdEnMaxLenNow + tex[4].width)) << 4;
    packet->sprites[6].x1 = (gScreenX + (tex[6].x + GdEnLifeLenNow)) << 4;
    packet->sprites[5].x1 = (gScreenX + (tex[5].x + (GdEnLifeLenNow + GdEnLifeLenTimer / 2))) << 4;
    MKNJ_ChgCharaName(packet->name, GdEnNameID, 72, 24, 0);
    MKNJ_ChgCharaName(packet->corps, GdEnCorpsNameID, 72, 16, 3);

    level = 100;
    info = &tex[9];
    sprite = &packet->sprites[9];
    for (i = 0; i < 8; i++, info++, sprite++, level += 100) {
        if (GdEnCorpsMorale < level)
            sprite->x1 = sprite->x0;
        else
            sprite->x1 = sprite->x0 + (info->width << 4);
    }
    x = (gScreenX + ((GdEnCorpsMorale % 100) << 6) / 100 + 154) << 4;
    *(unsigned short *)&packet->gage[0xd0] = x;
    *(unsigned short *)&packet->gage[0xb0] = x;
    sceVif1PkRef(gVif1Packet[*(int *)0x70003ffc], packet, 268, 0, 0, 0);
}
