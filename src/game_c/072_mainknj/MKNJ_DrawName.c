/* mainknj.c: MKNJ_DrawName. Rewritten from the asm (wave 6, big3d); replaces the m2c draft. */
#include "ee_macros.h"
#include "009_gsfunc.h"
#include "069_setprim.h"
#include "072_mainknj.h"
#include "230_libvifpk.h"
#include "247_libvu0.h"

typedef union MknjIVec {
    int i[4];
    u16 h[8];
} MknjIVec;

typedef struct MknjXyz {
    u16 x, y;
    u32 z;
} MknjXyz;

/* Icon sprite (208 bytes). */
typedef struct MknjIcon {
    u64 head[18];
    u64 tex0;                   /* 0x90 */
    u64 pad98;
    u64 rgbaq;                  /* 0xa0 */
    u64 uv0;
    MknjXyz xyz0;               /* 0xb0 */
    u64 uv1;
    MknjXyz xyz1;               /* 0xc0 */
    u64 padc8;
} MknjIcon;

typedef struct MknjNamePacket {
    u64 tag[2];
    GsprmGourTexPacket name;    /* 0x10 */
    MknjIcon icon[4];           /* 0x110 */
} MknjNamePacket;

typedef struct MknjCharInfo {
    u8 pad0[12];
    short icon0;                /* 0x0c */
    short pad0e;
    short icon1;                /* 0x10 */
    u8 pad12[3];
    u8 color;                   /* 0x15 */
    u8 pad16[15];
    u8 kind;                    /* 0x25 */
} MknjCharInfo;

typedef struct MknjChar {
    u8 pad0[8];
    MknjCharInfo *info;         /* 0x08 */
    GsCoord *coordinates;       /* 0x0c */
    u8 pad10[22];
    signed char active;         /* 0x26 */
    u8 pad27[5];
    short timer;                /* 0x2c */
    u8 pad2e[8626];
} MknjChar;

typedef struct MknjFog {
    u8 prefix[16];
    float base, scale;
} MknjFog;

extern struct { u8 pad[0x3e30]; MknjCharInfo *player; } maindata;
extern MknjChar *gDData;
extern u64 sprt_tex0;
extern int MKNJ_NameDisp;
extern MknjNamePacket MKNJ_NamePkt[2][28];
extern sceVu0FVECTOR MKNJ_NamePoint;
extern sceVu0FMATRIX GsWSMATRIX;
extern sceVu0FVECTOR GSPRM_ClipMinv, GSPRM_ClipMaxv;
extern MknjFog Fog_inf;
extern sceVif1Packet gVif1Packet[2];

extern void GetViewRot(float *);

#define MKNJ_DBUF (*(int *)0x70003ffc)

void MKNJ_DrawName(void)
{
    sceVu0FVECTOR rot;
    sceVu0FVECTOR pos;
    sceVu0IVECTOR iv;
    MknjIVec p0, p1, p2;
    sceVu0FMATRIX rotm;
    sceVu0FMATRIX local;
    sceVu0FMATRIX screen;
    u64 tex0[2];
    sceVu0FVECTOR v;
    int player;
    float (*lm)[4];
    int i;

    if (gGameMode & 0x802)
        return;
    player = maindata.player->kind;
    GetViewRot(pos);
    {
        float rx = pos[0], ry = pos[1];

        rot[3] = 1.0f;
        rot[0] = rx;
        rot[1] = ry;
        rot[2] = 0.0f;
        ee_unit_matrix(rotm);
        ee_vu0_rot_matrix_z(rotm, rotm, rot[2]);
        ee_vu0_rot_matrix_x(rotm, rotm, rx);
        ee_vu0_rot_matrix_y(rotm, rotm, ry);
    }
    lm = local;
    {
        u64 base = sprt_tex0 & 0xfff8001fffffffffULL;

        tex0[0] = base | ((gulClutData[516] >> 6) << 37);
        tex0[1] = base | ((gulClutData[520] >> 6) << 37);
    }
    for (i = 0; i < 28; i++) {
        int dbuf = MKNJ_DBUF;
        MknjChar *cd = &gDData[i];
        MknjNamePacket *pkt = &MKNJ_NamePkt[dbuf][i];
        MknjCharInfo *info;
        MknjTex *tex;
        GsCoord *coordinates;
        GsCoord *nameCoord;
        float (*world)[4];
        float *trans;
        float q;
        GsprmGourTexPacket *ns;
        unsigned int kind;
        int alpha, t;

        if (!cd->active)
            continue;
        info = cd->info;
        if (info->kind == player && !info->color)
            continue;
        tex = &MKNJ_Tex[info->kind];
        coordinates = cd->coordinates;
        if (!coordinates)
            continue;
        nameCoord = &coordinates[11];
        if (!nameCoord)
            continue;
        world = nameCoord->workm[dbuf];
        if (!world)
            continue;
        trans = world[3];
        if (!trans)
            continue;
        pos[0] = trans[0];
        pos[1] = trans[1] - 40.0f;
        pos[2] = trans[2];
        pos[3] = 1.0f;
        sceVu0TransMatrix(lm, rotm, pos);
        sceVu0MulMatrix(screen, GsWSMATRIX, lm);
        if (sceVu0ClipAll(GSPRM_ClipMinv, GSPRM_ClipMaxv, GsWSMATRIX, &pos, 1))
            continue;
        sceVu0ApplyMatrix(v, screen, MKNJ_NamePoint);
        q = 1.0f / v[3];
        sceVu0ScaleVector(v, v, q);
        v[3] = Fog_inf.base + Fog_inf.scale * q;
        if (v[3] > 255.0f)
            v[3] = 255.0f;
        else if (v[3] < 0.0f)
            v[3] = 0.0f;
        v[2] *= 0.0625f;
        v[3] *= 0.0625f;
        sceVu0FTOI4Vector(iv, v);
        ns = &pkt->name;
        alpha = (iv[3] + 1) / 2;
        kind = info->kind;
        if (kind >= 200 || (!MKNJ_NameDisp && (kind == 127 || (t = cd->timer) > 180))) {
            ns->v[0].xyz.y = 0;
            ns->v[3].xyz.z = 0;
            ns->v[1].xyz.x = 0;
            ns->v[0].xyz.z = 0;
            ns->v[1].xyz.y = 0;
            ns->v[1].xyz.z = 0;
            ns->v[2].xyz.z = 0;
            ns->v[2].xyz.x = 0;
            ns->v[2].xyz.y = 0;
            ns->v[3].xyz.x = 0;
            ns->v[3].xyz.y = 0;
            ns->v[0].xyz.x = 0;
        } else {
            if (!MKNJ_NameDisp && t > 148)
                alpha = (180 - t) * alpha / 32;
            {
                u64 mask = 0xffffffff00ffffffULL;
                u64 a;
                int u0, v0, u1, dy;
                int *c;

                p0.i[0] = iv[0];
                p1.i[0] = iv[0] + (tex->width * 24 << 4);
                dy = iv[1] - 384 / gResV_div;
                u0 = tex->code % 42 * 24;
                ns->v[0].xyz.z = iv[2];
                ns->v[2].xyz.x = p0.h[0];
                ns->v[3].xyz.y = p1.h[2];
                p0.i[1] = dy;
                ns->v[1].xyz.y = p0.h[2];
                ns->v[3].xyz.z = iv[2];
                ns->v[0].xyz.x = p0.h[0];
                ns->v[3].xyz.x = p1.h[0];
                ns->v[1].xyz.x = p1.h[0];
                ns->v[1].xyz.z = iv[2];
                ns->v[2].xyz.z = iv[2];
                a = (u64)alpha << 24;
                ns->v[0].xyz.y = p0.h[2];
                v0 = tex->code / 42 * 24;
                p0.i[0] = u0;
                u1 = tex->width * 24 + u0;
                p0.i[1] = v0;
                p1.i[1] = iv[1];
                ns->v[2].xyz.y = p1.h[2];
                p1.i[1] = v0 + 24;
                p1.i[0] = u1;
                ns->v[2].uv.u = p0.h[0] << 4;
                ns->v[1].uv.u = p1.h[0] << 4;
                ns->v[0].uv.v = p0.h[2] << 4;
                ns->v[3].uv.u = p1.h[0] << 4;
                ns->v[1].uv.v = p0.h[2] << 4;
                ns->v[0].uv.u = p0.h[0] << 4;
                ns->v[3].uv.v = p1.h[2] << 4;
                ns->v[2].uv.v = p1.h[2] << 4;
                ns->v[1].rgbaq = (ns->v[1].rgbaq & mask) | a;
                ns->v[0].rgbaq = (ns->v[0].rgbaq & mask) | a;
                ns->env.clamp.data = 10 | ((u64)u0 << 4) | ((u64)(u1 - 1) << 14)
                                     | ((u64)p0.i[1] << 24) | ((u64)(v0 + 23) << 34);
                c = (int *)&MKNJ_NameColor[info->color].rgba[8];
                ns->v[2].rgbaq = (u64)c[0] | ((u64)1 << 32) | (((u64)c[2] << 16) | ((u64)c[1] << 8)) | a;
                c = (int *)&MKNJ_NameColor[info->color].rgba[12];
                ns->v[3].rgbaq = (u64)c[0] | ((u64)1 << 32) | (((u64)c[2] << 16) | ((u64)c[1] << 8)) | a;
            }
        }
        if (!MKNJ_NameDisp || (info->kind >= 200 && !info->color)) {
            MknjIcon *ic = pkt->icon;
            int j;

            for (j = 3; j >= 0; j--, ic++) {
                ic->xyz0.x = 0;
                ic->xyz0.y = 0;
                ic->xyz0.z = 0;
                ic->xyz1.x = 0;
                ic->xyz1.y = 0;
                ic->xyz1.z = 0;
            }
        } else {
            u64 rgba = ((u64)alpha << 24) | 0x100808080ULL;
            MknjIcon *ic;
            MknjXyz *second;
            int y1;

            p0.i[0] = iv[0];
            p1.i[0] = iv[0] + info->icon0 * 4;
            p0.i[1] = iv[1];
            p2.i[0] = iv[0] + info->icon1 * 4;
            y1 = iv[1] + 96 / gResV_div;
            ic = &pkt->icon[0];
            ic->xyz0.x = p0.h[0] - 64;
            ic->xyz0.y = p0.h[2];
            second = &ic->xyz1;
            p1.i[1] = y1;
            p2.i[1] = y1;
            ic->xyz0.z = iv[2];
            second->x = p0.h[0];
            second->z = iv[2];
            second->y = p1.h[2];
            ic->rgbaq = rgba;
            ic = &pkt->icon[1];
            second = &ic->xyz1;
            second->x = p2.h[0] + 64;
            second->y = p2.h[2];
            ic->xyz0.x = p2.h[0];
            ic->xyz0.z = iv[2];
            ic->rgbaq = rgba;
            ic->xyz0.y = p0.h[2];
            second->z = iv[2];
            ic = &pkt->icon[2];
            second = &ic->xyz1;
            ic->xyz0.x = p0.h[0];
            ic->xyz0.y = p0.h[2];
            ic->xyz0.z = iv[2];
            second->x = p2.h[0];
            ic->rgbaq = rgba;
            second->z = iv[2];
            second->y = p2.h[2];
            ic = &pkt->icon[3];
            second = &ic->xyz1;
            ic->xyz0.x = p0.h[0];
            ic->xyz0.z = iv[2];
            ic->xyz0.y = p0.h[2];
            second->x = p1.h[0];
            second->z = iv[2];
            second->y = p1.h[2];
            ic->tex0 = tex0[info->color];
            ic->rgbaq = rgba;
        }
        sceVif1PkRef(&gVif1Packet[MKNJ_DBUF], (u_long128 *)pkt,
                     sizeof(*pkt) / sizeof(u_long128), 0, 0, 0);
    }
}
