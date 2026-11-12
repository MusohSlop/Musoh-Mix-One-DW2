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
    float ship_scale[20];             /* 0x300 */
    float ship_angle[20];             /* 0x350 */
    Gobj *ship[20];                   /* 0x3a0 */
    struct Catapult {                 /* 0x3f0, 76 bytes each */
        int active;
        int pad04;
        int count;
        Gobj *base;
        Gobj *arm;
        int pad14;
        Gobj *bucket;
        int pad1c;
        Gobj *stone;
        float rot_x;
        float rot_y;
        float speed;
        int timer;
        int pad34[5];
        int launched;
    } catapult[7];
    unsigned char pad5d4[532];
    int meteor_active;                /* 0x7e8 */
} MotEveData;

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct GifTag {
    u64 nloop:15, eop:1, pad:30, pre:1, prim:11, flg:2, nreg:4;
    u64 reg0:4, regs:60;
} GifTag;

typedef struct GourTexVertex {
    u64 a, b;
    unsigned short u, v;
    unsigned int pad;
} GourTexVertex;

typedef struct GourTex {              /* 128 bytes, filled by init_gourtex_tag */
    u64 head[3];
    GourTexVertex vertex[4];
    u64 tail;
} GourTex;

typedef struct MeteorData {           /* 208 bytes */
    unsigned int dma[4];
    GifTag giftag;
    u64 ad[6];
    GourTex tile;
} MeteorData;

typedef struct MeteorMger {
    sceVu0FVECTOR start;
    sceVu0FVECTOR end;
    sceVu0FVECTOR dir;
    int count;
    float speed;
    int phase;
    int flag;
} MeteorMger;

extern MeteorData _sMeteorData[2];
extern MeteorMger _sMeteorMger;
extern u64 STAR01_TEX;
void init_gourtex_tag(GourTex *tile, u64 texture, int mode);

typedef struct EveObj {
    unsigned char pad[48];
    sceVu0FVECTOR position;           /* 0x30 */
} EveObj;

typedef struct EveFire {              /* argument of g_SetEffectFixFire and friends */
    sceVu0FVECTOR position;
    char *object[2];
    int counter;
} EveFire;

typedef struct EvrobRef { unsigned char pad[4304]; char *object[2]; } EvrobRef;
typedef struct EvrobInfo { unsigned char pad[12]; EvrobRef *ref; } EvrobInfo;
typedef struct Evrob {
    unsigned char pad[148];
    EvrobInfo *info;                  /* 0x94 */
    unsigned char pad98[280];
    sceVu0FVECTOR position;           /* 0x1b0 */
} Evrob;
extern Evrob *EvrobLiveID[];

void g_InitEvSandSmoke0(void);
void g_InitEvSandSmoke1(void);
void g_InitEventPolyFog(int a, int b);
void g_InitEvBlast(void);
void g_StopEvBlast(void);
void g_InitStgEfctFire(void);
void g_SetEffectFirePillarBlowUp(EveFire *fire, int type);
void set_fire_ship(int index, int enable);
void start_event_fire_tent(int id);
void start_fire_gobject(int id);
void g_SetEffectSyokuFire(float *position);
void g_SetEffectFixFire(EveFire *fire);
void g_SetEffectPaperSoldier(float *position);
void _EventSetMeteor(short *pos, float *offset);
void effect_hit(float *position, float *direction);
void sceVu0MulMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX a, sceVu0FMATRIX b);
void sceVu0ApplyMatrix(float *dst, sceVu0FMATRIX m, float *src);
void effect_hit_light(float *position, float *direction);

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

static __inline__ float eve_wrap_angle(float angle)
{
    float result;

    if (angle > 3.1415927410125732f) {
        result = angle - 6.2831854820251465f;
    } else if (angle <= -3.1415927410125732f) {
        result = angle + 6.2831854820251465f;
    } else {
        result = angle;
    }
    return result;
}

#endif
