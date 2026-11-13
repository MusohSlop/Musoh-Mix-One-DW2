#ifndef TIMEDISP_078_H
#define TIMEDISP_078_H
typedef unsigned long long u64;
struct TDspTex { int x, y, u, v, w, h, clut, flag; };
struct TDspClut { u64 clut; u64 pad[3]; };
struct TDspSprPkt {
    unsigned char pad[0xc0];
    short x, y;
    int z;
    unsigned char pad2[8];
};
struct TDspPkt {
    unsigned char vif[16];
    struct TDspSprPkt spr[8];
};
extern struct TDspPkt TDspPktFont[2];
extern int TDspCharaData[8];
extern int TDspMode;
extern int TDspTime;
extern volatile int gResV_div;
extern volatile int gScreenX, gScreenY;
extern struct TDspClut *gulClutData;
extern u64 sprt_tex0;
extern void GSPRM_InitVif1Code(void *, int);
extern void GSPRM_InitSprtPacket(void *, u64, struct TDspTex *, int);
#endif
