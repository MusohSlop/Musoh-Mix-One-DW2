#ifndef DW2_049_ITEM_H
#define DW2_049_ITEM_H
/* item.c: field items. */

typedef struct ItemShadow {
    unsigned char data[0x370];
} ItemShadow;

typedef struct ItemBuf {
    float matrix[4][4];
    int f40, f44, f48;
    float scale;
    int f50, f54;
    int f58;
    short f5c, f5e;
    int f60, f64, f68, f6c;
    ItemShadow shadow;
} ItemBuf; /* 0x3e0 */

extern void *sec_read(int, int);
extern void load_tis_file(void *, void *, int, int, int);
extern void free(void *);
extern void init_all_free_object_data(void *, void *);
extern void InitShadow(ItemShadow *, float);

#endif
