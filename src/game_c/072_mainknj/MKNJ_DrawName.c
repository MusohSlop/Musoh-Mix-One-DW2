/* mainknj.c: MKNJ_DrawName. Rewritten from the asm (wave 6, big3d); replaces the m2c draft. */
#include "ee_macros.h"
#include "072_mainknj.h"

typedef union MknjIVec {
    int i[4];
    u16 h[8];
} MknjIVec;

/* GIF packed vertex: RGBAQ, UV, XYZ2 (24 bytes). */
typedef struct MknjVtx {
    u64 rgbaq;
    u16 u, v;
    u32 pad_uv;
    u16 x, y;
    u32 z;
} MknjVtx;

typedef struct MknjXyz {
    u16 x, y;
    u32 z;
} MknjXyz;

/* Name plate: CLAMP_1 + a gouraud strip of 4 vertices (256 bytes). */
typedef struct MknjNameSpr {
    u64 head[4];
    u64 clamp;                  /* 0x20 */
    u64 regs[15];
    MknjVtx v[4];               /* 0xa0 */
} MknjNameSpr;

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
    MknjNameSpr name;           /* 0x10 */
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

typedef struct MknjModel {
    u8 pad0[1584];
    u8 sub[128];                /* 0x630 */
    float (*world[2])[4];       /* 0x6b0 */
} MknjModel;

typedef struct MknjChar {
    u8 pad0[8];
    MknjCharInfo *info;         /* 0x08 */
    MknjModel *model;           /* 0x0c */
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

extern int gGameMode;
extern struct { u8 pad[0x3e30]; MknjCharInfo *player; } maindata;
extern MknjChar *gDData;
extern u64 sprt_tex0;
extern int MKNJ_NameDisp;
extern volatile int gResV_div;
extern MknjNamePacket MKNJ_NamePkt[2][28];
extern float MKNJ_NamePoint[4];
extern float GsWSMATRIX[4][4];
extern float GSPRM_ClipMinv[4], GSPRM_ClipMaxv[4];
extern MknjFog Fog_inf;
extern u8 gVif1Packet[2][32];

extern void GetViewRot(float *);
extern void sceVu0TransMatrix(float (*)[4], float (*)[4], float *);
extern void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);
extern int sceVu0ClipAll(float *, float *, float (*)[4], float *, int);
extern void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern void sceVu0ScaleVector(float *, float *, float);
extern void sceVu0FTOI4Vector(int *, float *);
extern void sceVif1PkRef(void *, void *, int, int, int, int);

#define MKNJ_DBUF (*(int *)0x70003ffc)

void MKNJ_DrawName(void)
{
    float rot[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    MknjIVec iv, p0, p1, p2;
    float rotm[4][4] __attribute__((aligned(16)));
    float local[4][4] __attribute__((aligned(16)));
    float screen[4][4] __attribute__((aligned(16)));
    u64 tex0[2];
    float v[4] __attribute__((aligned(16)));
    int player;
    float (*lm)[4];
    int i;

    if (gGameMode & 0x802)
        return;
    player = maindata.player->kind;
    GetViewRot(pos);
    {
        float rx = pos[0], ry = pos[1];

        rot[0] = rx;
        rot[3] = 1.0f;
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
        MknjModel *model;
        float (*world)[4];
        float *trans;
        float q;
        MknjNameSpr *ns;
        int kind, alpha;

        if (!cd->active)
            continue;
        info = cd->info;
        if (info->kind == player && !info->color)
            continue;
        tex = &MKNJ_Tex[info->kind];
        model = cd->model;
        if (!model || !model->sub)
            continue;
        world = model->world[dbuf];
        if (!world)
            continue;
        trans = world[3];
        if (!trans)
            continue;
        pos[0] = trans[0];
        pos[1] = trans[1] - 40.0f;
        pos[3] = 1.0f;
        pos[2] = trans[2];
        sceVu0TransMatrix(lm, rotm, pos);
        sceVu0MulMatrix(screen, GsWSMATRIX, lm);
        if (sceVu0ClipAll(GSPRM_ClipMinv, GSPRM_ClipMaxv, GsWSMATRIX, pos, 1))
            continue;
        sceVu0ApplyMatrix(v, screen, MKNJ_NamePoint);
        q = ee_div_s(1.0f, v[3]);
        sceVu0ScaleVector(v, v, q);
        v[3] = Fog_inf.base + Fog_inf.scale * q;
        if (v[3] > 255.0f)
            v[3] = 255.0f;
        else if (v[3] < 0.0f)
            v[3] = 0.0f;
        v[3] *= 0.0625f;
        v[2] *= 0.0625f;
        sceVu0FTOI4Vector(iv.i, v);
        ns = &pkt->name;
        kind = info->kind;
        alpha = (iv.i[3] + 1) / 2;
        if (kind < 200) {
            if (!MKNJ_NameDisp) {
                int t;

                if (kind == 127)
                    goto hide;
                t = cd->timer;
                if (t > 180)
                    goto hide;
                if (t > 148)
                    alpha = (180 - t) * alpha / 32;
            }
            {
                u64 mask = 0xffffffff00ffffffULL;
                u64 a;
                int u0, v0, u1;
                MknjColor *c;

                p0.i[0] = iv.i[0];
                a = (u64)alpha << 24;
                p1.i[1] = iv.i[1];
                p1.i[0] = iv.i[0] + tex->width * 24 * 16;
                ns->v[2].x = p0.h[0];
                ns->v[3].y = p1.h[2];
                ns->v[3].z = iv.i[2];
                ns->v[0].x = p0.h[0];
                ns->v[0].z = iv.i[2];
                ns->v[1].z = iv.i[2];
                ns->v[2].y = p1.h[2];
                ns->v[2].z = iv.i[2];
                ns->v[3].x = p1.h[0];
                ns->v[1].x = p1.h[0];
                p0.i[1] = iv.i[1] - 384 / gResV_div;
                ns->v[1].y = p0.h[2];
                ns->v[0].y = p0.h[2];
                u0 = tex->code % 42 * 24;
                v0 = tex->code / 42 * 24;
                p0.i[0] = u0;
                u1 = tex->width * 24 + u0;
                p1.i[0] = u1;
                ns->v[1].rgbaq = (ns->v[1].rgbaq & mask) | a;
                ns->v[2].u = p0.h[0] << 4;
                ns->v[3].u = p1.h[0] << 4;
                ns->v[1].u = p1.h[0] << 4;
                ns->v[0].rgbaq = (ns->v[0].rgbaq & mask) | a;
                ns->v[0].u = p0.h[0] << 4;
                p0.i[1] = v0;
                p1.i[1] = v0 + 24;
                ns->v[1].v = p0.h[2] << 4;
                ns->v[3].v = p1.h[2] << 4;
                ns->v[0].v = p0.h[2] << 4;
                ns->v[2].v = p1.h[2] << 4;
                ns->clamp = ((u64)u0 << 4) | ((u64)(v0 + 23) << 34) | (((u64)(u1 - 1) << 14) | 10)
                    | ((u64)p0.i[1] << 24);
                c = &MKNJ_NameColor[info->color];
                ns->v[2].rgbaq = (u64)c->rgba[8] | ((u64)1 << 32) | (((u64)c->rgba[10] << 16) | ((u64)c->rgba[9] << 8)) | a;
                c = &MKNJ_NameColor[info->color];
                ns->v[3].rgbaq = (u64)c->rgba[12] | ((u64)1 << 32) | (((u64)c->rgba[14] << 16) | ((u64)c->rgba[13] << 8)) | a;
            }
        } else {
        hide:
            ns->v[3].z = 0;
            ns->v[0].z = 0;
            ns->v[1].z = 0;
            ns->v[2].z = 0;
            ns->v[0].x = 0;
            ns->v[0].y = 0;
            ns->v[1].x = 0;
            ns->v[1].y = 0;
            ns->v[2].x = 0;
            ns->v[2].y = 0;
            ns->v[3].x = 0;
            ns->v[3].y = 0;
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
            int y1;

            p0.i[0] = iv.i[0];
            p1.i[0] = iv.i[0] + info->icon0 * 4;
            p0.i[1] = iv.i[1];
            p2.i[0] = iv.i[0] + info->icon1 * 4;
            ic = &pkt->icon[0];
            ic->xyz0.x = p0.h[0] - 64;
            ic->xyz0.y = p0.h[2];
            y1 = iv.i[1] + 96 / gResV_div;
            p2.i[1] = y1;
            p1.i[1] = y1;
            ic->xyz0.z = iv.i[2];
            ic->xyz1.x = p0.h[0];
            ic->xyz1.z = iv.i[2];
            ic->xyz1.y = p1.h[2];
            ic->rgbaq = rgba;
            ic = &pkt->icon[1];
            ic->xyz0.x = p2.h[0];
            ic->xyz0.z = iv.i[2];
            ic->xyz0.y = p0.h[2];
            ic->xyz1.x = p2.h[0] + 64;
            ic->xyz1.z = iv.i[2];
            ic->xyz1.y = p2.h[2];
            ic->rgbaq = rgba;
            ic = &pkt->icon[2];
            ic->xyz0.x = p0.h[0];
            ic->xyz0.y = p0.h[2];
            ic->xyz0.z = iv.i[2];
            ic->xyz1.x = p2.h[0];
            ic->rgbaq = rgba;
            ic->xyz1.z = iv.i[2];
            ic->xyz1.y = p2.h[2];
            ic = &pkt->icon[3];
            ic->xyz0.x = p0.h[0];
            ic->xyz0.z = iv.i[2];
            ic->xyz0.y = p0.h[2];
            ic->xyz1.x = p1.h[0];
            ic->xyz1.z = iv.i[2];
            ic->xyz1.y = p1.h[2];
            ic->rgbaq = rgba;
            ic->tex0 = tex0[info->color];
        }
        sceVif1PkRef(gVif1Packet[MKNJ_DBUF], pkt, 69, 0, 0, 0);
    }
}
