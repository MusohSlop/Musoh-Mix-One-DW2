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
    unsigned short u0, v0;
    char pad5[12];
    unsigned short u1, v1;
    char pad6[20];
} Sprite;

/* Enemy gauge packet (0x10c0 bytes). */
typedef struct EnemyPacket {
    char header[16];
    Sprite sprites[17];     /* 0x10 */
    char name[256];         /* 0xde0 */
    char corps[256];        /* 0xee0 */
    char gage[224];         /* 0xfe0 */
} EnemyPacket;

extern u64 (*gulClutData)[4], sprt_tex0;
extern void GSPRM_InitVif1Code(void *, int);
extern void GSPRM_InitSprtPacket(void *, u64, void *, int);
extern void GSPRM_InitGourPacket(void *packet, void *xy, int z, void *color);
extern void MKNJ_SetCharaName(void *, int, int, int, int, int, int);

static __inline__ u64 gdisp_texture_word(int palette)
{
    return (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[palette + 80][0] >> 6) << 37);
}

#endif
