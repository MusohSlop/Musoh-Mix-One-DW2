#ifndef DW2_049_ITEM_H
#define DW2_049_ITEM_H
/* item.c: field items. */

typedef struct ItemShadow {
    unsigned char data[0x370];
} ItemShadow;

typedef float ItemVector[4] __attribute__((aligned(16)));

typedef struct ItemHolder {
    unsigned char prefix[28];
    unsigned char alive;            /* 0x1c */
    unsigned char gap1d[0x183];
    ItemVector pos;                 /* 0x1a0 */
    unsigned char gap1b0[0x30];
    unsigned char busy;             /* 0x1e0 */
} ItemHolder;

typedef struct ItemBuf {
    float matrix[4][4] __attribute__((aligned(16)));
    ItemVector pos;                 /* 0x40; pos[3] is the scale */
    float roty;                     /* 0x50 */
    float vy;                       /* 0x54 */
    float ground;                   /* 0x58 */
    short timer, f5e;               /* 0x5c */
    int active;                     /* 0x60 */
    ItemHolder *holder;             /* 0x64 */
    int f68, f6c;                   /* 0x68 */
    ItemShadow shadow;              /* 0x70 */
} ItemBuf; /* 0x3e0 */

extern void *sec_read(int, int);
extern void load_tis_file(void *, void *, int, int, int);
extern void free(void *);
extern void init_all_free_object_data(void *, void *);
extern void InitShadow(ItemShadow *, float);
extern float get_height2(float *, float *, int *, int);
extern void TransMatrix(void *, float *);
extern unsigned char maindata[];

#endif
