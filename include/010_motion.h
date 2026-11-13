#ifndef DW2_010_MOTION_H
#define DW2_010_MOTION_H
/* Shared declarations for /home/asuzuki/act3/sc/motion.c (TU 010). */
#include "ee_macros.h"

/* One bone of a motion model (0x90 bytes). */
typedef struct MotionBone {
    float trans[4];             /* 0x00 */
    float rot[4];               /* 0x10 */
    float target_trans[4];      /* 0x20 */
    float target_rot[4];        /* 0x30 */
    unsigned char pad40[0x4c];
    unsigned char dirty;        /* 0x8c */
    unsigned char mask;         /* 0x8d */
    unsigned char pad8e[2];
} MotionBone;

typedef struct MotionModel {
    unsigned char pad0[12];
    MotionBone *bones;          /* 0x0c */
} MotionModel;

#endif
