/* dispunit.c: FreeDispBuffer */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct DispData { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char pad0[8]; void *dw2_p8[6]; char dw2_pad0_20[6]; signed char used; char pad27[9]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_3b0[3760]; void *dw2_p1260[2]; char dw2_pad27_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_1270[3760]; void *dw2_p2120[2]; char dw2_pad27_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_2130[24]; void *dw2_p2148; char dw2_pad27_214c[28]; void *dw2_p2168; char dw2_pad27_216c[28]; void *dw2_p2188; char dw2_pad27_218c[28]; void *dw2_p21a8; char dw2_pad27_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad27_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad27_21c4[28]; } DispData;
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
