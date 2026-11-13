/* stopmess.c: SMES_ActInMess */
extern int SMES_Timer;
extern int SMES_LineXY[4], SMES_LineWH[2], SMES_LineCol[4];
extern int SMES_BaseXY[2], SMES_BaseWH[2], SMES_BaseCol[4];
extern int SMES_FontXY[2], SMES_FontWH[2], SMES_FontCol[4];

void SMES_ActInMess(void)
{
    int t, w, a;

    if (SMES_Timer >= 0 && SMES_Timer <= 8) {
        t = SMES_Timer;
        w = t * 80;
        a = t * 16;
        SMES_LineXY[1] = 223;
        SMES_LineCol[1] = 255;
        SMES_LineXY[0] = 320 - w / 2;
        SMES_LineXY[2] = 320 - w / 2;
        SMES_LineCol[3] = a;
        SMES_LineWH[1] = 2;
        SMES_LineCol[0] = 255;
        SMES_LineWH[0] = w;
        SMES_LineXY[3] = 223;
        SMES_LineCol[2] = 255;
    }
    if (SMES_Timer >= 8 && SMES_Timer <= 24) {
        t = SMES_Timer - 8;
        w = t * 4;
        SMES_LineCol[1] = 255;
        SMES_BaseCol[3] = 64;
        SMES_LineXY[3] = 223 + w;
        SMES_LineXY[0] = 0;
        SMES_LineXY[1] = 223 - w;
        SMES_LineCol[3] = 128;
        SMES_LineWH[1] = 2;
        SMES_LineCol[0] = 255;
        w = t * 8;
        SMES_BaseWH[1] = w;
        SMES_BaseCol[1] = 0;
        SMES_BaseXY[1] = 224 - w / 2;
        SMES_BaseCol[0] = 0;
        SMES_LineWH[0] = 640;
        SMES_BaseWH[0] = 640;
        SMES_LineXY[2] = 0;
        SMES_LineCol[2] = 255;
        SMES_BaseCol[2] = 0;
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
        SMES_FontXY[1] = 176;
        SMES_FontWH[1] = 96;
        SMES_FontCol[0] = 128;
        SMES_FontCol[2] = 128;
    }
}
