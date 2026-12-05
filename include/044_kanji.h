#ifndef DW2_044_KANJI_H
#define DW2_044_KANJI_H
/* Shared declarations for /home/asuzuki/act3/sc/kanji.c (TU 044). */

/* Kanji print context (global kc); only the fields used by this TU's new units. */
typedef unsigned long long u64;

/* Sprite animation control (0x28 bytes). */
typedef struct SpAnim {
    int active;                 /* 0x00 */
    int mode;                   /* 0x04 */
    int from_x;                 /* 0x08 */
    int to_x;                   /* 0x0c */
    int from_y;                 /* 0x10 */
    int to_y;                   /* 0x14 */
    int pad18;
    int step;                   /* 0x1c */
    int time;                   /* 0x20 */
    int counter;                /* 0x24 */
} SpAnim;

#include "region.h"
/* Region layout of kc. The US build (SLUS_200.79) has a larger front area (window fields at 0x271e0
   instead of 0x12de0), a different window block (x/y before the size, no put_type, cols/rows,
   last_x/last_y, sub_table or table_max; a separate glyph height), 512 strings and sprites instead
   of 256, and a smaller area before sp_enabled. */
#if DW2_REGION >= DW2_REGION_EU
/* Europe (SLES_500.57): window block at 0x48de0 (US + 0x21c00), 1024 sprites (sprite[] at 0x49a68,
   KMakeSp sltiu 1024), gap before the seat fades 0x780 larger than the US one. */
#define KC_FRONT      0x48de0
#define KC_STRINGS    512
#define KC_ENTRIES    128
#define KC_SPRITES    1024
#define KC_SPRITE_END 0x51a68
#define KC_SP_ENABLED 0x52b1c
#define KC_SEAT_FADES 0x52a7c
#elif DW2_REGION >= DW2_REGION_US
#define KC_FRONT      0x271e0
#define KC_STRINGS    512
#define KC_ENTRIES    128   /* KMakeSp US: 24-byte entries at 0x27268 */
#define KC_SPRITES    544   /* KMakeSp US: 32-byte sprites at 0x27e68 */
#define KC_SPRITE_END 0x2c268
#define KC_SP_ENABLED 0x2cb9c
#define KC_SEAT_FADES 0x2cafc   /* four 40-byte seat fades before sp_enabled */
#else
#define KC_STRINGS    256
#define KC_ENTRIES    256
#define KC_SPRITES    256
#define KC_SPRITE_END 0x15680
#define KC_SP_ENABLED 0x176c4
#define KC_SEAT_FADES 0x17624
#endif

typedef struct KanjiContext {
#if DW2_REGION >= DW2_REGION_US
    unsigned char unknown_0[KC_FRONT];
    unsigned int put_mode;      /* 0x271e0 (no put_type in the US) */
    unsigned int centering;     /* 0x271e4 */
    unsigned int cursor_x;      /* 0x271e8 */
    unsigned int cursor_y;      /* 0x271ec */
    int x;                      /* 0x271f0: window position, before the size in the US */
    int y;                      /* 0x271f4 */
    unsigned int win_w;         /* 0x271f8 (no cols/rows in the US) */
    int win_h;                  /* 0x271fc (signed in the US: KPutsSeat divides it signed) */
    int offset_x;               /* 0x27200: absolute pen position in the US */
    int offset_y;               /* 0x27204 */
    unsigned int main_color;    /* 0x27208 */
    unsigned int back_color;    /* 0x2720c */
    unsigned int frame_color;   /* 0x27210 */
    unsigned int moji_w;        /* 0x27214 */
    unsigned int glyph_h;       /* 0x27218: glyph height (KWindowMojiSize), US only */
    unsigned int moji_h;        /* 0x2721c: line pitch (KWindowSetRetwy) */
    int field_12e34;            /* 0x27220 (no last_x/last_y/sub_table/table_max in the US) */
    unsigned short loop_id;     /* 0x27224 */
    unsigned short loop_mode;   /* 0x27226 */
#else
    unsigned char unknown_0[0x12de0];
    unsigned int put_type;      /* 0x12de0 */
    unsigned int put_mode;      /* 0x12de4 */
    unsigned int centering;     /* 0x12de8 */
    unsigned int cursor_x;      /* 0x12dec */
    unsigned int cursor_y;      /* 0x12df0 */
    unsigned int win_w;         /* 0x12df4 */
    unsigned int win_h;         /* 0x12df8 */
    unsigned int cols;          /* 0x12dfc */
    unsigned int rows;          /* 0x12e00 */
    int offset_x;               /* 0x12e04 */
    int offset_y;               /* 0x12e08 */
    unsigned int main_color;    /* 0x12e0c */
    unsigned int back_color;    /* 0x12e10 */
    unsigned int frame_color;   /* 0x12e14 */
    unsigned int moji_w;        /* 0x12e18 */
    unsigned int moji_h;        /* 0x12e1c */
    int last_x;                 /* 0x12e20 */
    int last_y;                 /* 0x12e24 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    unsigned int sub_table;     /* 0x12e28 (PC 64-bit: a 4-byte word, the first glyph cell KPutsStbSet stores: 0 or 11) */
#else
    void *sub_table;            /* 0x12e28 */
#endif
    int x;                      /* 0x12e2c */
    int y;                      /* 0x12e30 */
    int field_12e34;            /* 0x12e34 */
    unsigned short loop_id;     /* 0x12e38: string id of the loop (0x100: none) */
    unsigned short loop_mode;   /* 0x12e3a */
    unsigned int table_max;     /* 0x12e3c */
#endif
    struct {
        int used;
        int unk4;
        int unk8;
        int color;
    } seat[4];                  /* 0x12e40 */
    struct {
        unsigned int active;
        unsigned int pad;
        unsigned int start;     /* first sprite of the string */
        unsigned int end;       /* last sprite of the string */
#if DW2_REGION >= DW2_REGION_US
        unsigned int unk10, unk14;
#endif
    } entry[KC_ENTRIES];        /* JP 0x12e80, US 0x27268 (US stride 24) */
    struct {
        int used;
        int pad[3];
        int first;              /* first glyph cell */
        int last;               /* last glyph cell */
#if DW2_REGION >= DW2_REGION_US
        int unk18, unk1c;
#endif
    } sprite[KC_SPRITES];       /* JP 0x13e80, US 0x27e68 (US stride 32) */
    unsigned char unknown_15680[KC_SP_ENABLED - KC_SPRITE_END];
    int sp_enabled;             /* JP 0x176c4, US 0x2cb9c */
    SpAnim sp_anim[KC_SPRITES][2]; /* JP 0x176c8, US 0x2cba0: [0] move, [1] fade/up-down */
    SpAnim str_anim[256];       /* JP 0x1c6c8, US 0x375a0 (KPutsPlAnimeSet) */
} KanjiContext;

extern KanjiContext kc;

/* Sprite packet returned by KspbufSelect: GIF tag + 4 vertices of 3 dwords. Not a union:
   the XYZ2 halfword stores must not alias the int fields of SpAnim (type-based aliasing). */
typedef struct SpVertex {
    struct {
        unsigned short u;       /* UV u (12.4 fixed point) */
        unsigned short v;
        int pad;
    } uv;
    struct {
        struct {
            unsigned short x;   /* XYZ2 x (12.4 fixed point) */
            unsigned short y;   /* XYZ2 y */
            int pad;
        } pos;
    } w1;                       /* vertex[0]: PRIM-style dword (SP_PRIM) */
    u64 color;                  /* RGBAQ, alpha in bits 24-31 */
} SpVertex;
#define SP_PRIM(vertex) (*(u64 *)&(vertex)->w1)
typedef struct SpPacket {
    unsigned char tag[0x20];
    SpVertex vertex[5];
} SpPacket;
extern SpPacket *KspbufSelect(int mode, int id);
extern int Kajyuu(int from, int rest, int to, int done);

/* Weighted step of a sprite animation toward its target, ending 4 frames early (the last
   frames shake around the target). */
static __inline__ int KSpKajyuu(int from, int to, SpAnim *p)
{
    int done = p->counter + 4;

    return Kajyuu(from, p->time - done, to, p->counter);
}


/* Seat colour table entry (r, g, b). */
typedef struct SeatRGB { unsigned int r, g, b; } SeatRGB;
extern SeatRGB seat_rgb[];
extern void *SeatspSelect(unsigned int mode, unsigned int id);
extern volatile int gResV_div;
extern volatile int gScreenX, gScreenY;  /* volatile per route B (docs/PROCESS.md) */

extern int KPutsSeatSub(int, int, int, int, int, int);
#if DW2_REGION >= DW2_REGION_US
extern int KPutsMain(char *, int, int, int);
#else
extern int KPutsMain(char *, int, int);
#endif
extern void KWindowCentering(char *);
extern unsigned int KPutsStrLen(char *);
extern void KPutsSetRGBAll(void *vertex, unsigned int color);
extern u64 VGT_TAG[2];
extern u64 *gulTexData;
extern u64 (*gulClutData)[4];
extern void KPutsSpAnimeSet(unsigned int, int, int, int, int, int, int, int, int);

#endif
