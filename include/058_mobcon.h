#ifndef DW2_058_MOBCON_H
#define DW2_058_MOBCON_H
/* mobcon.c: moving map objects (Mobj) and their graphic (Gobj) / collision (Cobj) objects.
   Layouts only as far as the functions of this file use them. */
#include "region.h"

/* ITEM_KIND_NONE of include/049_item.h: SLUS_200.79 has a 25th item kind, so BobjCont drops an item for a
   kind below 25 (JP 24). */
#if DW2_REGION >= DW2_REGION_US
#define MOBCON_ITEM_NONE 25
#else
#define MOBCON_ITEM_NONE 24
#endif

/* SLES_500.57 runs at 50 Hz: frame counts are 5/6 of the 60 Hz ones and per-frame steps 6/5 (exact
   float literals of the European build). */
#if DW2_PAL
#define MOBCON_HZ(ntsc, pal) (pal)
#else
#define MOBCON_HZ(ntsc, pal) (ntsc)
#endif

typedef float MobjVector[4] __attribute__((aligned(16)));
typedef float MobjMatrix[4][4] __attribute__((aligned(16)));

/* Graphic object placed on the stage grid. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): its list pointers and its pobj pointer named (general_object_clip2's Gobject) */
typedef struct Gobj {
    struct Gobj *prev, *next;
    void *dw2_pobj;
    unsigned char prefix_c[4];
    unsigned char flags;
    unsigned char gap11[3];
    unsigned char block_x, block_z, cell_x, cell_z;
    unsigned char gap18[4];
    unsigned int attr;              /* 0x1c */
    MobjVector pos;     /* 0x20; pos[3] is the scale */
    MobjVector rot;     /* 0x30 */
    MobjVector min;     /* 0x40 */
    MobjVector max;     /* 0x50 */
    MobjMatrix matrix;  /* 0x60 */
} Gobj;
#else
typedef struct Gobj {
    unsigned char prefix[16];
    unsigned char flags;
    unsigned char gap11[3];
    unsigned char block_x, block_z, cell_x, cell_z;
    unsigned char gap18[4];
    unsigned int attr;              /* 0x1c */
    MobjVector pos;     /* 0x20; pos[3] is the scale */
    MobjVector rot;     /* 0x30 */
    MobjVector min;     /* 0x40 */
    MobjVector max;     /* 0x50 */
    MobjMatrix matrix;  /* 0x60 */
} Gobj;
#endif

/* Collision object. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Cobj {
    unsigned char prefix[0]; void *dw2_p0[3];
    Gobj *gobj;                     /* 0x0c */
    unsigned char gap10[0]; void *dw2_p10; unsigned char dw2_gap10_14[2];
    unsigned short flags;           /* 0x16 */
    unsigned char gap18[5];
    unsigned char kind;             /* 0x1d */
    unsigned char gap1e[2];
    union {
        MobjVector pos; /* 0x20 */
        struct { float x, height; } p;
    } u;
    MobjVector rot;     /* 0x30 */
} Cobj;
#else
typedef struct Cobj {
    unsigned char prefix[12];
    Gobj *gobj;                     /* 0x0c */
    unsigned char gap10[6];
    unsigned short flags;           /* 0x16 */
    unsigned char gap18[5];
    unsigned char kind;             /* 0x1d */
    unsigned char gap1e[2];
    union {
        MobjVector pos; /* 0x20 */
        struct { float x, height; } p;
    } u;
    MobjVector rot;     /* 0x30 */
} Cobj;
#endif

typedef struct Mobj {
    MobjVector pos;                 /* 0x00 */
    MobjVector vel;                 /* 0x10 */
    MobjVector min;                 /* 0x20 */
    MobjVector max;                 /* 0x30 */
    struct Mobj *prev;              /* 0x40 */
    struct Mobj *next;              /* 0x44 */
    Cobj *cobj;                     /* 0x48 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    void *dw2_link[2];              /* (the connected cobjs: CobjMobj's cobj[1..2]; 64-bit: index at 0x68, 0x80 bytes) */
#else
    unsigned char gap4c[8];
#endif
    unsigned char index;            /* 0x54 */
    unsigned char type;             /* 0x55 */
    unsigned char landed;           /* 0x56 */
    unsigned char state;            /* 0x57 */
    unsigned char gap58;
    unsigned char b59;              /* 0x59 */
    unsigned short phase;           /* 0x5a */
    unsigned short timer;           /* 0x5c */
} Mobj;

/* Bullet/burst object list node (16 bytes). */
typedef struct Bobj {
    struct Bobj *next;              /* 0x00 */
    Cobj *cobj;                     /* 0x04 */
    unsigned char type;             /* 0x08 event flag bit */
    unsigned char kind;             /* 0x09 fragment set: 0 box, 1 pot */
    unsigned char flag;             /* 0x0a */
    unsigned char active;           /* 0x0b */
    short gapc;
    unsigned short count;           /* 0x0e */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char dw2_end[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));   /* (64-bit: 32 bytes, the heap's
                                       records stay 16-aligned as on the PS2) */
#endif
} Bobj;

extern void sceVu0TransMatrix(void *, void *, void *);
extern void UpdateCobj(Cobj *, int);
extern void ResetGobjAndCobj(Gobj *, Cobj *, int);
extern void ResetGobjPos(Gobj *);
extern void ClampVectorRot(MobjVector);
extern void SetCobjListInField(Cobj *, int, int, int);
extern int rand(void);
extern MobjVector nullVector;
extern struct Mobj *pMovingMobj;
extern unsigned long long eventTable;
extern void *pFragRockHead;
extern int fragRockNum;
extern MobjVector fragRockAc[], fragRockOffset[], fragRockRot[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern float get_height2(float *, float *, void *, int);   /* PC (64-bit): the ground out-pointer (0 here) */
#else
extern float get_height2(float *, float *, int, int);
#endif
extern void sceVu0ScaleVector(MobjVector, MobjVector, float);
extern int CheckInCobj(MobjVector);
extern void effect_smoke(float *, int, int, int, int, float);
extern int GetFreeFragRockTable(void);
extern void InitFragment(void *, int, MobjVector *, MobjVector *, int, int);
extern void SetFragment(void *, int, MobjVector, MobjVector *, int, int);
extern int checkFreeSeId(void);
extern void msSeOn3DEnv(int, float *);

/* Rebuild the Gobj matrix and grid cell from pos/rot, then update the Cobj.
   Expanded in place by the movers (each carries its own 5000.0f literal). */
static __inline__ void mobcon_reset_gobj_and_cobj(Gobj *gobj, Cobj *cobj, int mode)
{
    MobjMatrix work;
    float dx, dz;

    ee_unit_matrix(work);
    ee_vu0_rot_matrix_x(work, work, gobj->rot[0]);
    ee_vu0_rot_matrix_z(work, work, gobj->rot[2]);
    ee_vu0_rot_matrix_y(work, work, gobj->rot[1]);
    sceVu0TransMatrix(gobj->matrix, work, gobj->pos);
    gobj->block_x = (unsigned int)(gobj->pos[0] / 5000.0f);
    gobj->block_z = (unsigned int)(gobj->pos[2] / 5000.0f);
    dx = gobj->pos[0] - gobj->block_x * 5000.0f;
    dz = gobj->pos[2] - gobj->block_z * 5000.0f;
    gobj->cell_x = (unsigned int)(dx / 500.0f);
    gobj->cell_z = (unsigned int)(dz / 500.0f);
    UpdateCobj(cobj, mode);
}

/* Fragment table entry (64 bytes) as used by InitFragment / SetFragment. */
typedef struct FragEntry {
    Gobj *gobj;                     /* 0x00 */
    unsigned char slot;             /* 0x04 */
    unsigned char table;            /* 0x05 */
    unsigned char active;           /* 0x06 */
    unsigned char generation;       /* 0x07 */
    unsigned char index;            /* 0x08 */
    unsigned char gap9;
    short timer;                    /* 0x0a */
    short count;                    /* 0x0c */
    unsigned char gape[18];
    MobjVector pos;                 /* 0x20 */
    MobjVector rot;                 /* 0x30 */
} FragEntry;

extern FragEntry *pFragBoxHead;
extern FragEntry *pFragPotHead;
extern int fragBoxNum;
extern int fragPotNum;
extern MobjVector fragBoxAc[], fragBoxOffset[], fragBoxRot[];
extern MobjVector fragPotAc[], fragPotOffset[], fragPotRot[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int CheckFragBoxTable(int);   /* as defined */
#define CheckFragBoxTable(i) (CheckFragBoxTable)((unsigned char)(i))   /* the callers pass a byte */
#else
extern int CheckFragBoxTable(unsigned char);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void SetFragBoxTable(int);   /* as defined */
#define SetFragBoxTable(i) (SetFragBoxTable)((unsigned char)(i))
#else
extern void SetFragBoxTable(unsigned char);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int CheckFragPotTable(int);   /* as defined */
#define CheckFragPotTable(i) (CheckFragPotTable)((unsigned char)(i))
#else
extern int CheckFragPotTable(unsigned char);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void SetFragPotTable(int);   /* as defined */
#define SetFragPotTable(i) (SetFragPotTable)((unsigned char)(i))
#else
extern void SetFragPotTable(unsigned char);
#endif
extern void SetTableState(int, int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *, int, __SIZE_TYPE__);
#else
extern void *memset(void *, int, unsigned int);
#endif

/* Inline copy of CheckMobjEventFlag. */
static __inline__ int mobcon_check_event_flag(int no)
{
    return (eventTable >> (no & 0x1f)) & 1;
}

/* Inline copies of GetFreeFragBoxTable / GetFreeFragPotTable (shape of GetFreeFragRockTable). */
static __inline__ int mobcon_get_free_frag_box(void)
{
    int i;

    for (i = 0; i < fragBoxNum / 16; i++) {
        if (!CheckFragBoxTable(i)) {
            SetFragBoxTable(i);
            return i;
        }
    }
    return -1;
}

static __inline__ int mobcon_get_free_frag_pot(void)
{
    int i;

    for (i = 0; i < fragPotNum / 8; i++) {
        if (!CheckFragPotTable(i)) {
            SetFragPotTable(i);
            return i;
        }
    }
    return -1;
}

/* Inline copy of InitFragment (expanded into BobjCont; the SetFragment copy lives in BobjCont.c
   because its aggregate initializer is emitted to .rodata wherever the inline is defined). */
static __inline__ void mobcon_init_fragment(FragEntry *head, int index, MobjVector *ac,
                                            MobjVector *rot, int count, int stride)
{
    int i;

    if (head) {
        head += index;
        for (i = 0; i < count; i++) {
            ee_copy16(head->pos, ac[i]);
            ee_copy16(head->rot, rot[i]);
            head->slot = i;
            head->generation = 0;
            head->active = 0;
            head->count = 0;
            head->timer = 0;
            head += stride;
        }
    }
}


#endif
