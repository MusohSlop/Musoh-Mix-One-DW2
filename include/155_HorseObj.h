#ifndef DW2_155_HORSEOBJ_H
#define DW2_155_HORSEOBJ_H
/* HorseObj.cpp: CHorseObj (derived from CLightModelObj / CBaseModelObj). Field names are
   descriptive; offsets come from the instructions. Old g++ vtables (no thunks): each entry
   is {short delta, short index, function}. */

typedef float HMatrix[4][4];

typedef struct HorseVEntry {
    short delta;
    short index;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    /* PC (64-bit): the frame is passed as its pointer (CBaseModelObj::SetCurrentFrame) */
    void (*func)(void *self, void *arg);
#else
    void (*func)(void *self, int arg);
#endif
} HorseVEntry;

typedef struct HorseMotionHeader {
    int pad[4];
    int node_count;                 /* 0x10 */
} HorseMotionHeader;

typedef struct HorseParentRef {
    unsigned short pad[3];
    unsigned short parent;          /* 0x06, 0xffff = root */
} HorseParentRef;

typedef struct HorseNodeDesc {      /* 144 bytes */
    unsigned char pad[64];
    float local[4][4];              /* 0x40 */
    HorseParentRef *ref;            /* 0x80 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    /* PC (64-bit): CModelData::SSkeletonObj, 0xa0 bytes on x86-64: the node pointer, then the targets, shape and
       envelope pointers (include/engine/ModelObj.h) */
    void *dw2_tail[3];
#else
    unsigned char pad84[12];
#endif
} HorseNodeDesc;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct HorseModel {         /* PC: CModelData, its info pointer at 0x04 */
    HorseMotionHeader *header;      /* 0x00 */
    void *pad4;
    HorseNodeDesc *nodes;           /* 0x08 */
} HorseModel;
#else
typedef struct HorseModel {
    HorseMotionHeader *header;      /* 0x00 */
    int pad4;
    HorseNodeDesc *nodes;           /* 0x08 */
} HorseModel;
#endif

typedef struct HorseNodeMatrix {    /* 192 bytes */
    float world[4][4];
    float local[4][4];              /* 0x40 */
    float composed[4][4];           /* 0x80 */
} HorseNodeMatrix;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): a motion keeps its header as the file has it: each frame word keeps the frame's offset from the
   word itself (include/dw2_fileptr.h, DW2_REL32_IN; CMotionData::Create and Read store them so) and reads
   and converts like the pointer; 0 stays a null pointer */
#include "dw2_fileptr.h"
typedef struct HorseMotionData {
    int header[8];
    DW2_REL32_IN(void, 0) frame[1];             /* 0x20 */
#else
typedef struct HorseMotionData {
    int header[8];
    int frame[1];                   /* 0x20 */
#endif
} HorseMotionData;

typedef struct HorseMotion {
    HorseMotionData *data;
} HorseMotion;

typedef struct HorseRoot {          /* 48-byte root transform, 4-byte aligned */
    float m[12];
} HorseRoot;

typedef struct HorsePrev {
    HorseRoot root;
    float pad[4];
} HorsePrev;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the base classes' pointers named and their 64-bit alignments (178_ModelObj.h), so every member has the
   offset the full views give it in 64-bit */
#define DW2_A16 __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)))
struct CHorseObj {
    char dw2_a0[0] DW2_A16;
    HorseRoot root;                 /* 0x000 */
    unsigned char pad030[0x2c];
    HorseVEntry *vtable;            /* 0x05c */
    char dw2_a60[0] DW2_A16;
    HorsePrev prev[2];              /* 0x060 */
    void *dw2_pe0;                  /* 0x0e0: parent */
    unsigned char pad0e4[4];
    HorseMotion *motion_a;          /* 0x0e8 */
    int loop_a;                     /* 0x0ec */
    int end_a;                      /* 0x0f0 */
    int frame_a;                    /* 0x0f4 */
    void *dw2_pf8;                  /* 0x0f8: the previous motion */
    unsigned char pad0fc[12];
    HorseNodeMatrix *nodes[2];      /* 0x108 */
    void *pad110;                   /* 0x110: the base matrices */
    HorseModel *model;              /* 0x114 */
    int buffer;                     /* 0x118 */
    int active;                     /* 0x11c */
    int dw2_fog;                    /* 0x120 */
    char dw2_a124[0] DW2_A16;
    unsigned char pad124[12];
    void *dw2_p130[2];              /* 0x130: the envelope table and envelope */
    unsigned char pad138[8];
    char dw2_a140[0] DW2_A16;
    HorseMotion *motion_b;          /* 0x140 */
    int loop_b;                     /* 0x144 */
    int end_b;                      /* 0x148 */
    int frame_b;                    /* 0x14c */

    void Update();
};
#undef DW2_A16
#else
struct CHorseObj {
    HorseRoot root;                 /* 0x000 */
    unsigned char pad030[0x2c];
    HorseVEntry *vtable;            /* 0x05c */
    HorsePrev prev[2];              /* 0x060 */
    unsigned char pad0e0[8];
    HorseMotion *motion_a;          /* 0x0e8 */
    int loop_a;                     /* 0x0ec */
    int end_a;                      /* 0x0f0 */
    int frame_a;                    /* 0x0f4 */
    unsigned char pad0f8[16];
    HorseNodeMatrix *nodes[2];      /* 0x108 */
    int pad110;
    HorseModel *model;              /* 0x114 */
    int buffer;                     /* 0x118 */
    int active;                     /* 0x11c */
    unsigned char pad120[32];
    HorseMotion *motion_b;          /* 0x140 */
    int loop_b;                     /* 0x144 */
    int end_b;                      /* 0x148 */
    int frame_b;                    /* 0x14c */

    void Update();
};
#endif

/* Base-class methods and libvu0, referenced by their link names. */
extern "C" {
void SetPrevMatrix__13CBaseModelObj(void *self);
void UpdateEnvelope__14CLightModelObj(void *self);
void sceVu0MulMatrix(float m0[4][4], float m1[4][4], float m2[4][4]);
}
#endif
