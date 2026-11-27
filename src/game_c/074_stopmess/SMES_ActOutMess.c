#include "region.h"
/* Europe: PAL screen is 512 lines, the message band sits 32 lines lower (the hide band 32 taller). */
#if DW2_REGION >= DW2_REGION_EU
#define SMES_Y(n) ((n) + 32)
#else
#define SMES_Y(n) (n)
#endif
/* stopmess.c: SMES_ActOutMess */
extern int SMES_Timer, SMES_Type;
extern int SMES_LineXY[2][2], SMES_LineWH[2], SMES_LineCol[4];
extern int SMES_BaseXY[2], SMES_BaseWH[2], SMES_BaseCol[4];
extern int SMES_HideXY[2][2], SMES_HideWH[2], SMES_HideCol[4];
extern int SMES_FontXY[2], SMES_FontWH[2], SMES_FontCol[4];

void SMES_ActOutMess(void)
{
    int t, c, a;

    if (SMES_Timer >= 0 && SMES_Timer <= 64) {
        t = SMES_Timer;
        SMES_HideWH[0] = 640;
        c = t * 2;
        SMES_HideXY[1][0] = 0;
        SMES_HideWH[1] = SMES_Y(160);
        SMES_HideXY[1][1] = SMES_Y(288);
        SMES_HideCol[3] = c <= 128 ? c : 128;
        SMES_HideCol[1] = 255;
        SMES_HideXY[0][0] = 0;
        SMES_HideXY[0][1] = 0;
        SMES_HideCol[0] = 255;
        SMES_HideCol[2] = 255;
        if (SMES_Type == 1) {
            c += t;
            a = t;
        } else {
            a = c + t;
        }
        SMES_BaseWH[1] = 128;
        SMES_BaseXY[1] = SMES_Y(160);
        SMES_BaseCol[0] = c;
        SMES_BaseCol[1] = c;
        SMES_BaseCol[2] = c;
        SMES_BaseXY[0] = 0;
        SMES_BaseCol[3] = a+64 <= 255 ? a+64 : 255;
        SMES_BaseWH[0] = 640;
    }
    if (SMES_Timer >= 64 && SMES_Timer <= 72) {
        SMES_FontCol[1] = 128;
        t = 72 - SMES_Timer;
        c = (SMES_Timer - 64) * 64;
        a = t * 16;
        SMES_FontWH[0] = a ? c + 384 : 0;
        SMES_FontXY[0] = 128 - c / 2;
        SMES_FontCol[3] = a;
        SMES_FontXY[1] = SMES_Y(176);
        SMES_FontWH[1] = 96;
        SMES_FontCol[0] = 128;
        SMES_FontCol[2] = 128;
    }
    if (SMES_Timer >= 72 && SMES_Timer <= 88) {
        int line_top, line_bottom;

        t = 88 - SMES_Timer;
        c = t * 4;
        SMES_LineWH[0] = 640;
        line_top = SMES_Y(223) - c;
        SMES_LineXY[0][0] = 0;
        line_bottom = SMES_Y(223) + c;
        c = t * 8;
        SMES_LineXY[1][0] = 0;
        SMES_LineXY[0][1] = line_top;
        SMES_LineCol[3] = 128;
#if DW2_REGION >= DW2_REGION_EU
        SMES_LineWH[1] = 2;
#endif
        SMES_LineCol[0] = 255;
        SMES_LineXY[1][1] = line_bottom;
#if DW2_REGION < DW2_REGION_EU
        SMES_LineWH[1] = 2;
#endif
        SMES_LineCol[1] = 255;
        SMES_LineCol[2] = 255;
        if (SMES_Type == 1) {
            SMES_BaseWH[1] = c;
            SMES_BaseCol[0] = 255;
            SMES_BaseXY[1] = SMES_Y(224) - c / 2;
            SMES_BaseCol[1] = 255;
            SMES_BaseXY[0] = 0;
            SMES_BaseCol[2] = 255;
            SMES_BaseWH[0] = 640;
            SMES_BaseCol[3] = 128;
        } else {
            SMES_BaseWH[1] = c;
            SMES_BaseCol[1] = 128;
            SMES_BaseXY[1] = SMES_Y(224) - c / 2;
            SMES_BaseCol[0] = 128;
            SMES_BaseXY[0] = 0;
            SMES_BaseCol[2] = 128;
            SMES_BaseWH[0] = 640;
            SMES_BaseCol[3] = 255;
        }
        t = SMES_Timer - 72;
        c = t * 4;
        SMES_HideXY[1][0] = 0;
        SMES_HideWH[0] = 640;
        SMES_HideWH[1] = c + SMES_Y(160);
        SMES_HideXY[1][1] = SMES_Y(288) - c;
        SMES_HideCol[3] = 128;
        SMES_HideXY[0][0] = 0;
        SMES_HideCol[1] = 255;
        SMES_HideXY[0][1] = 0;
        SMES_HideCol[0] = 255;
        SMES_HideCol[2] = 255;
    }
    if (SMES_Timer >= 88 && SMES_Timer <= 96) {
        int line_left;

        t = 96 - SMES_Timer;
        SMES_LineXY[0][1] = SMES_Y(223);
        c = t * 80;
        line_left = 320 - c / 2;
        SMES_LineXY[0][0] = line_left;
        SMES_LineXY[1][0] = line_left;
        SMES_LineXY[1][1] = SMES_Y(223);
        a = t * 16;
        SMES_LineCol[3] = a;
        SMES_LineWH[1] = 2;
        SMES_LineCol[0] = 255;
        SMES_LineCol[1] = 255;
        SMES_LineCol[2] = 255;
        SMES_LineWH[0] = c;
    }
}
