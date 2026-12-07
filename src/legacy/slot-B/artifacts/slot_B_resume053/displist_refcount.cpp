extern "C" {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a battle unit (its frame at 0x50): the ride pointer at 0xa0, hidden at 0x211; 16-byte entries as in SortDispList (slot_A181.cpp) */
typedef struct DisplayObject {unsigned char unknown[0x17];unsigned char extra_sort;unsigned char unknown1[__SIZEOF_POINTER__ == 8 ? 0x88 : 0x70];__INTPTR_TYPE__ field_88;unsigned char unknown2[__SIZEOF_POINTER__ == 8 ? 0x169 : 0x155];unsigned char overflow;} DisplayObject;
typedef struct DisplayListEntry {DisplayObject *object;int sort;unsigned char unknown[__SIZEOF_POINTER__ == 8 ? 4 : 8];} DisplayListEntry;
#else
typedef struct DisplayObject {unsigned char unknown[0x17];unsigned char extra_sort;unsigned char unknown1[0x70];int field_88;unsigned char unknown2[0x155];unsigned char overflow;} DisplayObject;
typedef struct DisplayListEntry {DisplayObject *object;int sort;unsigned char unknown[8];} DisplayListEntry;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "disp_slots.h"     /* PC: DISP_LIST entries in use, the pool's for a battle with more (EVERY UNIT DRAWN) */
extern DisplayListEntry gDispList[64];
#define gDispList DW2_DISP_LIST(DisplayListEntry, gDispList)
#else
#define DISP_LIST 64
extern DisplayListEntry gDispList[64];
#endif
extern int gDispListCnt;
static inline void Insert(DisplayListEntry*entries,int&count,DisplayObject*object,int sort){DisplayListEntry*entry=&entries[count];entry->object=object;entry->sort=sort;if(object->extra_sort&&!object->field_88)entry->sort=sort+5000;count++;}
void SetDispList(DisplayObject*object,int sort){if(gDispListCnt<DISP_LIST)Insert(gDispList,gDispListCnt,object,sort);else object->overflow=1;}
}