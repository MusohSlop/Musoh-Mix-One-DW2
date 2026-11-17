#include "037_stageclp.h"

typedef struct BaseCell {
    unsigned char pad[12];
    float y;                    /* 0x0c */
    unsigned char pad10[6];
    unsigned short flags;       /* 0x16 */
} BaseCell;

extern int Draw_cell[4];

/* Clip one row of base cells (cell .. Draw_cell[1]) edge by edge and queue visible ones. */
void mark_field2(BaseCell *cell, float x, float z)
{
    float homogeneous;
    VuVector v0, v1;
    BaseCell *next;
    unsigned int clip1, clip2;
    int seen, type, i, end;

    seen = 0;
    clip2 = 0;
    homogeneous = (v1[3] = 1.0f);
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
