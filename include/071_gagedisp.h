#ifndef DW2_071_GAGEDISP_H
#define DW2_071_GAGEDISP_H
/* gagedisp.c: player / enemy gauge display. Layouts follow the exact GDISP_InitPlayer (legacy slot_E291). */
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"                /* DW2_MAIN_UNIT: maindata's word at 0x3e30 */
#endif
typedef unsigned long long u64;

/* Region layout of the enemy gauge (US: 16 sprites, 0xf00-byte ASCII text packets, morale pips from sprite 8,
   MKNJ_SetCharaName / MKNJ_ChgCharaName take a glyph width and height). */
#if DW2_REGION >= DW2_REGION_US
#define GD_EN_SPRITES 16
#if DW2_REGION == DW2_REGION_DE
#define GD_EN_TEXT 0x1600
#elif DW2_REGION == DW2_REGION_FR
#define GD_EN_TEXT 0x1500
#else
#define GD_EN_TEXT 0xf00
#endif
#define GD_EN_MORALE0 8
#define GD_EN_MORALE_X 222
#define GD_EN_NAME_SET 16, 28           /* MKNJ_SetCharaName glyph args */
#define GD_EN_CORPS_SET 16, 16
#define GD_EN_NAME_CHG 72, 16, 28       /* MKNJ_ChgCharaName position/glyph args */
#define GD_EN_CORPS_CHG 72, 9, 16
#define GD_MKNJ_SET_PARAMS void *, int, int, int, int, int, int, int
#define GD_MKNJ_CHG_PARAMS void *, int, int, int, int, int
#else
#define GD_EN_SPRITES 17
#define GD_EN_TEXT 256
#define GD_EN_MORALE0 9
#define GD_EN_MORALE_X 154
#define GD_EN_NAME_SET 24
#define GD_EN_CORPS_SET 16
#define GD_EN_NAME_CHG 72, 24
#define GD_EN_CORPS_CHG 72, 16
#define GD_MKNJ_SET_PARAMS void *, int, int, int, int, int, int
#define GD_MKNJ_CHG_PARAMS void *, int, int, int, int
#endif

typedef struct TextureInfo {
    int x, y, u, v, width, height, palette, other;
} TextureInfo;

/* Sprite packet (0xd0 bytes). */
typedef struct Sprite {
    char pad[32];
    u64 clamp;          /* 0x20 */
    char pad2[8];
    u64 alpha;          /* 0x30 */
    char pad3[88];
    u64 tex0;           /* 0x90 */
    char pad4[8];
    u64 color;          /* 0xa0 */
    unsigned short u0, v0;      /* 0xa8 */
    char pad5[4];
    unsigned short x0, y0;      /* 0xb0 */
    unsigned int z0;            /* 0xb4 */
    unsigned short u1, v1;      /* 0xb8 */
    char pad6[4];
    unsigned short x1, y1;      /* 0xc0 */
    unsigned int z1;            /* 0xc4 */
    char pad6b[8];
} Sprite;

/* Enemy gauge packet (JP 0x10c0 bytes, US 0x2bf0). */
typedef struct EnemyPacket {
    char header[16];
    Sprite sprites[GD_EN_SPRITES];  /* 0x10 */
    char name[GD_EN_TEXT];          /* JP 0xde0, US 0xd10 */
    char corps[GD_EN_TEXT];         /* JP 0xee0, US 0x1c10 */
    char gage[224];                 /* JP 0xfe0, US 0x2b10 */
} EnemyPacket;

/* Unit record (0x250 bytes). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct GdUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad0[8];
    signed char x, y;           /* 0x08 */
    char pad0a[2];
    short life;                 /* 0x0c */
    short life_back;            /* 0x0e */
    short max;                  /* 0x10 */
    char pad12[2];
    unsigned char unit_id;      /* 0x14 */
    unsigned char team;         /* 0x15 */
    char pad16[2];
    unsigned char index;        /* 0x18 */
    unsigned char group;        /* 0x19 */
    char pad1a;
    unsigned char group_id;     /* 0x1b */
    char pad1c;
    unsigned char active;       /* 0x1d */
    char pad1e[7];
    unsigned char name;         /* 0x25 */
    unsigned char model;        /* 0x26 */
    char pad27[2];
    unsigned char team_id;      /* 0x29 */
    char pad2a[0x23];
    unsigned char corps;        /* 0x4d */
    char pad4e[34]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; char dw2_pad4e_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad4e_90[128]; void *dw2_p110[3]; char dw2_dw2_pad4e_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_pad4e_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad4e_1a0[92]; void *dw2_p1fc; char dw2_pad4e_200[28]; void *dw2_p21c; char dw2_pad4e_220[48];
} GdUnit;
#else
typedef struct GdUnit {
    char pad0[8];
    signed char x, y;           /* 0x08 */
    char pad0a[2];
    short life;                 /* 0x0c */
    short life_back;            /* 0x0e */
    short max;                  /* 0x10 */
    char pad12[2];
    unsigned char unit_id;      /* 0x14 */
    unsigned char team;         /* 0x15 */
    char pad16[2];
    unsigned char index;        /* 0x18 */
    unsigned char group;        /* 0x19 */
    char pad1a;
    unsigned char group_id;     /* 0x1b */
    char pad1c;
    unsigned char active;       /* 0x1d */
    char pad1e[7];
    unsigned char name;         /* 0x25 */
    unsigned char model;        /* 0x26 */
    char pad27[2];
    unsigned char team_id;      /* 0x29 */
    char pad2a[0x23];
    unsigned char corps;        /* 0x4d */
    char pad4e[0x250 - 0x4e];
} GdUnit;
#endif

/* Unit group (0x14e0 bytes). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct GdGroup { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    GdUnit units[9];
    char pad14d0[2];
    short side;                 /* 0x14d2 */
    char pad14d4[8]; void *dw2_p14dc;
} GdGroup;
#else
typedef struct GdGroup {
    GdUnit units[9];
    char pad14d0[2];
    short side;                 /* 0x14d2 */
    char pad14d4[12];
} GdGroup;
#endif

typedef struct GdCorps {
    char pad0[0x258];
    int leader;                 /* 0x258 */
    char pad25c[0x14];
    short morale;               /* 0x270 */
    char pad272[0x290 - 0x272];
} GdCorps;

typedef struct GdMainData {
    GdCorps corps[2][12];
    char pad3d80[0x3e30 - 0x3d80];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int dw2_player_off;         /* 0x3e30: the player's unit, its offset from unit_group (DW2_MAIN_UNIT) */
#else
    GdUnit *player;             /* 0x3e30 */
#endif
    char pad3e34[8];
    int side;                   /* 0x3e3c */
} GdMainData;

typedef struct GdGroupName {
    char pad0[10];
    unsigned char name;         /* 0x0a */
} GdGroupName;

typedef struct GdGroupEntry {
    char pad0[0x4c];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(GdGroupName) info;          /* 0x4c */
#else
    GdGroupName *info;          /* 0x4c */
#endif
} GdGroupEntry;

typedef struct GdGroupInfo {
    GdGroupEntry entry[255];
    char pad[0x4fb0 - 255 * 0x50];
} GdGroupInfo;

extern u64 (*gulClutData)[4], sprt_tex0;
extern volatile int gScreenX;      /* route B volatile (PROCESS.md 3) */
extern volatile int gScreenY, gResV_div;  /* FAKEMATCH: route B volatile, declared so in 003_system.h */
extern void GSPRM_InitVif1Code(void *, int);
extern void GSPRM_InitSprtPacket(void *, u64, void *, int);
extern void GSPRM_InitGourPacket(void *packet, void *xy, int z, void *color);
extern void MKNJ_SetCharaName(GD_MKNJ_SET_PARAMS);

static __inline__ u64 gdisp_texture_word(int palette)
{
    return (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[palette + 80][0] >> 6) << 37);
}

#endif
