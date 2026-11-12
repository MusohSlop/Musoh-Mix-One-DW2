#ifndef DW2_011_LIGHT_H
#define DW2_011_LIGHT_H
/* light.c (011_light.c): shared declarations. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

extern float Light_cof[4][4];

void set_cof2light(int flag);
void sceVu0MulVector(float *dst, float *v0, float *v1);

#endif
