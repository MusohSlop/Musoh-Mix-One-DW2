#include "037_stageclp.h"

typedef struct VaInfo { unsigned char pad[28]; unsigned int attr; } VaInfo;
typedef struct VaObject { unsigned short flags; unsigned char pad[10]; VaInfo *info; } VaObject;
typedef struct VaList { unsigned int count; VaObject *object[1]; } VaList;
extern VaList *Stg_vanip;

void vertex_anim_object_clip2(void)
{
    unsigned int i, count;
    VaObject **list;
    VaObject *object;

    if (Stg_vanip) {
        count = Stg_vanip->count;
        list = Stg_vanip->object;
        for (i = 0; i < count; i++, list++) {
            object = *list;
            if (object->info->attr & 3) {
                object->flags |= 0x8000;
                stage_push_link(object, 7);
            }
        }
    }
}
