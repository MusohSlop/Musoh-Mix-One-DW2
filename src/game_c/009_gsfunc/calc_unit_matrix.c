/* calc_unit_matrix: per-frame unit motion, coordinate matrices, wall collision and ground height.
   wave6/big5d first draft (hand-written from the disassembly). */
#include "ee_macros.h"

#define CU_FRAME (*(int *)0x70003ffc)
#define CU_PI 3.1415927f
#define CU_2PI 6.2831855f

#define CU_MIN(a,b) ((a)<(b)?(a):(b))
#define CU_MAX(a,b) ((a)>(b)?(a):(b))

#define CU_STEP() { \
    float dx_, dz_, dist, fr_; \
    ee_vsub_xyzw(from, m->pos, m->prev); \
    dx_ = from[0]; \
    dz_ = from[2]; \
    dist = ee_vu0_sqrt(dx_ * dx_ + dz_ * dz_); \
    if (dist < 1.0f) m->dir = m->coord.angles[0]; \
    else m->dir = ee_vu0_atan2(dx_, dz_); \
    m->velocity = CU_MAX(CU_MIN(dist,12.0f),4.0f); \
    if (dist == 0.0f) dist = 1.0f; \
    fr_ = m->frame; \
    m->coord.trans[0] += from[0] * 20.0f / dist; \
    m->coord.trans[2] += from[2] * 20.0f / dist; \
    set_next_motion(13, m, fr_); \
}
typedef struct CuCoord {
    float angles[4];            /* 0x00 */
    float trans[4];             /* 0x10 */
    char pad20[32];
    float matrix[4][4];         /* 0x40 */
    float (*workm[2])[4];       /* 0x80 */
    struct CuCoord *parent;     /* 0x88 */
    unsigned char dirty;        /* 0x8c */
    char tail[3];
} CuCoord;

typedef struct CuMotion {
    float frame;                /* 0x000 */
    char pad4[8];
    float dir;                  /* 0x00c */
    float velocity;             /* 0x010 */
    float height;               /* 0x014 */
    char pad18[12];
    int *flags;                 /* 0x024 */
    char pad28[16];
    struct CuMotion *horse;     /* 0x038 */
    short kind;                 /* 0x03c */
    char pad3e[2];
    CuCoord coord;              /* 0x040 */
    char padd0[0x150 - 0xd0];
    float pos[4];               /* 0x150 */
    float prev[4];              /* 0x160 */
    float move[4];              /* 0x170 */
    float top, oldtop;          /* 0x180 */
    float ground;               /* 0x188 */
    char pad18c[0x1ac - 0x18c];
    float hwork[13];            /* 0x1ac */
    float direction[2];         /* 0x1e0 */
} CuMotion;

typedef struct CuInfo {
    char pad0[0x17];
    unsigned char type;         /* 0x17 */
    char pad18[14];
    unsigned char charid;       /* 0x26 */
    char pad27[0x1f0 - 0x27];
    struct CuInfo *rider;       /* 0x1f0 */
} CuInfo;

typedef struct CuUnit {
    unsigned long long hitmask;
    CuInfo *info;               /* 0x08 */
    CuCoord *coords;            /* 0x0c */
    char pad10[8];
    CuMotion *motion;           /* 0x18 */
    char pad1c[4];
    short count;                /* 0x20 */
    char pad22[4];
    signed char active;         /* 0x26 */
    char pad27[5];
    short mode;                 /* 0x2c */
    char pad2e[0x21d8 - 0x2e];
    int mounted;                /* 0x21d8 */
    int cell;                   /* 0x21dc */
} CuUnit;

typedef struct CuChara { char pad0[232]; float height; char pad[304 - 236]; } CuChara;

extern CuUnit *gDData;
extern int gGameMode;
extern unsigned char field_wall_data[33][33];
extern CuChara gCharaParam[];
extern int fptosi(float);
extern void run_motion(CuMotion *, CuUnit *), get_lw(CuCoord *), check_chara_coregion(void), calc_lwm(CuUnit *);
extern int CollisionDetectLine(float *, float *, float *, float *, int), get_stage_cell_flag(float *);
extern float get_height2(float *, float *, float *, int);
extern void EINF_SetBan(float *, int), set_motion(float, int, CuMotion *), set_next_motion(int, CuMotion *, float);

void calc_unit_matrix(void)
{
    float hit[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    float from[4] __attribute__((aligned(16)));
    float to[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    CuUnit *d;
    CuMotion *m;
    CuCoord *c;
    float (*a)[4], (*b)[4];
    float h;
    int i, mode, flag, no;
    unsigned int j;

    {
            for (i = 55, d = &gDData[55]; i >= 0; i--, d--) {
                if (!d->active) continue;
                {
                    CuMotion *m = d->motion;
                    ee_copy16(m->prev, m->pos);
                    m->oldtop = m->top;
                    run_motion(m, d);
                }
                {
                    CuCoord *mc = &d->motion->coord;
                    ee_copy16(rot, mc->angles);
                    rot[1] += CU_PI;
                    ee_vu0_rotzyx_trans(mc->matrix, rot, mc->trans);
                    mc->dirty = 0;
                }
                if (!(gGameMode & 4)) {
                    if (*d->motion->flags < 0) {
                        CuMotion *m = d->motion;
                        CuCoord *c;
                        float angle;
                        c = &d->coords[10];
                        angle = m->direction[1] - m->coord.angles[1];
                        if (angle > CU_PI) angle -= CU_2PI;
                        else if (angle <= -CU_PI) angle += CU_2PI;
                        c->angles[0] = -1.5707964f - angle;
                        c->angles[2] = m->direction[0];
                        c->dirty = 0;
                    }
                }
                {
                    CuCoord *c;
                    for (j = 0, c = d->coords; j < d->count; j++, c++) {
                        if (c->dirty) c->dirty = 0;
                        else ee_vu0_rotzyx_trans(c->matrix, c->angles, c->trans);
                    }
                }
                {
                    CuMotion *m = d->motion;
                    CuCoord *c = d->coords;
                    float (*a)[4], (*b)[4];
                    int mounted;
                    ee_vu0_apply_matrix_trans(m->pos, m->coord.matrix, c->matrix);
                    mounted = d->mounted;
                    if (mounted == 1) {
                        a = c[16].workm[CU_FRAME];
                        b = c[7].workm[CU_FRAME];
                        m->top = (b[3][1] + a[3][1]) * 0.5f - 20.0f;
                    } else {
                        a = c[9].workm[CU_FRAME];
                        b = c[8].workm[CU_FRAME];
                        m->top = (b[3][1] + a[3][1]) * 0.5f - 20.0f;
                    }
                    if (mounted == 1) get_lw(&c[12]);
                }
            }

        }

        if (!(gGameMode & 6) || (gGameMode & 0x10)) {
            check_chara_coregion();
            for (i = 0, d = gDData; i < 56; i++, d++) {
                if (!d->active) continue;
                m = d->motion;
                if (m->horse) continue;
                if (i < 28) {
                    flag = d->info->type ? 1 : 2;
                    ee_copy16(from, m->pos);
                    ee_copy16(to, m->prev);
                    if (*m->flags & 0x400) {
                        from[1] = m->pos[1];
                        to[1] = m->prev[1];
                    } else {
                        from[1] = m->top < m->pos[1] ? m->pos[1] : m->top;
                        to[1] = m->oldtop < m->prev[1] ? m->prev[1] : m->oldtop;
                    }
                    {
                        float my = m->move[1];
                        if (my != 0.0f && ee_fabs_mask(my) < 0.9f) {
                            float mx, mz, dx, dz, l1, l2;
                            ee_vsub_xyzw(hit, m->pos, m->prev);
                            mx = m->move[0];
                            mz = m->move[2];
                            l1 = ee_vu0_sqrt(mx * mx + mz * mz);
                            dx = hit[0];
                            dz = hit[2];
                            l2 = ee_vu0_sqrt(dx * dx + dz * dz);
                            l1 *= l2 / ee_fabs_mask(my);
                            if (mx * dx + mz * dz < 0.0f) l1 = -l1;
                            from[1] = from[1] + l1 - 30.0f;
                            to[1] -= 30.0f;
                        }
                    }
                } else {
                    int f = 4;
                    CuInfo *rider = d->info->rider;
                    if (rider && !rider->type) f = 6;
                    c = d->coords;
                    a = c[12].workm[CU_FRAME];
                    flag = f;
                    from[0] = (m->pos[0] + a[3][0]) * 0.5f;
                    from[1] = m->top;
                    from[2] = (m->pos[2] + a[3][2]) * 0.5f;
                    if (d->mode <= 0) {
                        to[0] = m->prev[0];
                        to[2] = m->prev[2];
                    } else {
                        b = c[12].workm[CU_FRAME ^ 1];
                        to[0] = (m->prev[0] + b[3][0]) * 0.5f;
                        to[2] = (m->prev[2] + b[3][2]) * 0.5f;
                    }
                    to[1] = m->oldtop;
                }
                if (flag & 2) {
                    int z = fptosi(from[2] / 5000.0f) * 2;
                    int x = fptosi(from[0] / 5000.0f) * 2;
                    if (field_wall_data[x + 1][z + 1] & 4) {
                        ee_vsub_xyzw(to, m->prev, m->pos);
                        to[0] *= 1.6f;
                        to[2] *= 1.6f;
                        m->coord.trans[0] += to[0];
                        m->coord.trans[2] += to[2];
                        m->pos[0] += to[0];
                        m->pos[2] += to[2];
                        continue;
                    }
                }
                mode = CollisionDetectLine(hit, normal, to, from, flag);
                if (!mode) continue;
                ee_vsub_xyzw(to, hit, from);
                m->coord.trans[0] += to[0];
                m->coord.trans[2] += to[2];
                m->pos[0] += to[0];
                m->pos[2] += to[2];
                if (mode & 2) {
                    hit[1] = m->pos[1] - 100.0f;
                    hit[3] = 1.0f;
                    EINF_SetBan(hit, 0);
                } else if ((mode & 4) && d->info->rider && !d->info->rider->type) {
                    hit[1] = m->pos[1] - 140.0f;
                    hit[3] = 1.0f;
                    EINF_SetBan(hit, 1);
                } else if (*m->flags & 0x400) {
                    if (m->velocity >= 14.0f) {
                        float ref, dir;
                        no = *m->flags & 0x1000000 ? 40 : 39;
                        set_motion(0.0f, no, m);
                        m->velocity *= 0.125f;
                        m->height = m->height < 0.0f ? 0.0f : m->height * 0.5f;
                        ref = ee_vu0_atan2(normal[0], normal[2]);
                        ref = ref + ref - m->dir;
                        dir = ref - CU_PI;
                        if (dir > CU_PI) dir -= CU_2PI;
                        else if (dir <= -CU_PI) dir += CU_2PI;
                        m->dir = dir;
                    }
                }
            }
        }

        if (!(gGameMode & 4)) {
            for (i = 55, d = &gDData[55]; i >= 0; i--, d--) {
                CuChara *cp;
                if (!d->active) continue;
                m = d->motion;
                if (m->horse) {
                    m->ground = m->horse->ground;
                    continue;
                }
                if (*m->flags & 0x20) continue;
                if (m->kind == 82) continue;
                h = get_height2(m->pos, m->move, m->hwork, (gGameMode & 0x12) == 2);
                if (h >= 0.0f) h = m->coord.trans[1];
                m->ground = h;
                if ((gGameMode & 0x12) == 2) goto set_y;
                if (d->mounted == 1) goto set_y;
                if (m->kind >= 128) {
                    if (*m->flags & 0x40000) {
                        if (h - m->coord.trans[1] > 100.0f) {
                            CU_STEP();
                            continue;
                        }
                        goto set_y;
                    }
                } else if (*m->flags & 0x40000) goto set_y;
                cp = &gCharaParam[d->info->charid];
                if (h - (cp->height + m->pos[1]) > 30.0f) {
                    if (*m->flags & 0x440) {
                        no = *m->flags & 0x1000000 ? 38 : 37;
                        set_motion(-4.0f, no, m);
                        continue;
                    }
                    CU_STEP();
                    continue;
                }
                goto set_y;
    set_y:
                m->coord.trans[1] = h;
            }
        }

        {
        for (i = 55, d = gDData; i >= 0; i--, d++) {
            if (!d->active) continue;
            {
                CuCoord *mc = &d->motion->coord;
                ee_copy16(rot, mc->angles);
                rot[1] += CU_PI;
                ee_vu0_rotzyx_trans(mc->matrix, rot, mc->trans);
                mc->dirty = 0;
            }
            calc_lwm(d);
            {
            CuCoord *c = d->coords;
            CuMotion *m = d->motion;
            float (*a)[4], (*b)[4];
            float (*p)[4];
            p = c[0].workm[CU_FRAME];
            m->pos[0] = p[3][0];
            m->pos[2] = p[3][2];
            m->pos[1] = p[3][1];
            if (!d->mounted) {
                a = c[8].workm[CU_FRAME];
                b = c[9].workm[CU_FRAME];
                m->top = (a[3][1] + b[3][1]) * 0.5f - 20.0f;
            } else {
                b = c[16].workm[CU_FRAME];
                a = c[7].workm[CU_FRAME];
                m->top = (a[3][1] + b[3][1]) * 0.5f - 20.0f;
            }
            }
            if (!(gGameMode & 4)) d->cell = get_stage_cell_flag(d->motion->pos);
        }
    }
}
