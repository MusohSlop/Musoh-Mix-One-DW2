#ifndef DW2_029_EFFECT_H
#define DW2_029_EFFECT_H
#include "ee_macros.h"
#include "region.h"
/* effect.c (029_effect.c): billboard sheet effects. Layout from set_sheet_obj / draw_sheet. */

/* SLES_500.57: 50 Hz (frame counts 5/6, per-frame steps 6/5, exact European float literals) and a 512-line
   screen (draw_sheet clips y to 2048 +- 128, the 448-line builds to 2048 +- 112). */
#if DW2_PAL
#define EFFECT_HZ(ntsc, pal) (pal)
#else
#define EFFECT_HZ(ntsc, pal) (ntsc)
#endif
#if DW2_REGION >= DW2_REGION_EU
#define SHEET_CLIP_YMIN 1920.0f
#define SHEET_CLIP_YMAX 2176.0f
#else
#define SHEET_CLIP_YMIN 1936.0f
#define SHEET_CLIP_YMAX 2160.0f
#endif

typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned short u16;
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

typedef union Vector {
    float v[4];
    unsigned int bits __attribute__((mode(TI)));
} Vector;

typedef struct SheetVertex {          /* ST, RGBAQ, XYZ2 (GS REGLIST) */
    float s, t;
    u32 color;
    float q;
    u16 x, y;
    u32 z;
} SheetVertex;

typedef struct SheetVertexList {      /* what SHEET_VERTEX* helpers address */
    u64 prim;
    u64 texture;
    SheetVertex vertex[4];
} SheetVertexList;

typedef struct SheetPacket {          /* 144 bytes */
    u32 vif[4];
    u64 tag[2];
    SheetVertexList body;
} SheetPacket;

typedef struct SheetClamp {           /* 48 bytes */
    u32 vif[4];
    u64 registers[4];
} SheetClamp;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the list node's next and prev pointers (0x08, 0x0c; slot_B_unlinkreal's ListNode) named, the packets
   16-aligned, the 8 bytes after draw only the PS2's alignment: 0x280 bytes on x86-64 (draw at 0x278) */
typedef struct Sheet {                /* 624 bytes */
    unsigned char header[8];          /* 0x000 */
    void *dw2_next, *dw2_prev;        /* 0x008 */
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    SheetPacket packet[2];            /* 0x010 */
    SheetClamp clamp;                 /* 0x130 */
    Vector position;                  /* 0x160 */
    float corner[4][4];               /* 0x170 */
    Vector rotation;                  /* 0x1b0 */
    float uv[8];                      /* 0x1c0 */
    float scale[4];                   /* 0x1e0 */
    u16 state[17];                    /* 0x1f0 */
    unsigned char extra[14];          /* 0x212 */
    Vector anchor;                    /* 0x220 */
    unsigned char extra2[32];         /* 0x230 */
    float phase;                      /* 0x250 */
    float length;                     /* 0x254 */
    float speed;                      /* 0x258 */
    unsigned char extra3[4];          /* 0x25c */
    void (*update)(struct Sheet *);   /* 0x260 */
    void (*draw)(struct Sheet *);     /* 0x264 */
    unsigned char tail[16 - 2 * sizeof(void *)];
} Sheet;
#else
typedef struct Sheet {                /* 624 bytes */
    unsigned char header[16];         /* 0x000 */
    SheetPacket packet[2];            /* 0x010 */
    SheetClamp clamp;                 /* 0x130 */
    Vector position;                  /* 0x160 */
    float corner[4][4];               /* 0x170 */
    Vector rotation;                  /* 0x1b0 */
    float uv[8];                      /* 0x1c0 */
    float scale[4];                   /* 0x1e0 */
    u16 state[17];                    /* 0x1f0 */
    unsigned char extra[14];          /* 0x212 */
    Vector anchor;                    /* 0x220 */
    unsigned char extra2[32];         /* 0x230 */
    float phase;                      /* 0x250 */
    float length;                     /* 0x254 */
    float speed;                      /* 0x258 */
    unsigned char extra3[4];          /* 0x25c */
    void (*update)(struct Sheet *);   /* 0x260 */
    void (*draw)(struct Sheet *);     /* 0x264 */
    unsigned char tail[8];
} Sheet;
#endif

extern u64 SHEET_TAG[2];
typedef unsigned int u128 __attribute__((mode(TI)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a frame packet keeps 32 bytes (gVif1Packet[2], whose other views are 32-byte arrays); the port uses
   its first three pointers (port/src/draw2d.c d2_packet_init) */
typedef struct sceVif1Packet { u128 *pBase; u32 *pCur; u32 pad[__SIZEOF_POINTER__ == 8 ? 4 : 6]; } sceVif1Packet;
#else
typedef struct sceVif1Packet { u128 *pBase; u32 *pCur; u32 pad[6]; } sceVif1Packet;
#endif
extern sceVif1Packet gVif1Packet[];
extern u64 gDither[];
extern u128 EffDimxReg[3], EffDimxRegD[3], RetDimxReg[3];
extern u128 TestReg[3], TestRegNoAlpha[3], Tex1RegOn[3], Tex1RegOff[3];
extern u128 SheetAlphaADD1[6], SheetAlphaADD2[6], SheetAlphaSUB[6], SheetAlphaOff[6];
void sceVif1PkRef(sceVif1Packet *packet, void *address, u32 size, u32 opt1, u32 opt2, u32 flag);
void sceVu0FTOI4Vector(int *dst, float *src);
void sceVu0TransMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src, float *translation);
void sceVu0MulMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX a, sceVu0FMATRIX b);
int sceVu0ClipAll(float *minv, float *maxv, sceVu0FMATRIX m, float *vectors, int count);
extern sceVu0FMATRIX GsWSMATRIX;
extern float ViewRotForEffect[4];
extern struct FogInfo { unsigned char pad[16]; float a, b; } Fog_inf;
extern SheetClamp ClampRegOff;
extern u64 PIYO_TEX;
extern u64 HIT_TEX;
extern u64 EF02_TEX;
extern u64 SMOKE1_TEX;
extern u64 RAMPIKA_TEX;

extern Sheet *getList(int kind);
extern void UnlinkList(Sheet *sheet);
extern int rand(void);

void init_hit_vu1_part(const Vector *position, Vector *direction);
void sceVu0Normalize(float *dst, float *src);
void sceVu0ScaleVector(float *dst, float *src, float scale);

void init_ramsmo_loop(float *position, float *velocity);

void GetViewRot(float *rotation);
void sceVu0ApplyMatrix(float *dst, sceVu0FMATRIX matrix, float *src);

void Setsheet_objST(Sheet *sheet);

void draw_sheet(Sheet *sheet, int index);
void draw_sheet2D(Sheet *sheet, int index);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void set_sheet_obj(Sheet *sheet, const Vector *position, u64 texture, u16 alpha, float width, float height);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
void set_sheet_obj(Sheet *sheet, const Vector *position, float width, float height, u64 texture, u16 alpha);
#endif
void set_piyo(Sheet *sheet);
void set_hit(Sheet *sheet);
void set_thunder(Sheet *sheet);
void set_kiri_loop(Sheet *sheet);
void set_rambuPIKA(Sheet *sheet);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void rambu_poli(float *position, int type);   /* as defined */
#define rambu_poli(p, t) (rambu_poli)(p, (unsigned short)(t))   /* the callers pass a halfword */
#else
void rambu_poli(float *position, u16 type);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void init_rambuWA(float *position, float *rotation, int type);   /* as defined */
#define init_rambuWA(p, r, t) (init_rambuWA)(p, r, (unsigned short)(t))
#else
void init_rambuWA(float *position, float *rotation, u16 type);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
float get_height2(float *position, float *rotation, void *a, int b);   /* PC (64-bit): the ground out-pointer (0 here) */
#else
float get_height2(float *position, float *rotation, int a, int b);
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a cont-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned at
   0x20 on x86-64 */
typedef struct RambuEffect {
    unsigned char header[8];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    u16 count;                        /* 0x10 */
    u16 type;                         /* 0x12 */
    unsigned char reserved[12];
    sceVu0FVECTOR position;           /* 0x20 */
} RambuEffect;
#else
typedef struct RambuEffect {
    unsigned char header[16];
    u16 count;                        /* 0x10 */
    u16 type;                         /* 0x12 */
    unsigned char reserved[12];
    sceVu0FVECTOR position;           /* 0x20 */
} RambuEffect;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *memset(void *dst, int value, __SIZE_TYPE__ size);
#else
void *memset(void *dst, int value, unsigned int size);
#endif
void GetViewPos(float *position);
void GetViewZd(float *direction);
unsigned int fptoui(float value);
void set_tsuba_poli(Sheet *sheet, int n);
void set_rambu_poli(Sheet *sheet, int n);

/* GS RGBA word from 8-bit components (expanded in place). */
static __inline__ u32 sheet_rgba(u16 r, u16 g, u16 b, u16 a)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}

/* SetThunderPos is an inline function of effect.c: set_thunder carries an inlined copy. */
static __inline__ void thunder_pos(Sheet *sheet)
{
    sceVu0FMATRIX matrix;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR view;

    offset[0] = 1.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    GetViewRot(view);
    ee_unit_matrix(matrix);
    ee_vu0_rot_matrix_z(matrix, matrix, sheet->phase);
    ee_vu0_rot_matrix_x(matrix, matrix, view[0]);
    ee_vu0_rot_matrix_y(matrix, matrix, view[1]);
    sceVu0ApplyMatrix(offset, matrix, offset);
    sceVu0ScaleVector(offset, offset, sheet->length);
    offset[3] = 0.0f;
    ee_vadd_xyzw(&sheet->position, &sheet->anchor, offset);
    sheet->rotation.v[2] = sheet->phase;
}

#endif
