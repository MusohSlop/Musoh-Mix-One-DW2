#include "region.h"
/* Europe: PAL screen is 512 lines, the message band sits 32 lines lower (the hide band 32 taller). */
#if DW2_REGION >= DW2_REGION_EU
#define SMES_Y(n) ((n) + 32)
#else
#define SMES_Y(n) (n)
#endif
/* stopmess.c: SMES_ActInMess */
extern int SMES_Timer;
extern int SMES_LineXY[2][2], SMES_LineWH[2], SMES_LineCol[4];
extern int SMES_BaseXY[2], SMES_BaseWH[2], SMES_BaseCol[4];
extern int SMES_FontXY[2], SMES_FontWH[2], SMES_FontCol[4];

void SMES_ActInMess(void)
{
    int t, w, a;

    if (SMES_Timer >= 0 && SMES_Timer <= 8) {
        t = SMES_Timer;
        w = t * 80;
        a = t * 16;
        SMES_LineXY[0][1] = SMES_Y(223);
        SMES_LineCol[1] = 255;
        SMES_LineXY[0][0] = 320 - w / 2;
        SMES_LineXY[1][0] = 320 - w / 2;
#if DW2_REGION >= DW2_REGION_EU
        SMES_LineXY[1][1] = SMES_Y(223);
#endif
        SMES_LineCol[3] = a;
        SMES_LineWH[1] = 2;
        SMES_LineCol[0] = 255;
        SMES_LineWH[0] = w;
#if DW2_REGION < DW2_REGION_EU
        SMES_LineXY[1][1] = SMES_Y(223);
#endif
        SMES_LineCol[2] = 255;
    }
    if (SMES_Timer >= 8 && SMES_Timer <= 24) {
        int line_top, line_bottom;

        t = SMES_Timer - 8;
        w = t * 4;
        line_top = SMES_Y(223) - w;
        line_bottom = SMES_Y(223) + w;
        SMES_LineWH[0] = 640;
        SMES_LineXY[1][0] = 0;
        SMES_LineXY[0][0] = 0;
        SMES_LineXY[0][1] = line_top;
        SMES_LineCol[3] = 128;
        SMES_LineWH[1] = 2;
        SMES_LineCol[1] = 255;
        SMES_LineCol[0] = 255;
        SMES_LineXY[1][1] = line_bottom;
        w = t * 8;
        SMES_BaseWH[1] = w;
        SMES_BaseCol[1] = 0;
        SMES_BaseXY[1] = SMES_Y(224) - w / 2;
        SMES_BaseCol[0] = 0;
        SMES_LineCol[2] = 255;
        SMES_BaseCol[2] = 0;
        SMES_BaseWH[0] = 640;
        SMES_BaseCol[3] = 64;
        SMES_BaseXY[0] = 0;
    }
    if (SMES_Timer >= 24 && SMES_Timer <= 32) {
        a = (SMES_Timer - 24) * 16;
        t = 32 - SMES_Timer;
        w = t * 64;
        SMES_FontCol[1] = 128;
        SMES_FontWH[0] = a ? w + 384 : 0;
        SMES_FontXY[0] = 128 - w / 2;
        SMES_FontCol[3] = a;
        SMES_FontXY[1] = SMES_Y(176);
        SMES_FontWH[1] = 96;
        SMES_FontCol[0] = 128;
        SMES_FontCol[2] = 128;
    }
}
