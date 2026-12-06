#include "037_stageclp.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the game object's attr where GobjBody has it (OpenGobjectFile.c: 0x28 in 64-bit, after the list and pobj
   pointers). At 28 the 64-bit program read the object's cell bytes: the stage's vertex-animated objects (the flags on
   the walls) were left out of the draw list */
typedef struct VaInfo { unsigned char pad[__SIZEOF_POINTER__ == 8 ? 0x28 : 28]; unsigned int attr; } VaInfo;
#else
typedef struct VaInfo { unsigned char pad[28]; unsigned int attr; } VaInfo;
#endif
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
