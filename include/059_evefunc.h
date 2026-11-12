#ifndef DW2_059_EVEFUNC_H
#define DW2_059_EVEFUNC_H
/* evefunc.c (059_evefunc.c): event helper functions. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

void sceVu0Normalize(float *dst, float *src);
void SetArrow(float *position, float *rotation, int type);

typedef struct Gobj {
    struct Gobj *prev;                /* 0x00 */
    struct Gobj *next;                /* 0x04 */
    unsigned char pad08[19];
    unsigned char type;               /* 0x1b */
    unsigned int flags;               /* 0x1c */
    sceVu0FVECTOR position;           /* 0x20 */
    sceVu0FVECTOR rotation;           /* 0x30 */
    float box[2][4];                  /* 0x40 */
    sceVu0FMATRIX matrix;             /* 0x60 */
} Gobj;

extern Gobj *pGobjHead;

typedef struct MotEveData {
    unsigned char pad000[372];
    float light_color[3];             /* 0x174 */
    unsigned char pad180[32];
    float light_base;                 /* 0x1a0 */
    int light_reflect;                /* 0x1a4 */
    int light_count;                  /* 0x1a8 */
    float light_angle;                /* 0x1ac */
    unsigned char pad1b0[16];
    float ship_position[20][4];       /* 0x1c0 */
    unsigned char pad300[80];
    float ship_angle[20];             /* 0x350 */
    Gobj *ship[20];                   /* 0x3a0 */
} MotEveData;

extern MotEveData _sMotEveData;

void set_light_vector(int index, float *vector);
void set_light_color(int index, float *color);
void incdec_light_cof(int flag, float *cof);
int rand(void);
void set_splash_ship(int index, int enable);

static __inline__ float eve_normalize_angle(float angle)
{
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle <= -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

#endif
