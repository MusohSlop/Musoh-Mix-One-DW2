#include "037_stageclp.h"

typedef struct FixObject {
    int pad0;                   /* 0x00 */
    struct FixObject *next;     /* 0x04 */
    int pad8[2];
    VuVector lo;                /* 0x10 */
    VuVector hi;                /* 0x20 */
    int pad30;
    unsigned int attr;          /* 0x34 */
} FixObject;
typedef struct FieldCell { FixObject *object; int pad[7]; } FieldCell;
extern FieldCell fieldObj[][16];

void fix_object_clip2(int x0, int z0, int x1, int z1)
{
    int x, z, type;
    FieldCell *cell;
    FixObject *object;

    for (z = z0; z <= z1; z++) {
        cell = &fieldObj[z][x0];
        for (x = x0; x <= x1; x++, cell++) {
            for (object = cell->object; object; object = object->next) {
                stage_bbox_vec(object->lo, object->hi);
                type = stage_bbox_type(stage_bbox_clip1(), stage_bbox_clip2(), object->attr);
                if (type)
                    stage_push_link_zw(object, 2, type & 2, 0, 0);
            }
        }
    }
}
