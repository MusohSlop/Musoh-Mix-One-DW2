#ifndef DW2_058_MOBCON_H
#define DW2_058_MOBCON_H
/* mobcon.c: moving map objects (Mobj), their graphic/collision objects. */

/* Layouts as far as the functions of this file use them. */
typedef struct InnerMobj {
    unsigned char prefix[16];
    unsigned char flags;
    unsigned char gap11[19];
    float height;
} InnerMobj;

typedef struct WrappedMobj {
    unsigned char prefix[12];
    InnerMobj *inner;
    unsigned char gap10[20];
    float height;
} WrappedMobj;

typedef struct MovingMobj {
    float x, height;
    unsigned char gap8[64];
    WrappedMobj *wrapped;
    unsigned char gap4c[11];
    unsigned char state;
    unsigned char gap58[2];
    unsigned short phase;
} MovingMobj;

extern void ResetGobjAndCobj(InnerMobj *, WrappedMobj *, int);

#endif
