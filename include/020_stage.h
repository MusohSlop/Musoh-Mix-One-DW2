#include "frame_parity.h"
#ifndef DW2_020_STAGE_H
#define DW2_020_STAGE_H
/* stage.c: stage geometry drawing and stage base data. */

typedef float StageMatrix[4][4] __attribute__((aligned(16)));
typedef unsigned int StageQuad __attribute__((mode(TI)));

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a game object (general_object_clip2's Gobject): its list and pobj pointers named, the light matrix
   16-aligned */
typedef struct StageModel {
    void *dw2_prev, *dw2_next, *dw2_pobj;
    unsigned char prefix_c[2];
    unsigned short object;          /* 0x0e: index into Stg_free_objp */
    unsigned char gap10[10];
    unsigned char alpha;            /* 0x1a */
    unsigned char gap1b;
    unsigned int flags;             /* 0x1c */
    char dw2_a20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char light[0x40];      /* 0x20 */
    StageMatrix matrix;             /* 0x60 */
} StageModel;
#else
typedef struct StageModel {
    unsigned char prefix[14];
    unsigned short object;          /* 0x0e: index into Stg_free_objp */
    unsigned char gap10[10];
    unsigned char alpha;            /* 0x1a */
    unsigned char gap1b;
    unsigned int flags;             /* 0x1c */
    unsigned char light[0x40];      /* 0x20 */
    StageMatrix matrix;             /* 0x60 */
} StageModel;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vertex animation of the stage file (Stg_vanip) keeps its words (include/dw2_fileptr.h): refs is
   the offset from the animation, model the game object's word (DW2_VAN_GOBJ) */
typedef struct VertexAnimObject {
    unsigned short flags;
    unsigned short count;
    unsigned int refs;              /* 0x04: { qwc, data[qwc] } ..., from the animation */
    unsigned char gap8[4];
    unsigned int model;             /* 0x0c: the StageModel (game object): DW2_VAN_GOBJ */
#else
typedef struct VertexAnimObject {
    unsigned short flags;
    unsigned short count;
    unsigned int *refs;             /* 0x04: { qwc, data[qwc] } ... */
    unsigned char gap8[4];
    StageModel *model;              /* 0x0c */
#endif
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

/* Free-object table: refs[i] -> { count, { packet list, flags } [count] } */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the file's offsets stay offsets (include/dw2_fileptr.h): list[i] from the table, refs from its
   list; the loaders (init_all_free_object_data, init_free_model_data, init_briefing_object) leave them as read */
typedef struct StageRefEntry {
    unsigned int refs;
    unsigned int flags;
} StageRefEntry;
typedef struct StageRefList {
    int count;
    StageRefEntry entry[1];
} StageRefList;
typedef struct StageFreeObjects {
    int count;
    unsigned int list[1];
} StageFreeObjects;
#else
typedef struct StageRefEntry {
    unsigned int *refs;
    unsigned int flags;
} StageRefEntry;
typedef struct StageRefList {
    int count;
    StageRefEntry entry[1];
} StageRefList;
typedef struct StageFreeObjects {
    int count;
    StageRefList *list[1];
} StageFreeObjects;
#endif
extern StageFreeObjects *Stg_free_objp;
extern VertexAnimObject *pEvent_flags;

/* Fog parameters: depth range, near/far fog distances and the derived GS fog terms. */
typedef struct StageFogInfo {
    float zmin, zmax;               /* 0x00 */
    float fnear, ffar;              /* 0x08 */
    float base, scale;              /* 0x10: fog = base + scale / z */
} StageFogInfo;
extern StageFogInfo Fog_inf;
extern volatile unsigned long long pad_data;
extern float Light_cof[4][4];
extern float no_ambient[4];
extern void sceVu0MulVector(float *dst, float *v0, float *v1);

/* One packet qword, written as a whole, as two dwords or as four words. */
typedef union StageQword {
    StageQuad q;
    unsigned long long d[2];
    unsigned int w[4];
} StageQword;

/* Per-frame VIF1 packet buffers (double buffered by the scratchpad index at 0x70003ffc). */
typedef struct StageVif1Packet {
    unsigned char data[32];
} StageVif1Packet;
extern StageVif1Packet gVif1Packet[2];
#define STAGE_DBUF_ID (DW2_FRAME_PARITY)

/* GS fog terms from the fog range (calc_fog_fab, also inlined into draw_stage). */
static __inline__ void stage_calc_fog_fab(void)
{
    Fog_inf.base = ((Fog_inf.zmin - Fog_inf.zmax) * (Fog_inf.ffar + Fog_inf.fnear) / (Fog_inf.ffar - Fog_inf.fnear)
                    + (Fog_inf.zmin + Fog_inf.zmax)) * 0.5f;
    Fog_inf.scale = Fog_inf.ffar * Fog_inf.fnear * (Fog_inf.zmax - Fog_inf.zmin) / (Fog_inf.ffar - Fog_inf.fnear);
}

#endif
