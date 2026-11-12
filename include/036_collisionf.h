#ifndef DW2_036_COLLISIONF_H
#define DW2_036_COLLISIONF_H
/* collisionf.c: collision against field objects / polygons. */
typedef struct __attribute__((aligned(16))) CVector {
    float v[4];
} CVector;

extern void sceVu0ScaleVector(CVector *out, const CVector *in, float scale);
extern CVector normalUL;
#endif
