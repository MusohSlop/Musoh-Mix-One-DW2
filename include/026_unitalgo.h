#ifndef DW2_026_UNITALGO_H
#define DW2_026_UNITALGO_H
/* Shared declarations for /home/asuzuki/act3/sc/unitalgo.c (TU 026). Field names are
   reconstructions; only offsets are evidenced by the original code. */

typedef unsigned int U32;

typedef struct {
    char pad0[0x44];
    float heading;              /* 0x44 */
} Mount;

typedef struct {
    char pad0[0x74];
    U32 *status;                /* 0x74 */
    char pad1[0x10];
    Mount *mount;               /* 0x88 */
    char pad2[8];
    float desiredHeading;       /* 0x94 */
    char pad3[0x148];
    unsigned char active;       /* 0x1e0 */
    char pad4[11];
    short moveX, moveZ;         /* 0x1ec, 0x1ee */
} Unit;

extern int fptosi(float);

#endif
