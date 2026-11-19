#include "037_stageclp.h"

typedef struct GobjectCellPosition {
    unsigned char x, z;
} GobjectCellPosition;

typedef struct GobjectBounds {
    VuVector minimum, maximum;
} GobjectBounds;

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
    GobjectCellPosition coarse_cell;     /* 0x14: 5000-unit cell */
    GobjectCellPosition fine_offset;     /* 0x16: 500-unit subcell */
    unsigned char type, sub;    /* 0x18 */
    unsigned char alpha;        /* 0x1a */
    unsigned char pad1b;
    unsigned int attr;          /* 0x1c */
    VuVector position;          /* 0x20 */
    VuVector rotation;          /* 0x30 */
    GobjectBounds box;            /* 0x40 */
    VuMatrix matrix;            /* 0x60 */
};                              /* 0xa0 */

enum {
    GOBJECT_CLIP_OPAQUE = 0,
    GOBJECT_CLIP_FADING = 1,
    GOBJECT_LINK_BASE = 3,
    GOBJECT_CLIP_CELL_MARGIN = 1
};

extern struct Gobject *pGobjHead;
extern struct Gobject *pGob_tr;
extern struct Gobject *pGob_tr_tmp;

/* The original's attr copy at +0x3ec (daddu t1,t0; four andi on t1, the first on t0): a
   non-user-variable argument makes the inliner copy it into the classifier's parameter. */
static __inline__ unsigned int attr_ident(unsigned int a) { return a; }

static __inline__ int classify_bounds(struct Gobject *object, unsigned int attr)
{
    long clip1, clip2;
    stage_bbox_vec(object->box.minimum, object->box.maximum);
    clip1 = stage_bbox_clip1();
    clip2 = stage_bbox_clip2();
    return stage_bbox_type(clip1, clip2, attr_ident(attr));
}

void general_object_clip2(int x0, int z0, int x1, int z1, int mode)
{
    /* FAKEMATCH: register-order device (not original intent). The parameter copies, in this
       order, tie-break global-alloc priority so x0/z0/x1/z1 get the original s6/s4/s5/s3. */
    int xa = x0, xb = x1, zb = z1, za = z0;
    struct Gobject *object;
    unsigned int attr, clear_mask;
    int type, i;

    if (mode == GOBJECT_CLIP_OPAQUE) {
        pGob_tr_tmp = pGob_tr;
        object = pGobjHead;
    } else if (mode == GOBJECT_CLIP_FADING) {
        object = pGob_tr_tmp;
        if (object == pGob_tr)
            return;
    } else {
        object = pGob_tr;
    }
    for (i = 0; object; object = object->next, i++) {
        int cell_x, cell_z;
        unsigned int fresh;
        int fading;

        if (mode == GOBJECT_CLIP_OPAQUE) {
            if (object == pGob_tr)
                break;
            /* FAKEMATCH: the &4 test is computed from a temporary before the attr copy, so cse
               keeps the copy (lw v0; daddu t0,v0; andi v0,v0,4 at +0x94). */
            fresh = object->attr;
            fading = fresh & 4;
            attr = fresh;
            if (fading) {
                if (object->alpha > 48)
                    object->alpha -= 8;
                else
                    object->alpha = 48;
                pGob_tr_tmp = object;
                clear_mask = ~4U;
                goto clear_flags;
            }
            if (object->alpha < 0x80)
                object->alpha += 8;
            else if (object->alpha != 0x80)
                object->alpha = 0x80;
        } else if (mode == GOBJECT_CLIP_FADING && i != 0) {
            return;
        }
        /* FAKEMATCH: do/while(0) inner loop. The 0x20000 skip leaves it by goto, so loop.c marks
           that branch as a loop exit and reorg fills its slot from the fall-through (bne, daddu
           t0,v1 at +0x118). The extra loop depth weights attr's two refs here so attr outranks
           the classifier parameter for t0. */
        do {
            if (object->attr & 0x20000)
                goto next_object;
            attr = object->attr;
            if (attr & 0x40000) {
                object->attr = attr | 1;
                STAGE_PUSH_LINK(object, mode + GOBJECT_LINK_BASE)
                goto next_object;
            }
        } while (0);
        cell_x = object->coarse_cell.x;
        if (cell_x < xa - GOBJECT_CLIP_CELL_MARGIN || xb + GOBJECT_CLIP_CELL_MARGIN < cell_x
            || (cell_z = object->coarse_cell.z) < za - GOBJECT_CLIP_CELL_MARGIN
            || zb + GOBJECT_CLIP_CELL_MARGIN < cell_z) {
            clear_mask = ~0xfU;
            goto clear_flags;
        }
        type = classify_bounds(object, attr);
        if (type) {
            object->attr = attr | type;
            STAGE_PUSH_LINK(object, mode + GOBJECT_LINK_BASE)
        } else {
            clear_mask = ~0xfU;
clear_flags:
            object->attr = attr & clear_mask;
        }
next_object:;
    }
}
