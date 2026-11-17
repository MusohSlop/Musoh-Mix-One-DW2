#include "ee_macros.h"
#include "019_stage2.h"

void anim_move_vertex_main(VertexAnim *a, int mode)
{
    float acc = 0.0f, sum = acc;
    int n = a->last + 1;
    float amp = a->amp;
    float phase = a->phase;
    float **list = a->list;
    int i = 0;
    float *p0, *p1, s, d;
    int fl;
    int j, count;

    if (a->count) {
        fl = a->flags;
        do {
            p0 = *list++;
            p1 = *list;
            if (fl & 0x20) p0 += 3;
            else p0 += 6;
            if (i == a->count - 1) p1 = p0;
            s = ee_vu0_sin(phase);
            d = ee_fabs_mask(s) * a->amp * 0.2;
            i++;
            s *= amp;
            count = a->count;
            sum += a->base - d;
            for (j = 0; j < n; j++) {
                if ((unsigned short)fl & 0x200) {
                    p1[0] = sum;
                    p0[0] = sum;
                } else {
                    p1[1] = sum;
                    p0[1] = sum;
                }
                p0[2] = s + acc;
                p1[2] = s + acc;
                if ((unsigned short)fl & 0x20) {
                    p0 += 6;
                    p1 += 6;
                } else {
                    p0 += 3;
                    p1 += 3;
                }
            }
            if (mode & 0x101) acc = acc + d * 0.5;
            phase += a->step;
        } while (i < count);
    }
    a->phase = a->phase + a->speed;
    if (mode & 1) a->phase = a->phase + 0.01f;
    if (a->phase >= 6.2831854820251465f) a->phase = a->phase - 6.2831854820251465f;
    if (a->flags & 0x200) {
        if (giFrameCnt & 8) a->rot = a->rot + 0.0031415927410125733;
        else a->rot = a->rot - 0.0031415927410125733;
    }
}
