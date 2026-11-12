#ifndef DW2_020_STAGE_H
#define DW2_020_STAGE_H
/* stage.c: stage geometry drawing and stage base data. */

typedef float StageMatrix[4][4] __attribute__((aligned(16)));
typedef unsigned int StageQuad __attribute__((mode(TI)));

typedef struct StageModel {
    unsigned char prefix[26];
    unsigned char alpha;            /* 0x1a */
    unsigned char gap1b;
    unsigned int flags;             /* 0x1c */
    unsigned char light[0x40];      /* 0x20 */
    StageMatrix matrix;             /* 0x60 */
} StageModel;

typedef struct VertexAnimObject {
    unsigned short flags;
    unsigned short count;
    unsigned int *refs;             /* 0x04: { qwc, data[qwc] } ... */
    unsigned char gap8[4];
    StageModel *model;              /* 0x0c */
    unsigned char gap10[12];
    float angle;                    /* 0x1c */
    unsigned char gap20[20];
    float pos[3];                   /* 0x34 */
} VertexAnimObject;

extern void *sceVif1PkReserve(void *, int);
extern void sceVif1PkRef(void *, void *, int, int, int, int);
extern void sceVu0MulMatrix(StageMatrix, StageMatrix, StageMatrix);
extern void init_env_packet(void *, StageMatrix, int, int);
extern void set_stage_effect_light_for_stage(void *, int);

#endif
