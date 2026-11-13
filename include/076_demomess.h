#ifndef DW2_076_DEMOMESS_H
#define DW2_076_DEMOMESS_H
/* demomess.c: demo-mode "DEMO" font sprites. */
typedef unsigned long long u_long64;

typedef struct DMesTexInfo {
    int x, y;                   /* 0x00 screen position */
    int u, v;                   /* 0x08 texel origin */
    int width, height;          /* 0x10 */
    int palette;                /* 0x18 */
    int flag;                   /* 0x1c */
} DMesTexInfo;

typedef struct DMesSprite {
    u_long64 head[6];
    u_long64 alpha;             /* 0x30 */
    u_long64 pad38[17];
    unsigned short x1, y1;      /* 0xc0 */
    int z1;                     /* 0xc4 */
    unsigned int pad_c8[2];
} DMesSprite;                   /* 208 bytes */

typedef struct DMesPacket {
    u_long64 vif[2];
    DMesSprite sprite[9];
} DMesPacket;                   /* 1888 bytes */

typedef struct DMesXY {
    int x, y;
} DMesXY;

typedef struct DMesClut {
    u_long64 words[4];
} DMesClut;

/* demomess.c statics */
extern int DMesCharaData[9];
extern DMesXY DMesXYPos[9];
extern int DMesTimer;
extern DMesPacket DMesPktFont[2];

extern DMesClut *gulClutData;
extern u_long64 sprt_tex0;
extern volatile int gScreenX, gScreenY, gResV_div;  /* volatile per route B (docs/PROCESS.md) */

extern void GSPRM_InitVif1Code(void *packet, int size);
extern void GSPRM_InitSprtPacket(void *sprite, u_long64 tex0, DMesTexInfo *info, int z);
#endif
