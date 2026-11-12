#ifndef DW2_058_MOBCON_H
#define DW2_058_MOBCON_H
/* mobcon.c: moving map objects (Mobj) and their graphic (Gobj) / collision (Cobj) objects.
   Layouts only as far as the functions of this file use them. */

typedef float MobjVector[4] __attribute__((aligned(16)));
typedef float MobjMatrix[4][4] __attribute__((aligned(16)));

/* Graphic object placed on the stage grid. */
typedef struct Gobj {
    unsigned char prefix[16];
    unsigned char flags;
    unsigned char gap11[3];
    unsigned char block_x, block_z, cell_x, cell_z;
    unsigned char gap18[8];
    MobjVector pos;     /* 0x20 */
    MobjVector rot;     /* 0x30 */
    unsigned char gap40[0x20];
    MobjMatrix matrix;  /* 0x60 */
} Gobj;

/* Collision object. */
typedef struct Cobj {
    unsigned char prefix[12];
    Gobj *gobj;
    unsigned char gap10[20];
    float height;
} Cobj;

typedef struct Mobj {
    float x, height;
    unsigned char gap8[64];
    Cobj *cobj;
    unsigned char gap4c[11];
    unsigned char state;
    unsigned char gap58[2];
    unsigned short phase;
} Mobj;

extern void sceVu0TransMatrix(void *, void *, void *);
extern void UpdateCobj(Cobj *, int);
extern void ResetGobjAndCobj(Gobj *, Cobj *, int);
extern void ResetGobjPos(Gobj *);

#endif
