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

typedef struct KanjiContext {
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
    void *sub_table;            /* 0x12e28 */
    int x;                      /* 0x12e2c */
    int y;                      /* 0x12e30 */
    int field_12e34;            /* 0x12e34 */
    unsigned short loop_id;     /* 0x12e38: string id of the loop (0x100: none) */
    unsigned short loop_mode;   /* 0x12e3a */
    unsigned int table_max;     /* 0x12e3c */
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
    } entry[256];               /* 0x12e80 */
    struct {
        int used;
        int pad[3];
        int first;              /* first glyph cell */
        int last;               /* last glyph cell */
    } sprite[256];              /* 0x13e80 */
    unsigned char unknown_15680[0x176c4 - 0x15680];
    int sp_enabled;             /* 0x176c4 */
    SpAnim sp_anim[256][2];     /* 0x176c8: [0] move, [1] fade/up-down */
    SpAnim str_anim[256];       /* 0x1c6c8 */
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
extern int KPutsMain(char *, int, int);
extern void KWindowCentering(char *);
extern unsigned int KPutsStrLen(char *);
extern void KPutsSetRGBAll(void *vertex, unsigned int color);
extern u64 VGT_TAG[2];
extern u64 *gulTexData;
extern u64 (*gulClutData)[4];
extern void KPutsSpAnimeSet(unsigned int, int, int, int, int, int, int, int, int);

#endif
