#ifndef DW2_029_EFFECT_H
#define DW2_029_EFFECT_H
/* effect.c (029_effect.c): billboard sheet effects. Layout from set_sheet_obj / draw_sheet. */

typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned short u16;
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

typedef union Vector {
    float v[4];
    unsigned int bits __attribute__((mode(TI)));
} Vector;

typedef struct SheetVertex {
    u64 st;
    u32 color;
    float q;
    u64 xyz;
} SheetVertex;

typedef struct SheetPacket {          /* 144 bytes */
    u32 vif[4];
    u64 tag[2];
    u64 prim;
    u64 texture;
    SheetVertex vertex[4];
} SheetPacket;

typedef struct SheetClamp {           /* 48 bytes */
    u32 vif[4];
    u64 registers[4];
} SheetClamp;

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
    unsigned char extra3[8];          /* 0x258 */
    void (*update)(struct Sheet *);   /* 0x260 */
    void (*draw)(struct Sheet *);     /* 0x264 */
    unsigned char tail[8];
} Sheet;

extern u64 SHEET_TAG[2];
extern SheetClamp ClampRegOff;
extern u64 PIYO_TEX;
extern u64 HIT_TEX;

extern Sheet *getList(int kind);
extern void UnlinkList(Sheet *sheet);
extern int rand(void);

void init_hit_vu1_part(const Vector *position, Vector *direction);
void sceVu0Normalize(float *dst, float *src);
void sceVu0ScaleVector(float *dst, float *src, float scale);

void init_ramsmo_loop(float *position, float *velocity);

void GetViewRot(float *rotation);
void sceVu0ApplyMatrix(float *dst, sceVu0FMATRIX matrix, float *src);

void draw_sheet(Sheet *sheet);
void set_sheet_obj(Sheet *sheet, const Vector *position, u64 texture, u16 alpha, float width, float height);
void set_piyo(Sheet *sheet);
void set_hit(Sheet *sheet);

#endif
