/* dispunit.c: FreeDispBuffer */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
typedef struct DispData {
    char pad0[8];
    void *owner, *coord, *packet[2], *motion, *model;
    char pad20[6];
    signed char used;
    char pad27[9];
    Dw2DisplayTail tail;
} DispData;
DW2_DISPLAY_STRIDE(DispData, DispData);
DW2_DISPLAY_CHECK(DispDataUsed, DW2_DISPLAY_AT(DispData, used, 0x26, 0x3e));
#else
typedef struct DispData { char pad0[38]; signed char used; char pad27[0x21e0 - 39]; } DispData;
#endif
#include "disp_slots.h"
extern DispData *gDData;
extern void ClearDispModel(DispData *);
extern void FreeDispData(DispData *);
extern void free(void *);

void FreeDispBuffer(void)
{
    int i;
    DispData *data;

    i = DISP_SLOTS - 1;
    data = gDData + i;

    for (; i >= 0; i--) {
        if (data->used)
            ClearDispModel(data);
        data--;
    }
    data = gDData;
    for (i = DISP_SLOTS - 1; i >= 0; i--, data++) {
        FreeDispData(data);
    }
    free(gDData);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    dw2_disp_closed();
#endif
}
