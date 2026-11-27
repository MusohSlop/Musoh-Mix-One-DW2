#ifndef DW2_072_MAINKNJ_H
#define DW2_072_MAINKNJ_H
#include "region.h"
/* mainknj.c: kanji name plates drawn over characters (24x24 glyph cells, 42 per texture row). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | ((u64)(tbw) << 14) | \
     ((u64)(psm) << 20) | ((u64)(tw) << 26) | \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | \
     ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | \
     ((u64)(csa) << 56) | ((u64)(cld) << 61))

typedef struct MknjTex {
    u8 flag;
    u8 width;           /* glyphs */
    u16 code;           /* first glyph cell */
} MknjTex;

typedef struct MknjTexInfo {
    int x, y;           /* screen position */
    int u, v;           /* texel origin */
    int w, h;
    int pad[2];
} MknjTexInfo;

typedef struct MknjColor {
    u32 rgba[16];
} MknjColor;

extern u64 *gulTexData;
extern u64 *gulClutData;
extern MknjTex MKNJ_Tex[256];
/* US (SLUS_200.79): plates are printed from an ASCII atlas, so the VIF packet per plate grows
   (68 -> 166 qwords, 1104 -> 2672 bytes, HP sprites from 272 -> 1840) and KPutsReStart takes no cursor. */
#if DW2_REGION == DW2_REGION_DE /* Germany: 22 name cells (7 more 112-byte letters) */
#define MKNJ_PLATE_QWC 215
#define MKNJ_PLATE_SIZE 3456
#define MKNJ_PLATE_HP 2624
#define MKNJ_NAME_CELLS 22
#elif DW2_REGION == DW2_REGION_FR /* France: 21 name cells (6 more 112-byte letters) */
#define MKNJ_PLATE_QWC 208
#define MKNJ_PLATE_SIZE 3344
#define MKNJ_PLATE_HP 2512
#define MKNJ_NAME_CELLS 21
#elif DW2_REGION >= DW2_REGION_US
#define MKNJ_NAME_CELLS 15
#define MKNJ_PLATE_QWC 166
#define MKNJ_PLATE_SIZE 2672
#define MKNJ_PLATE_HP 1840
#else
#define MKNJ_PLATE_QWC 68
#define MKNJ_PLATE_SIZE 1104
#define MKNJ_PLATE_HP 272
#endif

extern MknjTexInfo MKNJ_NameTexInfo;   /* static in the original file */
extern MknjColor MKNJ_NameColor[3];    /* static in the original file */

extern void *GSPRM_InitGourTexPacket(void *packet, u64 tex0, MknjTexInfo *info, int z, MknjColor *color);

#endif
