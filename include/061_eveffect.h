#ifndef DW2_061_EVEFFECT_H
#define DW2_061_EVEFFECT_H
/* eveffect.c: event effects (fog, splash, fire). */

typedef unsigned long long EffectTexture;
typedef struct EffectVector { float v[4]; } EffectVector __attribute__((aligned(16)));
typedef float EffectMatrix[4][4] __attribute__((aligned(16)));

typedef struct SplashSource {
    unsigned char prefix[0x30];
    EffectVector direction, position;
} SplashSource;

typedef struct FireVertex {
    EffectTexture st;
    unsigned int rgba;
    float q;
    EffectTexture xyz;
} FireVertex;
typedef struct FireStrip {
    FireVertex vertex[4];
    unsigned char tail[48];
} FireStrip;

typedef struct SplashSheet {
    unsigned char prefix[64];
    FireStrip strip[2];
    EffectVector position;          /* 0x160 */
    float f170[18];                 /* 0x170 */
    float rotation;                 /* 0x1b8 */
    unsigned char gap1bc[0x24];
    EffectVector scale;             /* 0x1e0 */
    unsigned short state;           /* 0x1f0 */
    unsigned short f1f2, f1f4;
    unsigned short alpha;           /* 0x1f6 */
    unsigned char gap1f8[4];
    unsigned short life, fade_count, unused200, mode;
    unsigned short frame, start, end, delay, tick, width, height;
    unsigned char gap212[14];
    EffectVector velocity, parameters, direction;
    struct ShipPart *part;          /* 0x250 */
    unsigned char gap254[4];
    float height_override;
    unsigned char gap25c[4];
    void (*update)(struct SplashSheet *), (*draw)(struct SplashSheet *);
} SplashSheet;

typedef struct ShipPart {
    unsigned char prefix[16], id, gap11[11];
    unsigned int flags;     /* 0x1c */
    EffectVector position;  /* 0x20 */
    EffectVector rotation;  /* 0x30 */
} ShipPart;
typedef struct ShipModel {
    unsigned char prefix[0x1e0];
    ShipPart *parts[1];
} ShipModel;
typedef struct ShipObject {
    unsigned char prefix[0x5c];
    ShipModel *model;
} ShipObject;

extern SplashSheet *getList(int);
extern void UnlinkList(SplashSheet *);
extern void set_sheet_obj(SplashSheet *, EffectVector *, float, float, EffectTexture, unsigned short);
extern void set_fog_sheet_obj(SplashSheet *), Setsheet_objST(SplashSheet *);
extern void sceVu0Normalize(EffectVector *, const EffectVector *);
extern void sceVu0ScaleVector(EffectVector *, const EffectVector *, float);
extern int rand(void);
extern void sceVu0ApplyMatrix(EffectVector *, EffectMatrix, EffectVector *);
extern void InitEvFireSmokeShipOne(EffectVector *, int, int, int);
extern EffectTexture SMOKE1_TEX, FIRE1_TEX;
extern void ExecSplashFallsSmokeRise(SplashSheet *);

extern ShipObject *g_pEvSplashShipObj;
extern EffectVector g_avFireGObjPos[];
extern unsigned char g_uchFireGObjPosNum[];
extern unsigned short g_ushFireGObjPosOffset[];
extern void ExecEvFireGObjectTent(SplashSheet *);
extern void DrawFireRotateOne1(SplashSheet *), DrawFireRotateOne4(SplashSheet *), DrawFireTorch(SplashSheet *);
extern void ExecFireGObjectOne(SplashSheet *);
extern signed char g_cShipIdx[];
extern int g_bEventNow;

#endif
