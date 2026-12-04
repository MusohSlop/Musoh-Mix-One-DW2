#include "frame_parity.h"
#ifndef DW2_049_ITEM_H
#define DW2_049_ITEM_H
/* item.c: field items. */
#include "region.h"

/* US (SLUS_200.79): the item textures and models moved on the disc (InitItem's sec_read sectors and the model
   file's sector count), and a 25th item kind (24) was added, so the "no item" kind of a fresh ItemBuf is 25. */
#if DW2_REGION >= DW2_REGION_US
#define ITEM_TIS_SECTOR     0xe704
#define ITEM_MODEL_SECTOR   0xe666
#define ITEM_MODEL_SECTORS  158
#define ITEM_KIND_NONE      25
#else
#define ITEM_TIS_SECTOR     0xe7f0
#define ITEM_MODEL_SECTOR   0xe756
#define ITEM_MODEL_SECTORS  154
#define ITEM_KIND_NONE      24
#endif

typedef struct ItemShadow {
    unsigned char data[0x370];
} ItemShadow;

typedef float ItemVector[4] __attribute__((aligned(16)));

typedef struct ItemHolder {
    unsigned char prefix[28];
    unsigned char alive;            /* 0x1c */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char gap1d[__SIZEOF_POINTER__ == 8 ? 0x1b3 : 0x183];   /* (64-bit: a unit, its frame at 0x50: pos at 0x1d0, busy at 0x210) */
#else
    unsigned char gap1d[0x183];
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __INTPTR_TYPE__ active;         /* 0x60: the item's ItemData (SetItem), pointer-sized (64-bit: 0x60, holder 0x68,
                                       f68 0x70, shadow 0x78) */
#else
    int active;                     /* 0x60 */
#endif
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

typedef unsigned long long u_long64;

typedef struct ItemResultEntry {
    short remaining;
    short value;
} ItemResultEntry;

typedef struct ItemResultState {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char prefix[__SIZEOF_POINTER__ == 8 ? 0x280 : 0x240];   /* (64-bit: a unit, past its 0x230-byte frame) */
#else
    unsigned char prefix[0x240];
#endif
    ItemResultEntry result[3];
} ItemResultState;

#define ITEM_DBUF_ID (DW2_FRAME_PARITY)
extern u_long64 gVif1Packet[][4];
extern void disp_item_shadow(void);
extern int bInViewVolume(float *);
extern void draw_model2(void *, void *, int, void *, float);
extern void sceVif1PkCnt(void *, int);
extern void sceVif1PkAlign(void *, int, int);
extern void sceVif1PkAddCode(void *, int);
extern void sceVif1PkOpenDirectCode(void *, int);
extern void sceVif1PkAddDirectDataN(void *, void *, int);
extern void sceVif1PkCloseDirectCode(void *);
extern unsigned int *sceVif1PkTerminate(void *);


typedef struct ItemPickerUnit {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char pad[__SIZEOF_POINTER__ == 8 ? 0x180 : 0x150];   /* (64-bit: 021_frame.h Frame, pivot at 0x180) */
#else
    unsigned char pad[0x150];
#endif
    ItemVector pos;                 /* 0x150 */
} ItemPickerUnit;

typedef struct ItemPicker {
    unsigned char pad[0x20];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __INTPTR_TYPE__ id;             /* 0x20: the picker's actor (SetItemResult), pointer-sized (64-bit) */
#else
    int id;                         /* 0x20 */
#endif
    ItemPickerUnit *unit;           /* 0x24 */
} ItemPicker;

extern void msSeOn(int, int, int, int, int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void SetItemResult(int, __INTPTR_TYPE__);   /* PC (64-bit): the actor, pointer-sized */
#else
extern void SetItemResult(int, int);
#endif

#endif
