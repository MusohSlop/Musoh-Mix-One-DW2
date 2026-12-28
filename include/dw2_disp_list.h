#ifndef DW2_DISP_LIST_H
#define DW2_DISP_LIST_H
/* Native display list shared by InitDispList, SetDispList and SortDispList.
   A unit owns a motion frame at +0x50. Its display slot and mount are the
   frame's ride and rider pointers (021_frame.h). Only the slot is an array
   element here, so its stride must include both model buffers. */
#include "disp_slots.h"

typedef struct DisplayModel DisplayModel;

typedef struct DisplayActor {
    unsigned char prefix[0x17];
    unsigned char extra_sort;
    unsigned char to_model[__SIZEOF_POINTER__ == 8 ? 0x98 - 0x18 : 0x84 - 0x18];
    DisplayModel *model;
    void *mount;
    unsigned char to_active[__SIZEOF_POINTER__ == 8 ? 0x210 - 0xa8 : 0x1e0 - 0x8c];
    unsigned char active, overflow;
} DisplayActor;

struct DisplayModel {
    unsigned char hits[8];
    DisplayActor *actor;
    void *coord, *packet[2], *motion, *data;
    unsigned char to_active[6];
    signed char active;
    unsigned char to_distance[7];
    short distance;
    unsigned char buffers[__SIZEOF_POINTER__ == 8 ? 0x2250 - 0x48 : 0x21e0 - 0x30];
};

typedef struct __attribute__((aligned(16))) DisplayEntry {
    DisplayActor *actor;
    int distance;
} DisplayEntry;

/* These views share storage with other translation units on both PC ABIs. */
typedef char DisplayEntryStride[sizeof(DisplayEntry) == 16 ? 1 : -1];
typedef char DisplayModelStride[sizeof(DisplayModel) == (__SIZEOF_POINTER__ == 8 ? 0x2250 : 0x21e0) ? 1 : -1];
typedef char DisplayActiveOffset[__builtin_offsetof(DisplayActor, active) ==
                                (__SIZEOF_POINTER__ == 8 ? 0x210 : 0x1e0) ? 1 : -1];

extern DisplayEntry gDispList[64];
extern int gDispListCnt;

static inline DisplayEntry *dw2_display_list(void)
{
    return DW2_DISP_LIST(DisplayEntry, gDispList);
}

/* New arrivals and residents must get the same distance penalty. */
static inline void dw2_display_append(DisplayEntry *list, DisplayActor *actor, int distance)
{
    if (gDispListCnt >= DISP_LIST) {
        actor->overflow = 1;
        return;
    }
    if (actor->extra_sort && !actor->mount)
        distance += 5000;
    list[gDispListCnt].actor = actor;
    list[gDispListCnt].distance = distance;
    ++gDispListCnt;
}
#endif
