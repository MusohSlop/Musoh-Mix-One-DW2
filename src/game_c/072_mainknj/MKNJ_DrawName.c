#include "frame_parity.h"
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* mainknj.c: MKNJ_DrawName. */
#include "ee_macros.h"
#include "region.h"
#if DW2_PAL /* 50 Hz: 3 s name fade */
#define MKNJ_FADE_T 150
#else
#define MKNJ_FADE_T 180
#endif
#include "009_gsfunc.h"
#include "069_setprim.h"
#include "072_mainknj.h"
#include "230_libvifpk.h"
#include "247_libvu0.h"

typedef union MknjRect {
    int i[12];
    u16 h[24];
} MknjRect;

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

#if DW2_REGION >= DW2_REGION_US
/* US: the name is drawn per letter, up to 15 16x28 cells from the ASCII atlas (GSPRM_InitGourTexPacket_EXT),
   each letter its own TEX0/PRIM and four vertices (112 bytes); 2672 bytes per plate. */
typedef struct MknjLetter {
    u64 tex0;
    u64 prim;
    GsprmGourTexVtx v[4];       /* 0x10 */
} MknjLetter;

typedef struct MknjNameText {
    GsprmEnv env;
    MknjLetter letter[MKNJ_NAME_CELLS]; /* 0x90 */
} MknjNameText;

typedef struct MknjNamePacket {
    u64 tag[2];
    MknjNameText name;          /* 0x10 */
    MknjIcon icon[4];           /* 0x730 */
} MknjNamePacket;
#else
typedef struct MknjNamePacket {
    u64 tag[2];
    GsprmGourTexPacket name;    /* 0x10 */
    MknjIcon icon[4];           /* 0x110 */
} MknjNamePacket;
#endif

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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct MknjChar { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    u8 pad0[8];
    MknjCharInfo *info;         /* 0x08 */
    GsCoord *coordinates;       /* 0x0c */
    u8 pad10[0]; void *dw2_p10[4]; u8 dw2_pad10_20[6];
    signed char active;         /* 0x26 */
    u8 pad27[5];
    short timer;                /* 0x2c */
    u8 pad2e[2]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad2e_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad2e_3b0[3760]; void *dw2_p1260[2]; u8 dw2_pad2e_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad2e_1270[3760]; void *dw2_p2120[2]; u8 dw2_pad2e_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad2e_2130[24]; void *dw2_p2148; u8 dw2_pad2e_214c[28]; void *dw2_p2168; u8 dw2_pad2e_216c[28]; void *dw2_p2188; u8 dw2_pad2e_218c[28]; void *dw2_p21a8; u8 dw2_pad2e_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); u8 dw2_pad2e_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); u8 dw2_pad2e_21c4[28];
} MknjChar;
#else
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
#endif

typedef struct MknjFog {
    u8 prefix[16];
    float base, scale;
} MknjFog;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
extern struct { u8 pad[0x3e30]; int dw2_player_off; } maindata;     /* the player's unit: DW2_MAIN_UNIT */
#else
extern struct { u8 pad[0x3e30]; MknjCharInfo *player; } maindata;
#endif
extern MknjChar *gDData;
extern u64 sprt_tex0;
extern int MKNJ_NameDisp;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: a plate for each of DISP_UNITS slots: the game's 28 (MKNJ_InitName), or the pool's for a battle with more
   (EVERY UNIT DRAWN, disp_slots.h), copies of the game's made when the battle's slots are */
#include "disp_slots.h"
extern MknjNamePacket MKNJ_NamePkt[2][28];
typedef char dw2_mknj_plate_check[sizeof(MknjNamePacket) == MKNJ_PLATE_SIZE ? 1 : -1];
#define MKNJ_SLOTS DISP_UNITS
#define MKNJ_PKT(f, i) (dw2_mknj_plates ? (MknjNamePacket *)dw2_mknj_plates + (f) * DISP_UNITS + (i) : &MKNJ_NamePkt[f][i])
void *malloc(__SIZE_TYPE__ n);
void dw2_mknj_plates_open(void)
{
    MknjNamePacket *p = malloc(sizeof *p * 2 * DISP_UNITS);
    int f, i;
    for (f = 0; f < 2; f++)
        for (i = 0; i < DISP_UNITS; i++)
            p[f * DISP_UNITS + i] = MKNJ_NamePkt[f][i % 28];
    dw2_mknj_plates = p;
}
#else
extern MknjNamePacket MKNJ_NamePkt[2][28];
#define MKNJ_SLOTS 28
#define MKNJ_PKT(f, i) (&MKNJ_NamePkt[f][i])
#endif
extern sceVu0FVECTOR MKNJ_NamePoint;
extern sceVu0FMATRIX GsWSMATRIX;
extern sceVu0FVECTOR GSPRM_ClipMinv, GSPRM_ClipMaxv;
extern MknjFog Fog_inf;
extern sceVif1Packet gVif1Packet[2];

extern void GetViewRot(float *);
#if DW2_REGION >= DW2_REGION_US
extern unsigned char *chara_name[256];
extern char mojimember[3][48];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern unsigned char ToUpper(unsigned char);   /* as defined */
#else
extern int ToUpper(int);
#endif
#endif

#define MKNJ_DBUF (DW2_FRAME_PARITY)
#define H(n) r.h[(n) * 2]

static __inline__ void ProjectName(int *iv, float (*screen)[4])
{
    sceVu0FVECTOR v;
    float q;
        {
            sceVu0ApplyMatrix(v, screen, MKNJ_NamePoint);
            q = 1.0f / v[3];
            sceVu0ScaleVector(v, v, q);
            v[3] = Fog_inf.base + Fog_inf.scale * q;
            if (v[3] > 255.0f)
                v[3] = 255.0f;
            else if (v[3] < 0.0f)
                v[3] = 0.0f;
        }
        v[2] *= 0.0625f;
        v[3] *= 0.0625f;
        sceVu0FTOI4Vector(iv, v);
}

#if DW2_REGION >= DW2_REGION_US
static __inline__ unsigned int MojiIndex(int ch)
{
    char c = ToUpper(ch);
    unsigned int j;

    for (j = 0; j < 48; j++)
        if (c == mojimember[2][j])
            break;
    if (j >= 48)
        j = 47;
    return j;
}

/* The original forms each letter address as (k * 112 + nt) + 144: the product first, then nt, then the offset of
   letter[] (integer arithmetic gives that order; &nt->letter[k] adds nt + 144 first). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#define LETTER(nt, k) ((MknjLetter *)((k) * 112 + (__INTPTR_TYPE__)(nt) + 144))   /* pointer-sized (64-bit) */
#else
#define LETTER(nt, k) ((MknjLetter *)((k) * 112 + (int)(nt) + 144))
#endif

void MKNJ_DrawName(void)
{
    sceVu0FVECTOR rot;
    sceVu0FVECTOR pos;
    sceVu0IVECTOR iv;
    MknjRect r;
    sceVu0FMATRIX rotm;
    sceVu0FMATRIX local;
    sceVu0FMATRIX screen;
    u64 tex0[2];
    MknjTex *tex;
    int player;
    float (*lm)[4];
    int i, m1;

    if (gGameMode & 0x802)
        return;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    player = DW2_MAIN_UNIT(MknjCharInfo, maindata.dw2_player_off)->kind;
#else
    player = maindata.player->kind;
#endif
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
    for (i = 0; i < MKNJ_SLOTS; i++) {
        int dbuf = MKNJ_DBUF;
        MknjChar *cd = &gDData[i];
        MknjNamePacket *pkt = MKNJ_PKT(dbuf, i);
        MknjCharInfo *info;
        GsCoord *coordinates;
        GsCoord *nameCoord;
        float (*world)[4];
        float *trans;
        unsigned char *s;
        MknjNameText *nt;
        int alpha, t, k;

        m1 = -1;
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
        ProjectName(iv, screen);
        s = chara_name[info->kind % 256];
        alpha = (iv[3] + 1) / 2;
        nt = &pkt->name;
        for (k = 0; k < MKNJ_NAME_CELLS; k++, s++) {
            if (k >= tex->width) {
                MknjLetter *l = LETTER(nt, k);

                l->v[0].xyz.x = 0;
                l->v[0].xyz.y = 0;
                l->v[0].xyz.z = 0;
                l->v[1].xyz.x = 0;
                l->v[1].xyz.y = 0;
                l->v[1].xyz.z = 0;
                l->v[2].xyz.x = 0;
                l->v[2].xyz.y = 0;
                l->v[2].xyz.z = 0;
                l->v[3].xyz.x = 0;
                l->v[3].xyz.y = 0;
                l->v[3].xyz.z = 0;
            } else if (info->kind >= 200
                || (!MKNJ_NameDisp && (info->kind == 127 || (t = cd->timer) > MKNJ_FADE_T))) {
                MknjLetter *l = LETTER(nt, k);

                l->v[0].xyz.x = 0;
                l->v[0].xyz.y = 0;
                l->v[0].xyz.z = 0;
                l->v[1].xyz.x = 0;
                l->v[1].xyz.y = 0;
                l->v[1].xyz.z = 0;
                l->v[2].xyz.x = 0;
                l->v[2].xyz.y = 0;
                l->v[2].xyz.z = 0;
                l->v[3].xyz.x = 0;
                l->v[3].xyz.y = 0;
                l->v[3].xyz.z = 0;
            } else {
                int *c;
                unsigned int j;
                u64 a;
                MknjLetter *l, *m;

                if (!MKNJ_NameDisp && t > MKNJ_FADE_T - 32) {
                    /* FAKEMATCH: alpha = (180 - t) * alpha / 32 with the sign test against a loop-wide -1 (m1),
                       which the original keeps as a spilled loop constant (as in the Japanese body). */
                    int mm = (MKNJ_FADE_T - t) * alpha, n = mm + 31;

                    if (m1 < mm)
                        n = mm;
                    alpha = n >> 5;
                }
                r.i[0] = iv[0] + k * 256;
                r.i[5] = iv[1];
                r.i[4] = r.i[0] + 256;
                r.i[1] = iv[1] - 448 / gResV_div;
                l = LETTER(nt, k);
                l->v[0].xyz.x = H(0);
                l->v[0].xyz.y = H(1);
                l->v[0].xyz.z = iv[2];
                l->v[1].xyz.x = H(4);
                l->v[1].xyz.y = H(1);
                l->v[1].xyz.z = iv[2];
                l->v[2].xyz.x = H(0);
                l->v[2].xyz.y = H(5);
                l->v[2].xyz.z = iv[2];
                l->v[3].xyz.x = H(4);
                l->v[3].xyz.y = H(5);
                l->v[3].xyz.z = iv[2];
                j = MojiIndex(*s);
                m = LETTER(nt, k);
                a = (u64)alpha << 24;
                r.i[0] = j % 8 * 32 + 1;
                r.i[1] = j / 8 * 32 + 1;
                r.i[4] = j % 8 * 32 + 31;
                r.i[5] = j / 8 * 32 + 31;
                m->v[0].uv.u = H(0) << 4;
                m->v[0].uv.v = H(1) << 4;
                m->v[1].uv.u = H(4) << 4;
                m->v[1].uv.v = H(1) << 4;
                m->v[2].uv.u = H(0) << 4;
                m->v[2].uv.v = H(5) << 4;
                m->v[3].uv.u = H(4) << 4;
                m->v[3].uv.v = H(5) << 4;
                m->v[0].rgbaq = (m->v[0].rgbaq & 0xffffffff00ffffffULL) | a;
                m->v[1].rgbaq = (m->v[1].rgbaq & 0xffffffff00ffffffULL) | a;
                c = (int *)&MKNJ_NameColor[info->color].rgba[8];
                m->v[2].rgbaq = GSPRM_RGBAQ(c[0], c[1], c[2], alpha, 1);
                c = (int *)&MKNJ_NameColor[info->color].rgba[12];
                m->v[3].rgbaq = GSPRM_RGBAQ(c[0], c[1], c[2], alpha, 1);
            }
        }
        /* SHOW ALLIED TROOP HEALTH BARS (0x2c50d4): the bars are drawn for everyone, whatever Name/Life says */
        if (MOD_PICK(ALLY_HEALTHBARS, !MKNJ_NameDisp || (info->kind >= 200 && !info->color), 0)) {
            int j;

            for (j = 0; j < 4; j++) {
                MknjIcon *ic = &pkt->icon[j];
                ic->xyz0.x = 0;
                ic->xyz0.y = 0;
                ic->xyz0.z = 0;
                ic->xyz1.x = 0;
                ic->xyz1.y = 0;
                ic->xyz1.z = 0;
            }
        } else {
            u64 rgba;
            u64 tx;
            int n, never;
            MknjIcon *ic;

            r.i[0] = iv[0];
            rgba = GSPRM_RGBAQ(0x80, 0x80, 0x80, alpha, 1);
            /* FAKEMATCH: the added index is always 0; as in the Japanese body, combine's (use never) takes one sched2
               slot, and here it also gives the original's 576-byte frame (its unused 16-byte slot at sp+336). */
            never = alpha & 1;
            ic = &pkt->icon[(never << 1) & 1];
            r.i[4] = iv[0] + info->icon0 * 4;
            r.i[8] = iv[0] + info->icon1 * 4;
            r.i[1] = iv[1];
            n = 96 / gResV_div;
            ic->xyz0.x = H(0) - 64;
            ic->xyz0.y = H(1);
            r.i[9] = r.i[5] = iv[1] + n;
            ic->xyz0.z = iv[2];
            ic->xyz1.x = H(0);
            ic->xyz1.y = H(5);
            ic->xyz1.z = iv[2];
            ic->rgbaq = rgba;
            ic = &pkt->icon[1];
            ic->xyz0.x = H(8);
            ic->xyz0.y = H(1);
            ic->xyz0.z = iv[2];
            ic->xyz1.x = H(8) + 64;
            ic->xyz1.y = H(9);
            ic->xyz1.z = iv[2];
            ic->rgbaq = rgba;
            ic = &pkt->icon[2];
            ic->xyz0.x = H(0);
            ic->xyz0.y = H(1);
            ic->xyz0.z = iv[2];
            ic->xyz1.x = H(8);
            ic->xyz1.y = H(9);
            ic->xyz1.z = iv[2];
            ic->rgbaq = rgba;
            ic = &pkt->icon[3];
            ic->xyz0.x = H(0);
            ic->xyz0.y = H(1);
            ic->xyz0.z = iv[2];
            ic->xyz1.x = H(4);
            ic->xyz1.y = H(5);
            ic->xyz1.z = iv[2];
            tx = tex0[info->color]; ic->tex0 = tx;
            ic->rgbaq = rgba;
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (MOD_ON(HEALTHBARS)) {
            /* CUSTOM HEALTH BARS (0x2c5134, 0x2c518c, 0x2c51c8): the cheat leaves the frame's three pieces
               unwritten or of no width; only the bar of the life itself is drawn */
            int k;

            for (k = 0; k < 3; k++) {
                MknjIcon *e = &pkt->icon[k];
                e->xyz0.x = 0;
                e->xyz0.y = 0;
                e->xyz0.z = 0;
                e->xyz1.x = 0;
                e->xyz1.y = 0;
                e->xyz1.z = 0;
            }
        }
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        {   /* the plate as the renderer's draws: the name (US: a strip of letters), then the four icons */
            int k;
            d2_open(pkt, sizeof(*pkt) / sizeof(u_long128));
        #if DW2_REGION >= DW2_REGION_US
            d2s_gourtex_strip(&pkt->name, MKNJ_NAME_CELLS);
        #else
            d2s_gourtex(&pkt->name);
        #endif
            for (k = 0; k < 4; k++)
                d2s_sprite(&pkt->icon[k]);
            d2_close(&gVif1Packet[MKNJ_DBUF]);
        }
#else
        sceVif1PkRef(&gVif1Packet[MKNJ_DBUF], (u_long128 *)pkt,
                     sizeof(*pkt) / sizeof(u_long128), 0, 0, 0);
#endif
    }
}
#else
void MKNJ_DrawName(void)
{
    sceVu0FVECTOR rot;
    sceVu0FVECTOR pos;
    sceVu0IVECTOR iv;
    MknjRect r;
    sceVu0FMATRIX rotm;
    sceVu0FMATRIX local;
    sceVu0FMATRIX screen;
    u64 tex0[2];
    int player;
    float (*lm)[4];
    int i, m1;

    if (gGameMode & 0x802)
        return;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    player = DW2_MAIN_UNIT(MknjCharInfo, maindata.dw2_player_off)->kind;
#else
    player = maindata.player->kind;
#endif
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
    m1 = -1;
    {
        u64 base = sprt_tex0 & 0xfff8001fffffffffULL;

        tex0[0] = base | ((gulClutData[516] >> 6) << 37);
        tex0[1] = base | ((gulClutData[520] >> 6) << 37);
    }
    for (i = 0; i < MKNJ_SLOTS; i++) {
        int dbuf = MKNJ_DBUF;
        MknjChar *cd = &gDData[i];
        MknjNamePacket *pkt = MKNJ_PKT(dbuf, i);
        MknjCharInfo *info;
        MknjTex *tex;
        GsCoord *coordinates;
        GsCoord *nameCoord;
        float (*world)[4];
        float *trans;
        GsprmGourTexPacket *ns;
        unsigned int kind;
        int alpha, t, never;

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
        ProjectName(iv, screen);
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
                {
                /* FAKEMATCH: alpha = (180 - t) * alpha / 32 with the sign test against a loop-wide -1 (m1), which the
                   original keeps as a spilled loop constant. */
                int m = (180 - t) * alpha, n = m + 31;

                if (m1 < m)
                    n = m;
                alpha = n >> 5;
            }
            {
                int *c;
                u64 a = (u64)alpha << 24;

                r.i[0] = iv[0];
                r.i[5] = iv[1];
                r.i[4] = iv[0] + (tex->width * 24 << 4);
                r.i[1] = iv[1] - 384 / gResV_div;
                ns->v[0].xyz.x = H(0);
                ns->v[0].xyz.y = H(1);
                ns->v[0].xyz.z = iv[2];
                ns->v[1].xyz.x = H(4);
                ns->v[1].xyz.y = H(1);
                ns->v[1].xyz.z = iv[2];
                ns->v[2].xyz.x = H(0);
                ns->v[2].xyz.y = H(5);
                ns->v[2].xyz.z = iv[2];
                ns->v[3].xyz.x = H(4);
                ns->v[3].xyz.y = H(5);
                ns->v[3].xyz.z = iv[2];
                r.i[0] = tex->code % 42 * 24;
                r.i[1] = tex->code / 42 * 24;
                r.i[4] = r.i[0] + tex->width * 24;
                r.i[5] = r.i[1] + 24;
                ns->v[0].uv.u = H(0) << 4;
                ns->v[2].uv.u = H(0) << 4;
                ns->v[1].rgbaq = (ns->v[1].rgbaq & 0xffffffff00ffffffULL) | a;
                ns->v[0].rgbaq = (ns->v[0].rgbaq & 0xffffffff00ffffffULL) | a;
                ns->v[0].uv.v = H(1) << 4;
                ns->v[1].uv.u = H(4) << 4;
                ns->env.clamp.data = GSPRM_CLAMP(2, 2, r.i[0], r.i[4] - 1, r.i[1], r.i[1] + 23);
                ns->v[2].uv.v = H(5) << 4;
                ns->v[1].uv.v = H(1) << 4;
                ns->v[3].uv.u = H(4) << 4;
                ns->v[3].uv.v = H(5) << 4;
                c = (int *)&MKNJ_NameColor[info->color].rgba[8];
                ns->v[2].rgbaq = GSPRM_RGBAQ(c[0], c[1], c[2], alpha, 1);
                c = (int *)&MKNJ_NameColor[info->color].rgba[12];
                ns->v[3].rgbaq = GSPRM_RGBAQ(c[0], c[1], c[2], alpha, 1);
            }
        }
        /* SHOW ALLIED TROOP HEALTH BARS (0x2c50d4): the bars are drawn for everyone, whatever Name/Life says */
        if (MOD_PICK(ALLY_HEALTHBARS, !MKNJ_NameDisp || (info->kind >= 200 && !info->color), 0)) {
            int j;

            for (j = 0; j < 4; j++) {
                MknjIcon *ic = &pkt->icon[j];
                ic->xyz0.x = 0;
                ic->xyz0.y = 0;
                ic->xyz0.z = 0;
                ic->xyz1.x = 0;
                ic->xyz1.y = 0;
                ic->xyz1.z = 0;
            }
        } else {
            u64 rgba;
            u64 tx;
            int n;
            MknjIcon *ic;

            r.i[0] = iv[0];
            rgba = GSPRM_RGBAQ(0x80, 0x80, 0x80, alpha, 1);
            /* FAKEMATCH: the added index is always 0; combine's (use never) takes one sched2 slot as in the original. */
            never = alpha & 1;
            ic = &pkt->icon[(never << 1) & 1];
            r.i[4] = iv[0] + info->icon0 * 4;
            r.i[8] = iv[0] + info->icon1 * 4;
            r.i[1] = iv[1];
            n = 96 / gResV_div;
            ic->xyz0.x = H(0) - 64;
            ic->xyz0.y = H(1);
            r.i[9] = r.i[5] = iv[1] + n;
            ic->xyz0.z = iv[2];
            ic->xyz1.x = H(0);
            ic->xyz1.y = H(5);
            ic->xyz1.z = iv[2];
            ic->rgbaq = rgba;
            ic = &pkt->icon[1];
            ic->xyz0.x = H(8);
            ic->xyz0.y = H(1);
            ic->xyz0.z = iv[2];
            ic->xyz1.x = H(8) + 64;
            ic->xyz1.y = H(9);
            ic->xyz1.z = iv[2];
            ic->rgbaq = rgba;
            ic = &pkt->icon[2];
            ic->xyz0.x = H(0);
            ic->xyz0.y = H(1);
            ic->xyz0.z = iv[2];
            ic->xyz1.x = H(8);
            ic->xyz1.y = H(9);
            ic->xyz1.z = iv[2];
            ic->rgbaq = rgba;
            ic = &pkt->icon[3];
            ic->xyz0.x = H(0);
            ic->xyz0.y = H(1);
            ic->xyz0.z = iv[2];
            ic->xyz1.x = H(4);
            ic->xyz1.y = H(5);
            ic->xyz1.z = iv[2];
            tx = tex0[info->color]; ic->tex0 = tx;
            ic->rgbaq = rgba;
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (MOD_ON(HEALTHBARS)) {
            /* CUSTOM HEALTH BARS (0x2c5134, 0x2c518c, 0x2c51c8): the cheat leaves the frame's three pieces
               unwritten or of no width; only the bar of the life itself is drawn */
            int k;

            for (k = 0; k < 3; k++) {
                MknjIcon *e = &pkt->icon[k];
                e->xyz0.x = 0;
                e->xyz0.y = 0;
                e->xyz0.z = 0;
                e->xyz1.x = 0;
                e->xyz1.y = 0;
                e->xyz1.z = 0;
            }
        }
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        {   /* the plate as the renderer's draws: the name (US: a strip of letters), then the four icons */
            int k;
            d2_open(pkt, sizeof(*pkt) / sizeof(u_long128));
        #if DW2_REGION >= DW2_REGION_US
            d2s_gourtex_strip(&pkt->name, MKNJ_NAME_CELLS);
        #else
            d2s_gourtex(&pkt->name);
        #endif
            for (k = 0; k < 4; k++)
                d2s_sprite(&pkt->icon[k]);
            d2_close(&gVif1Packet[MKNJ_DBUF]);
        }
#else
        sceVif1PkRef(&gVif1Packet[MKNJ_DBUF], (u_long128 *)pkt,
                     sizeof(*pkt) / sizeof(u_long128), 0, 0, 0);
#endif
    }
}
#endif
