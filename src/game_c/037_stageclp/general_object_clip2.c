#include "037_stageclp.h"

struct Gobject {
    struct Gobject *prev;       /* 0x00 */
    struct Gobject *next;       /* 0x04 */
    union {
        int number;
        void *address;
    } pobj;                     /* 0x08 */
    unsigned short id;          /* 0x0c */
    short no;                   /* 0x0e */
    unsigned char pad10[4];
    unsigned char cellX, cellZ; /* 0x14 */
    unsigned char partX, partZ; /* 0x16 */
    unsigned char type, sub;    /* 0x18 */
    unsigned char alpha;        /* 0x1a */
    unsigned char pad1b;
    unsigned int attr;          /* 0x1c */
    VuVector position;          /* 0x20 */
    VuVector rotation;          /* 0x30 */
    VuVector box[2];            /* 0x40 */
    VuMatrix matrix;            /* 0x60 */
};                              /* 0xa0 */

extern struct Gobject *pGobjHead;
extern struct Gobject *pGob_tr;
extern struct Gobject *pGob_tr_tmp;

void general_object_clip2(int x0, int z0, int x1, int z1, int mode)
{
    struct Gobject *object;
    unsigned int attr;
    int type, i;

    if (mode == 0) {
        pGob_tr_tmp = pGob_tr;
        object = pGobjHead;
    } else if (mode == 1) {
        object = pGob_tr_tmp;
        if (object == pGob_tr)
            return;
    } else {
        object = pGob_tr;
    }
    for (i = 0; object; object = object->next, i++) {
        long clip1, clip2;

        if (mode == 0) {
            if (object == pGob_tr)
                break;
            if (object->attr & 4) {
                if (object->alpha > 48)
                    object->alpha -= 8;
                else
                    object->alpha = 48;
                pGob_tr_tmp = object;
                object->attr &= ~4;
                continue;
            }
            if (object->alpha < 0x80)
                object->alpha += 8;
            else if (object->alpha != 0x80)
                object->alpha = 0x80;
        } else if (mode == 1 && i != 0) {
            return;
        }
        if (object->attr & 0x20000)
            continue;
        attr = object->attr;
        if (attr & 0x40000) {
            object->attr = attr | 1;
            STAGE_PUSH_LINK(object, mode + 3)
            continue;
        }
        if (object->cellX < x0 - 1 || x1 + 1 < object->cellX || object->cellZ < z0 - 1 || z1 + 1 < object->cellZ) {
            object->attr = attr & ~0xf;
            continue;
        }
        stage_bbox_vec(object->box[0], object->box[1]);
        clip1 = stage_bbox_clip1();
        clip2 = stage_bbox_clip2();
        type = stage_bbox_type_or(clip1, clip2, attr);
        if (type) {
            object->attr = attr | type;
            STAGE_PUSH_LINK(object, mode + 3)
        } else {
            object->attr = attr & ~0xf;
        }
    }
}
