#include "ee_macros.h"
#include "032_fobcon.h"

typedef struct ULineEntry {
    int point_count;
    unsigned char records[0];
} ULineEntry;

typedef struct ULineCellRecord {
    short column, row, point_count;
    unsigned short reserved;
} ULineCellRecord;

typedef struct ULineBlockRecord {
    short column, row, point_count, kind;
} ULineBlockRecord;

typedef struct ULinePoint {
    float x, y, z;
} ULinePoint;

typedef struct ULineGrid {
    ULineBlock *blocks[25];
} __attribute__((aligned(16))) ULineGrid;

static __inline__ void *AllocULine(int size)
{
    pUlHeap += size;
    return pUlHeap - size;
}

void *SetULine(void *data)
{
    FVector previous, current, cross, normal, direction, up;
    int integral[4] __attribute__((aligned(16)));
    int count, next;
    LineHeader *header;
    ULineBlock **cell;
    ULineEntry *entry = data;
    int i = 0, blockEnd = 0, k;
    unsigned char *record = entry->records;
    ULinePoint *point;
    LineSeg *line;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* The native cross product reads all three components of up. */
    up.f[2] = up.f[3] = 0.0f;
#endif
    count = entry->point_count;
    next = 0;
    cell = 0;
    line = AllocULine(count * sizeof(LineSeg));
    header = LinkULineList(line);
    header->count = count - 1;
    for (; i < count; i++) {
        unsigned char *following;
        if (i == next) {
            ULineCellRecord *cell_record = (ULineCellRecord *)record;
            short cx = cell_record->column, cz = cell_record->row;
            following = record + sizeof(ULineCellRecord);
            blockEnd = i;
            next = i + cell_record->point_count;
            if ((unsigned short)cx >= 16 || cz < 0 || cz >= 16)
                return 0;
            if (!(&fieldObj[0][0] + cx + cz * 16)->ublocks) {
                ULineGrid *grid = AllocULine(sizeof(ULineGrid));
                cell = grid->blocks;
                (&fieldObj[0][0] + cx + cz * 16)->ublocks = cell;
                for (k = 0; k < 25; k++)
                    cell[k] = 0;
            } else {
                cell = (&fieldObj[0][0] + cx + cz * 16)->ublocks;
            }
            record = following;
        }
        if (i == blockEnd) {
            ULineBlockRecord *block_record = (ULineBlockRecord *)record;
            short block_count, kind;
            int subcell, row_start;
            ULineBlock **slot, *block;
            block_count = block_record->point_count;
            kind = block_record->kind;
            subcell = block_record->column % 5;
            row_start = (block_record->row % 5) * 5;
            following = record + sizeof(ULineBlockRecord);
            slot = &cell[row_start + subcell];
            block = NewULineBlock(*slot);
            if (*slot == 0)
                *slot = block;
            block->kind = kind;
            record = following;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            /* Records count points. Collision tests count segments. Only
               the last block lacks a following point for its final segment.
               Keep the full point count for advancing the file cursor, as
               SetLineHeader does for the other kind of field line. */
            blockEnd = i + block_count;
            block->count = blockEnd < count ? block_count : count - i - 1;
#else
            block->count = block_count;
            blockEnd = i + block_count;
#endif
            block->start = i;
            block->header = header;
        }
        point = (ULinePoint *)record;
        if (i == 0) {
            current.f[0] = point->x;
            current.f[1] = point->y;
            current.f[2] = point->z;
            current.f[3] = 1.0f;
            sceVu0FTOI0Vector(integral, current.f);
            sceVu0ITOF0Vector(current.f, integral);
        } else {
            float vertical_zero;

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
            line->normal.f[3] = -ee_vdot3(&line->normal, &previous);
            line++;
        }
        record += sizeof(ULinePoint);
    }
    return record;
}
