#include "037_stageclp.h"

typedef struct WaterParam { unsigned char pad[28]; float z; } WaterParam;
typedef struct WaterObject {
    short x0, x1, z0, z1;       /* 0x00 cell bounds */
    unsigned char pad8[2];
    unsigned short visible;     /* 0x0a */
    unsigned char pad[84];
} WaterObject;
typedef struct WaterList {
    int count;                  /* 0x00 */
    WaterParam param[3];        /* 0x04 */
    WaterObject object[1];      /* 0x64 */
} WaterList;

extern WaterList *Stg_wtrp;
extern int Draw_cell[4];
extern void renew_water_anim(WaterParam *, WaterObject *);

void water_object_clip2(int mode)
{
    WaterList *list = Stg_wtrp;
    WaterParam *base, *param;
    WaterObject *object;
    int i, count;

    if (list) {
        base = list->param;
        param = base;
        if (mode)
            param = &list->param[1];
        count = list->count;
        object = list->object;
        for (i = 0; i < count; i++, object++) {
            if (mode) {
                if (object->visible == 0)
                    continue;
            } else {
                object->visible = 0;
                if (object->x0 < Draw_cell[0] && object->x1 < Draw_cell[0])
                    continue;
                if (Draw_cell[1] < object->x0 && Draw_cell[1] < object->x1)
                    continue;
                if (object->z0 < Draw_cell[2] && object->z1 < Draw_cell[2])
                    continue;
                if (Draw_cell[3] < object->z0 && Draw_cell[3] < object->z1)
                    continue;
                object->visible = 1;
                renew_water_anim(base, object);
            }
            stage_push_link(object, 6);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (StLink == 0)        /* PC: the push filled the list and drew it (the PS2's range never fills it) */
                continue;
#endif
            StLink->z = param->z;
        }
    }
}
