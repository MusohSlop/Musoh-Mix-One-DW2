#ifndef DW2_155_HORSEOBJ_H
#define DW2_155_HORSEOBJ_H
/* HorseObj.cpp: CHorseObj (derived from CLightModelObj / CBaseModelObj). Field names are
   descriptive; offsets come from the instructions. Old g++ vtables (no thunks): each entry
   is {short delta, short index, function}. */

typedef float HMatrix[4][4];

typedef struct HorseVEntry {
    short delta;
    short index;
    void (*func)(void *self, int arg);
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
    unsigned char pad84[12];
} HorseNodeDesc;

typedef struct HorseModel {
    HorseMotionHeader *header;      /* 0x00 */
    int pad4;
    HorseNodeDesc *nodes;           /* 0x08 */
} HorseModel;

typedef struct HorseNodeMatrix {    /* 192 bytes */
    float world[4][4];
    float local[4][4];              /* 0x40 */
    float composed[4][4];           /* 0x80 */
} HorseNodeMatrix;

typedef struct HorseMotionData {
    int header[8];
    int frame[1];                   /* 0x20 */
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

/* Base-class methods and libvu0, referenced by their link names. */
extern "C" {
void SetPrevMatrix__13CBaseModelObj(void *self);
void UpdateEnvelope__14CLightModelObj(void *self);
void sceVu0MulMatrix(float m0[4][4], float m1[4][4], float m2[4][4]);
}
#endif
