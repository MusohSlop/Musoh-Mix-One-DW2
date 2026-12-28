#include "037_stageclp.h"

typedef struct FixObject {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    void *pad0;                 /* 0x00 */
#else
    int pad0;                   /* 0x00 */
#endif
    struct FixObject *next;     /* 0x04 */
    int pad8[2];
    VuVector lo;                /* 0x10 */
    VuVector hi;                /* 0x20 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    void *pad30;
#else
    int pad30;
#endif
    unsigned int attr;          /* 0x34 */
} FixObject;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct FieldCell { FixObject *object; void *pad[7]; } FieldCell;
#else
typedef struct FieldCell { FixObject *object; int pad[7]; } FieldCell;
#endif
extern FieldCell fieldObj[][16];

/* z0 is the row counter itself: the insn count at gcse decides the hash-table size, whose
   bucket order makes cell+32 the first PRE reaching register (s3) ahead of x+1 (s4). */
void fix_object_clip2(int x0, int z0, int x1, int z1)
{
    int x, type;
    long clip1, clip2;
    FieldCell *cell;
    FixObject *object;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* Large fixed pieces can cross a 5000-unit bucket boundary. Visit
       the same neighbour ring as general objects, then test the boxes. */
    if (x0 > 0) --x0;
    if (z0 > 0) --z0;
    if (x1 < 15) ++x1;
    if (z1 < 15) ++z1;
#endif
    for (; z0 <= z1; z0++) {
        cell = &fieldObj[z0][x0];
        for (x = x0; x <= x1; x++, cell++) {
            for (object = cell->object; object; object = object->next) {
                stage_bbox_vec(object->lo, object->hi);
                clip1 = stage_bbox_clip1();
                clip2 = stage_bbox_clip2();
                type = stage_bbox_type(clip1, clip2, object->attr);
                if (type)
                    stage_push_link_zw(object, 2, type & 2, 0, 0);
            }
        }
    }
}
