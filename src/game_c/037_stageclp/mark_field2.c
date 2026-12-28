#include "037_stageclp.h"

typedef struct BaseCell {
    unsigned char pad[12];
    float y;                    /* 0x0c */
    unsigned char pad10[6];
    unsigned short flags;       /* 0x16 */
} BaseCell;

extern int Draw_cell[4];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_LINEAR_FIELD)
/* A column supplies two corners to each adjacent cell. Keep positive and
   negative plane bits in separate nibbles, so each comparison is one SSE
   mask. The matrix sum follows the VU's x, y, z, w accumulation order. */
static __inline__ unsigned int field_planes(const dw2n_vec *m, dw2n_vec p)
{
    dw2n_vec v = m[0] * p[0] + m[1] * p[1];
    dw2n_vec w;
    v = v + m[2] * p[2];
    v = v + m[3];
    w = (dw2n_vec){1, 1, 1, 1} * __builtin_fabsf(v[3]);
    return (__builtin_ia32_movmskps((dw2n_vec)(v > w)) |
           (__builtin_ia32_movmskps((dw2n_vec)(v < -w)) << 4)) & 0x77;
}

static __inline__ unsigned int field_edge(const dw2n_vec *m, const BaseCell *cell, float x, float z)
{
    dw2n_q a = { { x, cell->y, z, 1 } }, b = { { x, cell[161].y, z + 500.0f, 1 } };
    dw2n_vec lo = dw2n_row(&a), hi = dw2n_row(&b);
    unsigned int outside = field_planes(m, lo) & field_planes(m, hi);
    unsigned int scissor = field_planes(m + 4, lo) | field_planes(m + 4, hi);
    /* The second volume ignores the positive Z plane (original 0x2f). */
    return outside | ((scissor & 0x73) << 8);
}

void mark_field2(BaseCell *cell, float x, float z)
{
    dw2n_vec m[8];
    int i, j, end = Draw_cell[1];
    unsigned int left = 0;
    int shared = 0;
    for (j = 0; j < 8; j++)
        m[j] = dw2n_row(&dw2n_clip.wc[j]);
    for (i = Draw_cell[0]; i <= end; i++, cell++, x += 500.0f) {
        unsigned int right;
        if (!(cell->flags & 7)) {
            shared = 0;
            continue;
        }
        if (!shared)
            left = field_edge(m, cell, x, z);
        right = field_edge(m, cell + 1, x + 500.0f, z);
        if (!(left & right & 0x77)) {
            int flush = NowDtLink == dw2_stage_link_last;
            stage_push_link_zw(cell, 1, ((left | right) >> 8) != 0, x, z);
            if (flush)
                for (j = 0; j < 8; j++)
                    m[j] = dw2n_row(&dw2n_clip.wc[j]);
        }
        left = right;
        shared = 1;
    }
}
#else
/* Clip one row of base cells (cell .. Draw_cell[1]) edge by edge and queue visible ones. */
void mark_field2(BaseCell *cell, float x, float z)
{
    float homogeneous;
    VuVector v0, v1;
    BaseCell *next;
    unsigned int clip1, clip2;
    int seen, type, i, end;

    homogeneous = (v1[3] = 1.0f);
    seen = 0;
    clip2 = 0;
    next = cell + 161;
    clip1 = 0;
    v0[3] = homogeneous;
    v1[2] = z + 500.0f;
    v0[0] = x;
    v0[2] = z;
    v1[0] = x;
    if (cell->flags & 7) {
        seen = 1;
        v0[1] = cell->y;
        v1[1] = next->y;
        clip1 = ee_vu0_clip2_wcm1(v0, v1) & 0xfff;
        clip2 = ee_vu0_clip2_wcm2(v0, v1) & 0xfff;
    }
    i = Draw_cell[0] + 1;
    end = Draw_cell[1] + 1;
    for (; i <= end; i++) {
        cell++;
        next++;
        x += 500.0f;
        if ((cell->flags & 7) || seen) {
            clip1 <<= 12;
            clip2 <<= 12;
            if (cell->flags & 7)
                seen = 1;
            v0[1] = cell->y;
            v1[1] = next->y;
            v0[0] = x;
            v1[0] = x;
            clip1 |= ee_vu0_clip2_wcm1(v0, v1) & 0xfff;
            clip2 |= ee_vu0_clip2_wcm2(v0, v1) & 0xfff;
            type = 0;
            if ((clip1 | 0xffbefbef) != 0xffffffff && (clip1 | 0xff7df7df) != 0xffffffff &&
                (clip1 | 0xfffbefbe) != 0xffffffff && (clip1 | 0xfff7df7d) != 0xffffffff &&
                (clip1 | 0xffefbefb) != 0xffffffff && (clip1 | 0xffdf7df7) != 0xffffffff)
                type = (clip2 & 0x00befbef) == 0 ? 1 : 2;
            if (type && (cell[-1].flags & 7))
                stage_push_link_zw(cell - 1, 1, type & 2, x - 500.0f, z);
        } else {
            clip1 <<= 12;
            clip2 <<= 12;
            clip1 += 0xfff;
            clip2 += 0xfff;
        }
    }
}
#endif
