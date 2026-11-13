#ifndef DW2_037_STAGECLP_H
#define DW2_037_STAGECLP_H
/* Shared declarations for /home/asuzuki/act3/sc/stageclp.c (TU 037). */
#include "ee_macros.h"

typedef float VuVector[4] __attribute__((aligned(16)));
typedef float VuMatrix[4][4] __attribute__((aligned(16)));

extern void sceVu0MulMatrix(VuMatrix m0, VuMatrix m1, VuMatrix m2);
extern float tanf(float);
extern float GetViewFov(void);

extern float Far_plus;
extern float PROJECTION;
extern volatile int gResV;
extern VuMatrix GsVWMATRIX;

#endif
