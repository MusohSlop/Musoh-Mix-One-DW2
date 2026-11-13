#ifndef DW2_071_GAGEDISP_H
#define DW2_071_GAGEDISP_H
/* gagedisp.c: player / enemy gauge display. Layouts follow the exact GDISP_InitPlayer (legacy slot_E291). */
typedef unsigned long long u64;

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
    char pad5b[4];
    unsigned short u1, v1;      /* 0xb8 */
    char pad6[4];
    unsigned short x1, y1;      /* 0xc0 */
    char pad6b[12];
} Sprite;

/* Enemy gauge packet (0x10c0 bytes). */
typedef struct EnemyPacket {
    char header[16];
    Sprite sprites[17];     /* 0x10 */
    char name[256];         /* 0xde0 */
    char corps[256];        /* 0xee0 */
    char gage[224];         /* 0xfe0 */
} EnemyPacket;

/* Unit record (0x250 bytes). */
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

/* Unit group (0x14e0 bytes). */
typedef struct GdGroup {
    GdUnit units[9];
    char pad14d0[2];
    short side;                 /* 0x14d2 */
    char pad14d4[12];
} GdGroup;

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
    GdUnit *player;             /* 0x3e30 */
    char pad3e34[8];
    int side;                   /* 0x3e3c */
} GdMainData;

typedef struct GdGroupName {
    char pad0[10];
    unsigned char name;         /* 0x0a */
} GdGroupName;

typedef struct GdGroupEntry {
    char pad0[0x4c];
    GdGroupName *info;          /* 0x4c */
} GdGroupEntry;

typedef struct GdGroupInfo {
    GdGroupEntry entry[255];
    char pad[0x4fb0 - 255 * 0x50];
} GdGroupInfo;

extern u64 (*gulClutData)[4], sprt_tex0;
extern volatile int gScreenX;      /* route B volatile (PROCESS.md 3) */
extern void GSPRM_InitVif1Code(void *, int);
extern void GSPRM_InitSprtPacket(void *, u64, void *, int);
extern void GSPRM_InitGourPacket(void *packet, void *xy, int z, void *color);
extern void MKNJ_SetCharaName(void *, int, int, int, int, int, int);

static __inline__ u64 gdisp_texture_word(int palette)
{
    return (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[palette + 80][0] >> 6) << 37);
}

#endif
