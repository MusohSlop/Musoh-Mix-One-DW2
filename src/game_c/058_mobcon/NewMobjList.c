#include "ee_macros.h"
#include "058_mobcon.h"

extern void *GetCobjHeap(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
#include "dw2_carve.h"   /* PC (64-bit): the records carved from the cobj heap, for the digest */
#endif
extern void LinkMobjList(Mobj *);

Mobj *NewMobjList(void)
{
    Mobj *object = GetCobjHeap(sizeof(Mobj));
    Mobj *result;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    DW2_CARVE(object, sizeof(Mobj), 0x60);
#endif

    if (object != 0) {
        LinkMobjList(object);
        result = object;
        object->landed = 0;
        object->phase = 0;
        object->timer = 0;
        object->state = 0;
        object->b59 = 0;
        return result;
    }
    return 0;
}
