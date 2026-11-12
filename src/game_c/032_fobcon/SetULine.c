#include "ee_macros.h"
#include "032_fobcon.h"

static __inline__ void *AllocULine(int size)
{
    pUlHeap += size;
    return pUlHeap - size;
}

void *SetULine(int *data)
{
    FVector previous, current, cross, normal, direction, up;
    int integral[4] __attribute__((aligned(16)));
    int count, next;
    LineHeader *header;
    ULineBlock **cell;
    int i = 0, blockEnd = 0, k;
    short *record = (short *)(data + 1);
    float *point;
    LineSeg *line;

    count = data[0];
    next = 0;
    cell = 0;
    line = AllocULine(count * sizeof(LineSeg));
    header = LinkULineList(line);
    header->count = count - 1;
    for (; i < count; i++) {
        if (i == next) {
            short cx = record[0], cz = record[1];
            blockEnd = i;
            next = i + record[2];
            if ((unsigned short)cx >= 16 || cz < 0 || cz >= 16)
                return 0;
            if (fieldObj[cz][cx].ublocks) {
                cell = fieldObj[cz][cx].ublocks;
            } else {
                cell = AllocULine(0x70);
                fieldObj[cz][cx].ublocks = cell;
                for (k = 0; k < 25; k++)
                    cell[k] = 0;
            }
            record += 4;
        }
        if (i == blockEnd) {
            ULineBlock **slot = &cell[(record[1] % 5) * 5 + record[0] % 5];
            short count = record[2], kind = record[3];
            ULineBlock *block = NewULineBlock(*slot);
            if (*slot == 0)
                *slot = block;
            block->kind = kind;
            record += 4;
            blockEnd = i + count;
            block->count = count;
            block->header = header;
            block->start = i;
        }
        point = (float *)record;
        if (i == 0) {
            current.f[0] = point[0];
            current.f[1] = point[1];
            current.f[2] = point[2];
            current.f[3] = 1.0f;
            sceVu0FTOI0Vector(integral, current.f);
            sceVu0ITOF0Vector(current.f, integral);
        } else {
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
            line++;
        }
        record = (short *)(point + 3);
    }
    return record;
}
