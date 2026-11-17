#include "ee_macros.h"
#include "032_fobcon.h"

typedef struct LinePoint {
    float x, y, z;
} LinePoint;

typedef union LineImageRecord {
    LineRecord header;
    LinePoint point;
} LineImageRecord;

typedef struct LineEntry {
    int point_count;
    LineImageRecord records[0];
} LineEntry;

static __inline__ void *AllocLine(int size)
{
    pLineHeap += size;
    return pLineHeap - size;
}

void *SetLine(void *data)
{
    FVector previous, current, cross, direction, up;
    int integral[4] __attribute__((aligned(16)));
    LineInfo info;
    LineEntry *entry = data;
    int i = 0;
    int point_count;
    LineImageRecord *record = entry->records;
    LineSeg *line;
    LineHeader *header;

    info.next = 0;
    info.count = entry->point_count;
    line = AllocLine(info.count * sizeof(LineSeg));
    header = LinkLineList(line);
    point_count = info.count;
    header->count = point_count - 1;
    for (; i < point_count; i++, record++, line++) {
        LinePoint *point;
        float plane_offset, vertical_zero;

        if (i == 0) {
            record = (LineImageRecord *)SetLineHeader(&record->header, header, 0, &info.next);
            point = &record->point;
            i = 1;
            current.f[0] = point->x;
            current.f[1] = point->y;
            current.f[2] = point->z;
            current.f[3] = 1.0f;
            record++;
            sceVu0FTOI0Vector(integral, current.f);
            sceVu0ITOF0Vector(current.f, integral);
        } else if (i == info.next) {
            record = (LineImageRecord *)SetLineHeader(&record->header, header, i, &info.next);
        }
        point = &record->point;
        ee_copy16(&previous, &current);
        current.f[0] = point->x;
        current.f[1] = point->y;
        current.f[2] = point->z;
        current.f[3] = 1.0f;
        sceVu0FTOI0Vector(integral, current.f);
        sceVu0ITOF0Vector(current.f, integral);
        ee_vsub_xyzw(&direction, &current, &previous);
        direction.f[1] = 0.0f;
        ee_copy16(&line->start, &previous);
        ee_copy16(&line->end, &current);
        vertical_zero = (up.f[0] = 0.0f);
        up.f[1] = 1.0f;
        sceVu0OuterProduct(cross.f, direction.f, up.f);
        cross.f[1] = vertical_zero;
        sceVu0Normalize(line->normal.f, cross.f);
        plane_offset = -ee_vdot3(&line->normal, &previous);
        point_count = info.count;
        line->normal.f[3] = plane_offset;
    }
    return record;
}
