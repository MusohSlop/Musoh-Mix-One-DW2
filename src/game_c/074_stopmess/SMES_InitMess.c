/* stopmess.c: SMES_InitMess */
typedef unsigned long long u64;

typedef struct TilePacket {
    unsigned char data[176];
} TilePacket;
typedef struct SprtPacket {
    unsigned char data[208];
} SprtPacket;
typedef struct SMesPacket {
    unsigned char vif[16];
    TilePacket base;            /* 0x010 */
    TilePacket hide[2];         /* 0x0c0 */
    SprtPacket font[2];         /* 0x220 */
    TilePacket line[2];         /* 0x3c0 */
} SMesPacket;

typedef struct FontTexInfo {
    unsigned char data[32];
} FontTexInfo;

extern int SMES_Type, SMES_Action, SMES_Timer;
extern SMesPacket SMMesPkt[2];
extern int SMES_BaseXY[2], SMES_BaseWH[2], SMES_BaseCol[4];
extern int SMES_HideXY[2][2], SMES_HideWH[2], SMES_HideCol[4];
extern int SMES_LineXY[2][2], SMES_LineWH[2], SMES_LineCol[4];
extern u64 SMES_Tex0[2];
extern FontTexInfo SMesFontTexInfo[2];
extern void change_gulbufdata(int mode);
extern void SMES_ReadMessData(void);
extern void GSPRM_InitVif1Code(void *packet, int qwc);
extern void GSPRM_InitTilePacket(void *packet, int *xy, int z, int *wh, int *col);
extern void GSPRM_InitSprtPacket(void *packet, u64 tex0, FontTexInfo *info, int z);

#define SMES_ALPHA(a) (((u64)128 << 32) | (a))

void SMES_InitMess(void)
{
    int i, j;
    SMesPacket *p;
    TilePacket *tile, *hide, *line;
    SprtPacket *sprt;

    change_gulbufdata(1);
    SMES_ReadMessData();
    SMES_Type = 0;
    SMES_Action = 0;
    SMES_Timer = 0;
    for (i = 0; i < 2; i++) {
        p = &SMMesPkt[i];
        GSPRM_InitVif1Code(p, 81);
        hide = p->hide;
        tile = &p->base;
        GSPRM_InitTilePacket(tile, SMES_BaseXY, 0xffff, SMES_BaseWH, SMES_BaseCol);
        *(u64 *)&tile->data[48] = SMES_ALPHA(0x44);
        for (j = 0; j < 2; j++, hide++) {
            GSPRM_InitTilePacket(hide, SMES_HideXY[j], 0xffff, SMES_HideWH, SMES_HideCol);
            *(u64 *)&hide->data[48] = SMES_ALPHA(0x42);
        }
        for (j = 0; j < 2; j++) {
            sprt = &p->font[j];
            GSPRM_InitSprtPacket(sprt, SMES_Tex0[j], &SMesFontTexInfo[j], 0xffff);
            *(u64 *)&sprt->data[48] = SMES_ALPHA(0x48);
        }
        for (j = 0; j < 2; j++) {
            line = &p->line[j];
            GSPRM_InitTilePacket(line, SMES_LineXY[j], 0xffff, SMES_LineWH, SMES_LineCol);
            *(u64 *)&line->data[48] = SMES_ALPHA(0x48);
        }
    }
}
