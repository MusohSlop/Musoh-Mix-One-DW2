#include "037_stageclp.h"

typedef struct GenObject {
    int pad0;                   /* 0x00 */
    struct GenObject *next;     /* 0x04 */
    unsigned char pad8[12];
    unsigned char cx, cz;       /* 0x14 cell */
    unsigned char pad16[4];
    unsigned char alpha;        /* 0x1a */
    unsigned char pad1b;
    unsigned int attr;          /* 0x1c */
    unsigned char pad20[32];
    VuVector lo;                /* 0x40 */
    VuVector hi;                /* 0x50 */
} GenObject;

extern GenObject *pGobjHead;
extern GenObject *pGob_tr;
extern GenObject *pGob_tr_tmp;

void general_object_clip2(int x0, int z0, int x1, int z1, int mode)
{
    GenObject *object;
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
    i = 0;
    if (object == 0)
        return;
loop:
    {
        if (mode == 0) {
            if (object == pGob_tr)
                return;
            attr = object->attr;
            if (attr & 4) {
                if (object->alpha > 48)
                    object->alpha -= 8;
                else
                    object->alpha = 48;
                pGob_tr_tmp = object;
                object->attr = attr & ~4;
                goto next;
            }
            if (object->alpha < 0x80)
                object->alpha += 8;
            else if (object->alpha != 0x80)
                object->alpha = 0x80;
        } else if (mode == 1 && i != 0) {
            return;
        }
        attr = object->attr;
        if (attr & 0x20000)
            goto next;
        if (attr & 0x40000) {
            object->attr = attr | 1;
            stage_push_link(object, mode + 3);
            goto next;
        }
        if (object->cx < x0 - 1 || x1 + 1 < object->cx || object->cz < z0 - 1 || z1 + 1 < object->cz) {
            object->attr = attr & ~0xf;
            goto next;
        }
        stage_bbox_vec(object->lo, object->hi);
        type = stage_bbox_type(stage_bbox_clip1(), stage_bbox_clip2(), attr);
        if (type) {
            object->attr = attr | type;
            stage_push_link(object, mode + 3);
        } else {
            object->attr = attr & ~0xf;
        }
    }
next:
    object = object->next;
    i++;
    if (object)
        goto loop;
}
