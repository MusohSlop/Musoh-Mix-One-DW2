#ifndef DW2_068_STGCLEAR_H
#define DW2_068_STGCLEAR_H
/* Shared declarations for /home/asuzuki/act3/sc/stgclear.c (TU 068). */

/* volatile: written asynchronously by main_callback (0x200c40), the VBlank handler installed
 * with AddIntcHandler(2, main_callback, 0) at 0x201188 (as in include/081_title.h). */
extern volatile unsigned long pad_data, pad_tr;

#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define STG_XY_W 8              /* shorts in one cl*_mj_xy text rectangle (g_set_font_moji3, g_kPutNum3) */
#define STG_STNAME_ARG 1        /* last g_set_font_moji3 argument of the two stage-name lines (stgclear0_init) */
#define STG_PUT_TYPE(type) ((void)0) /* the US has no KWindowPutType */
#define STG_PAD_NEXT 0x4000     /* pad_tr bit that pages StageClear on (cross/circle swap) */
#define STG_RESULT_EXPLAIN7 7   /* maindata.result that shows stgclear_explain[7] */
#define STG_CARD_WAIT 120       /* frames the memory card result stays up */
#define STG_SAVE_ASK "Will you Save?"
#else
#define STG_XY_W 6
#define STG_STNAME_ARG 0
#define STG_PUT_TYPE(type) KWindowPutType(type)
#define STG_PAD_NEXT 0x2000
#define STG_RESULT_EXPLAIN7 6
#define STG_CARD_WAIT 60
#define STG_SAVE_ASK "\x82\x72\x82\x60\x82\x75\x82\x64\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48"
#endif

#endif
