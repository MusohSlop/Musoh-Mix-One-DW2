#include "ee_macros.h"
#include "032_fobcon.h"

static __inline__ void *AllocLine(int size)
{
    pLineHeap += size;
    return pLineHeap - size;
}

void *SetLine(int *data)
{
    FVector previous, current, cross, direction, up;
    int integral[4] __attribute__((aligned(16)));
    LineInfo info;
    int i = 0;
    float *point = (float *)(data + 1);
    LineSeg *line;
    LineHeader *header;

    info.next = 0;
    info.count = data[0];
    line = AllocLine(info.count * sizeof(LineSeg));
    header = LinkLineList(line);
    header->count = info.count - 1;
    for (; i < info.count; i++, point += 3, line++) {
        if (i == 0) {
            point = SetLineHeader(point, header, 0, &info);
            i = 1;
            current.f[0] = point[0];
            current.f[1] = point[1];
            current.f[2] = point[2];
            current.f[3] = 1.0f;
            point += 3;
            sceVu0FTOI0Vector(integral, current.f);
            sceVu0ITOF0Vector(current.f, integral);
        } else if (i == info.next) {
            point = SetLineHeader(point, header, i, &info);
        }
        ee_copy16(&previous, &current);
        current.f[0] = point[0];
        current.f[1] = point[1];
        current.f[2] = point[2];
        current.f[3] = 1.0f;
        sceVu0FTOI0Vector(integral, current.f);
        sceVu0ITOF0Vector(current.f, integral);
        ee_vsub_xyzw(&direction, &current, &previous);
        direction.f[1] = 0.0f;
        ee_copy16(&line->start, &previous);
        ee_copy16(&line->end, &current);
        up.f[0] = 0.0f;
        up.f[1] = 1.0f;
        sceVu0OuterProduct(cross.f, direction.f, up.f);
        cross.f[1] = 0.0f;
        sceVu0Normalize(line->normal.f, cross.f);
        line->normal.f[3] = -ee_vdot3(&line->normal, &previous);
    }
    return point;
}
