#ifndef DW2_059_EVEFUNC_H
#define DW2_059_EVEFUNC_H
/* evefunc.c (059_evefunc.c): event helper functions. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

void sceVu0Normalize(float *dst, float *src);
void SetArrow(float *position, float *rotation, int type);

#endif
