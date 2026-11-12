#ifndef DW2_021_FRAME_H
#define DW2_021_FRAME_H
/* Shared declarations for /home/asuzuki/act3/sc/frame.c (TU 021). */
#include "ee_macros.h"

/* Character work area (fields used by the functions reconstructed so far). */
typedef struct FrameObj {
    char pad0[8];
    float step;             /* 0x08 */
    char pad1[12];
    float remaining;        /* 0x18 */
    float target;           /* 0x1c */
    char pad2[4];
    unsigned int *status;   /* 0x24 */
    char pad3[28];
    float heading;          /* 0x44 */
    char pad4[8];
    float x, y, z;          /* 0x50 */
    char pad5[244];
    float pivot_x, pivot_y, pivot_z; /* 0x150 */
} FrameObj;

#endif
