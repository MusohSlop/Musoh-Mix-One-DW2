#include "017_minimap.h"
/* minimap.c: set_minimap_group_focus - focus markers of both sides, shrinking over 60 frames. */

#define P16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define P32(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define P64(p, o) (*(u64 *)((char *)(p) + (o)))
typedef struct MiniIVector { int v[4]; } MiniIVector __attribute__((aligned(16)));

void set_minimap_group_focus(float *pos, float *scale)
{
    MiniVector c;
    MiniIVector f;
    MiniVector v;
    FocusBuff *fb;
    unsigned char *q;
    float *md;
    float (*map)[4];
    MiniMapData *mm;
    float t, sx, sy;
    int side, i, k;

    map = mini_map_data;
    fb = focus_buff[0][0];
    mm = &mm_data;
    scale[0] *= 0.5f;
    scale[1] *= 0.5f;
    for (side = 0; side < 2; side++) {
        for (i = 0; i < 8; i++) {
            for (k = 0; k < 3; k++) {
                if (fb->active) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    md = (float *)((mm->size << 4) + (__INTPTR_TYPE__)map);
#else
                    md = (float *)((mm->size << 4) + (int)map);
#endif
                    c.v[0] = pos[0] + fb->x * md[0] / 80000.0f;
                    c.v[1] = pos[1] + (80000.0f - fb->z) * md[1] / 80000.0f;
                    t = fb->timer;
                    sx = scale[0] * 8.0f;
                    sy = scale[1] * 8.0f;
                    sx -= sx * t / 60.0f;
                    sy -= sy * t / 60.0f;
                    v.v[0] = c.v[0] - sx;
                    v.v[1] = c.v[1] + sy;
                    v.v[2] = c.v[0] + sx;
                    v.v[3] = c.v[1] - sy;
                    q = fb->packet + MM_BUFFER * 0x60 + 32;
                    sceVu0FTOI4Vector((MiniFixed *)&f, &v);
                    P16(q, 0x20) = f.v[0];
                    P16(q, 0x22) = f.v[1];
                    P32(q, 0x24) = 0xffff;
                    P16(q, 0x30) = f.v[2];
                    P16(q, 0x32) = f.v[3];
                    P32(q, 0x34) = 0xffff;
                    P64(q, 0x10) = ((u64)((fb->timer << 7) / 60 * mm->alpha / 30) << 24) | 0x100608080ULL;
                }
                fb++;
            }
        }
    }
}
