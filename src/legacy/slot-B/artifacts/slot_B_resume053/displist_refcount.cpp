#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" {
#include "dw2_disp_list.h"

void SetDispList(DisplayActor *actor, int distance)
{
    dw2_display_append(dw2_display_list(), actor, distance);
}
}
#else
extern "C" {
typedef struct DisplayObject {unsigned char unknown[0x17];unsigned char extra_sort;unsigned char unknown1[0x70];int field_88;unsigned char unknown2[0x155];unsigned char overflow;} DisplayObject;
typedef struct DisplayListEntry {DisplayObject *object;int sort;unsigned char unknown[8];} DisplayListEntry;
#define DISP_LIST 64
extern DisplayListEntry gDispList[64];
extern int gDispListCnt;
static inline void Insert(DisplayListEntry*entries,int&count,DisplayObject*object,int sort){DisplayListEntry*entry=&entries[count];entry->object=object;entry->sort=sort;if(object->extra_sort&&!object->field_88)entry->sort=sort+5000;count++;}
void SetDispList(DisplayObject*object,int sort){if(gDispListCnt<DISP_LIST)Insert(gDispList,gDispListCnt,object,sort);else object->overflow=1;}
}
#endif
