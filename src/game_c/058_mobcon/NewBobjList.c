#include "ee_macros.h"
#include "058_mobcon.h"

extern void *GetCobjHeap(int);
extern void LinkBobjList(Bobj *);

Bobj *NewBobjList(unsigned char type)
{
    Bobj *object = GetCobjHeap(sizeof(Bobj));
    Bobj *result = 0;

    if (object != 0) {
        LinkBobjList(object);
        object->active = 1;
        object->flag = type == 100;
        object->type = type;
        result = object;
        object->count = 0;
    }
    return result;
}
