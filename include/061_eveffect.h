#ifndef DW2_061_EVEFFECT_H
#define DW2_061_EVEFFECT_H
/* eveffect.c: event effects (fog, splash, fire). */

typedef unsigned long long EffectTexture;
typedef struct EffectVector { float v[4]; } EffectVector __attribute__((aligned(16)));
typedef float EffectMatrix[4][4] __attribute__((aligned(16)));

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the effect lists' objects as on x86-64 (include/dw2_listobj.h): the list node's pointers named, the
   data 16-aligned at 0x20, each pool's callbacks where every kind of it has them */
typedef struct SplashSource {         /* the falls (a cont-list object: init_effect_data.c's FallsObj) */
    unsigned char prefix[0x8];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char dw2_prefix10[0x20];
    EffectVector direction, position;
} SplashSource;
#else
typedef struct SplashSource {
    unsigned char prefix[0x30];
    EffectVector direction, position;
} SplashSource;
#endif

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

/* Per-frame sheet packet: DMA/GIF header quads, then the 4-vertex sprite (SHEET_VERTEX*). */
typedef struct SheetVertex {
    float s, t;
    unsigned int rgba;
    float q;
    unsigned short x, y;
    unsigned int zf;
} SheetVertex;
typedef struct SheetVertices {
    unsigned char header[16];
    SheetVertex vertex[4];
} SheetVertices;
typedef struct SheetPacket {
    unsigned char tag[32];
    SheetVertices v;
} SheetPacket; /* 0x90 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the sheet's packets at 0x10, 0x20 on x86-64 (029_effect.h's Sheet) */
#define SHEET_PACKET(sheet, buf) ((SheetPacket *)((unsigned char *)(sheet) + (__SIZEOF_POINTER__ == 8 ? 32 : 16)) + (buf))

/* a sheet-list object: the ship part pointer at 0x250 takes 8 bytes on x86-64 and the 4 unused bytes after it
   are not kept, so the callbacks stay where every sheet has them (0x270/0x278: include/dw2_listobj.h) */
typedef struct SplashSheet {
    unsigned char prefix[8];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char dw2_prefix10[0x30];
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
    unsigned char gap254[__SIZEOF_POINTER__ == 8 ? 0 : 4];
    float height_override;
    unsigned char gap25c[4];
    void (*update)(struct SplashSheet *);
    void (*draw)(struct SplashSheet *, int);
} SplashSheet;
#else
#define SHEET_PACKET(sheet, buf) ((SheetPacket *)((unsigned char *)(sheet) + 16) + (buf))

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
    void (*update)(struct SplashSheet *);
    void (*draw)(struct SplashSheet *, int);
} SplashSheet;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct ShipPart {          /* PC (64-bit): a Gobject: id at 0x1c, attr at 0x28, position at 0x30 */
    void *dw2_p0[3];
    unsigned char prefix_c[4], id, gap11[11];
    unsigned int flags;     /* 0x1c */
    EffectVector position;  /* 0x20 */
    EffectVector rotation;  /* 0x30 */
} ShipPart;
#else
typedef struct ShipPart {
    unsigned char prefix[16], id, gap11[11];
    unsigned int flags;     /* 0x1c */
    EffectVector position;  /* 0x20 */
    EffectVector rotation;  /* 0x30 */
} ShipPart;
#endif
typedef struct ShipModel {
    unsigned char prefix[0x1e0];
    ShipPart *parts[1];
} ShipModel;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct ShipObject {           /* the splash ship (a cont-list object: slot_E233's Effect) */
    unsigned char prefix[0x8];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char dw2_prefix10[0x4c];
    ShipModel *model;                 /* 0x5c (0x70 on x86-64) */
} ShipObject;
#else
typedef struct ShipObject {
    unsigned char prefix[0x5c];
    ShipModel *model;
} ShipObject;
#endif

extern SplashSheet *getList(int);
extern void UnlinkList(SplashSheet *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_sheet_obj(SplashSheet *, EffectVector *, EffectTexture, unsigned short, float, float);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void set_sheet_obj(SplashSheet *, EffectVector *, float, float, EffectTexture, unsigned short);
#endif
extern void set_fog_sheet_obj(SplashSheet *), Setsheet_objST(SplashSheet *);
extern void sceVu0Normalize(EffectVector *, const EffectVector *);
extern void sceVu0ScaleVector(EffectVector *, const EffectVector *, float);
extern int rand(void);
extern float sheetRotTransPers(int *, EffectMatrix, float *);
extern void SHEET_VERTEXsetRGBA(SheetVertices *, int, int, int, int, unsigned short);
extern void GetViewAtp(EffectVector *), GetViewPos(EffectVector *);
extern void ExecEventDustOne(SplashSheet *), DrawEventFogOne(SplashSheet *, int);
extern void SHEET_VERTEXsetAlpha(SheetVertices *, int, unsigned int);
extern void SHEET_VERTEXsetXYZF(SheetVertices *, int, unsigned short, unsigned short, unsigned int, unsigned int);
extern void SHEET_VERTEXsetSTQ(struct SplashSheet *, SheetVertices *, int, float);
extern void sceVu0TransMatrix(EffectMatrix, EffectMatrix, EffectVector *);
extern void sceVu0MulMatrix(EffectMatrix, EffectMatrix, EffectMatrix);
extern void sceVif1PkRef(void *, void *, int, int, int, int);
extern unsigned char gVif1Packet[];
extern EffectMatrix GsWSMATRIX;
extern float ViewRotForEffect[4];
typedef struct FogInfo {
    unsigned char prefix[16];
    float base, scale;
} FogInfo;
extern FogInfo Fog_inf;
extern unsigned int SheetAlphaADD1[];
extern int sceVu0ClipAll(EffectVector *, EffectVector *, EffectMatrix, EffectVector *, int);
extern int sceVu0ClipScreen(EffectVector *), sceVu0ClipScreen3(EffectVector *, EffectVector *, EffectVector *);
extern void sceVu0DivVectorXYZ(EffectVector *, EffectVector *, float);
extern void sceVu0FTOI4Vector(int *, EffectVector *);
extern unsigned int SheetAlphaADD2[], TestReg[], Tex1RegOn[], EffDimxReg[], EffDimxRegD[];
extern void sceVu0ApplyMatrix(EffectVector *, EffectMatrix, EffectVector *);
extern void InitEvFireSmokeShipOne(EffectVector *, int, int, int);
extern EffectTexture SMOKE1_TEX, FIRE1_TEX;
extern void ExecSplashFallsSmokeRise(SplashSheet *);

extern ShipObject *g_pEvSplashShipObj;
extern EffectVector g_avFireGObjPos[];
extern unsigned char g_uchFireGObjPosNum[];
extern unsigned short g_ushFireGObjPosOffset[];
extern void ExecEvFireGObjectTent(SplashSheet *);
extern void DrawFireRotateOne1(SplashSheet *, int), DrawFireRotateOne4(SplashSheet *, int), DrawFireTorch(SplashSheet *, int);
extern void ExecFireGObjectOne(SplashSheet *);
extern signed char g_cShipIdx[];
extern int g_bEventNow;

#endif
