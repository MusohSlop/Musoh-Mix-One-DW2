#include "ee_macros.h"

typedef struct VertexXYZ {
    float x, y, z;
} VertexXYZ;

typedef struct VertexAnimation {
    unsigned short flags, part_count;
    void *parts;
    VertexXYZ **vertices;
    unsigned int reserved;
    unsigned short rows, last_vertex;
    float extent_x, extent_y;
    float rotation, phase, speed, amplitude, phase_step, row_step;
} VertexAnimation;

/* FAKEMATCH: not a device; giFrameCnt is the VBlank-written counter, declared volatile in include/003_system.h:31. */
extern volatile int giFrameCnt;

void anim_move_vertex_main(VertexAnimation *a, int mode)
{
    float acc = 0.0f, sum = acc;
    int n = a->last_vertex + 1;
    float amp = a->amplitude;
    float phase = a->phase;
    VertexXYZ **list = a->vertices;
    int i = 0;
    int advance_depth;
    VertexXYZ *p0, *p1;
    float s, d;
    int fl;
    int j, count;

    count = a->rows;
    fl = a->flags;
    while (i < count) {
            p0 = *list++;
            p1 = *list;
            if ((unsigned short)fl & 0x20)
                p0++;
            else
                p0 += 2;
            if (i == a->rows - 1)
                p1 = p0;
            s = ee_vu0_sin(phase);
            d = ee_fabs_mask(s) * a->amplitude * 0.2;
            i++;
            s *= amp;
            count = a->rows;
            sum += a->row_step - d;
            advance_depth = mode & 0x101;
            for (j = 0; j < n; j++) {
                if ((unsigned short)fl & 0x200) {
                    p1->x = sum;
                    p0->x = sum;
                } else {
                    p1->y = sum;
                    p0->y = sum;
                }
                p0->z = s + acc;
                p1->z = s + acc;
                if ((unsigned short)(fl & 0x20)) {
                    p0 += 2;
                    p1 += 2;
                } else {
                    p0++;
                    p1++;
                }
            }
            if (advance_depth)
                acc = acc + d * 0.5;
            phase += a->phase_step;
    }
    a->phase = a->phase + a->speed;
    if (mode & 1)
        a->phase = a->phase + 0.01f;
    if (a->phase >= 6.2831854820251465f)
        a->phase = a->phase - 6.2831854820251465f;
    if (a->flags & 0x200) {
        if (giFrameCnt & 8)
            a->rotation = a->rotation + 0.0031415927410125733;
        else
            a->rotation = a->rotation - 0.0031415927410125733;
    }
}
