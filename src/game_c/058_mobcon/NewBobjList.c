#include "ee_macros.h"
#include "058_mobcon.h"
extern void *GetCobjHeap(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
#include "dw2_carve.h"   /* PC (64-bit): the records carved from the cobj heap, for the digest */
#endif
extern void LinkBobjList(Bobj *);
Bobj *NewBobjList(unsigned char type)
{
    Bobj *object = GetCobjHeap(sizeof(Bobj));
    Bobj *result;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    DW2_CARVE(object, sizeof(Bobj), 0x10);
#endif
    if (object != 0) {
        LinkBobjList(object);
        object->active = 1;
        object->flag = type == 100;
        result = object;
        object->type = type;
        object->count = 0;
        return result;
    }
    return 0;
}
