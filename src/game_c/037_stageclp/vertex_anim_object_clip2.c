#include "037_stageclp.h"

typedef struct VaInfo { unsigned char pad[28]; unsigned int attr; } VaInfo;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): the stage file's words (include/dw2_fileptr.h): object[i] from the list, info the game object's word */
typedef struct VaObject { unsigned short flags; unsigned char pad[10]; unsigned int info; } VaObject;
typedef struct VaList { unsigned int count; unsigned int object[1]; } VaList;
extern VaList *Stg_vanip;

void vertex_anim_object_clip2(void)
{
    unsigned int i, count;
    unsigned int *list;
    VaObject *object;

    if (Stg_vanip) {
        count = Stg_vanip->count;
        list = Stg_vanip->object;
        for (i = 0; i < count; i++, list++) {
            object = DW2_FILE_PTR(VaObject, Stg_vanip, *list);
            if (DW2_VAN_GOBJ(VaInfo, object->info)->attr & 3) {
                object->flags |= 0x8000;
                STAGE_PUSH_LINK(object, 7)
            }
        }
    }
}
#else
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
                STAGE_PUSH_LINK(object, 7)
            }
        }
    }
}
#endif
