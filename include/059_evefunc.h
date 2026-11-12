#ifndef DW2_059_EVEFUNC_H
#define DW2_059_EVEFUNC_H
/* evefunc.c (059_evefunc.c): event helper functions. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

void sceVu0Normalize(float *dst, float *src);
void SetArrow(float *position, float *rotation, int type);

typedef struct MotEveData {
    unsigned char pad000[372];
    float light_color[3];             /* 0x174 */
    unsigned char pad180[32];
    float light_base;                 /* 0x1a0 */
    int light_reflect;                /* 0x1a4 */
    int light_count;                  /* 0x1a8 */
    float light_angle;                /* 0x1ac */
} MotEveData;

extern MotEveData _sMotEveData;

void set_light_vector(int index, float *vector);
void set_light_color(int index, float *color);
void incdec_light_cof(int flag, float *cof);

#endif
