#ifndef DW2_044_KANJI_H
#define DW2_044_KANJI_H
/* Shared declarations for /home/asuzuki/act3/sc/kanji.c (TU 044). */

/* Kanji print context (global kc); only the fields used by this TU's new units. */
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
    unsigned char unknown_12e20[8];
    void *sub_table;            /* 0x12e28 */
    unsigned int field_12e2c;   /* 0x12e2c */
    int x;                      /* 0x12e30 */
    int y;                      /* 0x12e34 */
    unsigned int loop_state;    /* 0x12e38 */
    unsigned int table_max;     /* 0x12e3c */
    struct {
        int used;
        unsigned char rest[12];
    } seat[4];                  /* 0x12e40 */
} KanjiContext;

extern KanjiContext kc;
extern int gResV_div;

extern int KPutsSeatSub(int, int, int, int, int, int);
extern int KPutsMain(char *, int, int);
extern void KWindowCentering(char *);
extern unsigned int KPutsStrLen(char *, int);

#endif
