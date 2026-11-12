#ifndef DW2_021_FRAME_H
#define DW2_021_FRAME_H
/* Shared declarations for /home/asuzuki/act3/sc/frame.c (TU 021).
 * Profile evidence: 2.9-ee-991111-01 frontend (nop;nop before div.s) without GCSE. */
#include "ee_macros.h"

typedef struct Animation {
    unsigned char pad0[4];
    unsigned short flags;        /* 0x04 */
    unsigned char pad6[5];
    unsigned char first_frame;   /* 0x0b */
} Animation;

typedef union FrameInput {
    unsigned long long bits;
    struct { unsigned int other; short y, x; } axes;
} FrameInput;

/* Motion/frame state of a unit (lives at unit + 0x50). */
typedef struct Frame {
    float current;               /* 0x000 */
    float end;                   /* 0x004 */
    float speed;                 /* 0x008 */
    unsigned char pad0c[12];
    float step;                  /* 0x018 */
    float direction;             /* 0x01c */
    unsigned char pad20[4];
    int *flags;                  /* 0x024 */
    unsigned char pad28[4];
    Animation *animation;        /* 0x02c */
    unsigned char pad30[8];
    struct Frame *rider;         /* 0x038 */
    short motion;                /* 0x03c */
    unsigned char pad3e[6];
    float angle;                 /* 0x044 */
    unsigned char pad48[8];
    float x, y, z;               /* 0x050 */
    unsigned char pad5c[244];
    float pivot_x, pivot_y, pivot_z; /* 0x150 */
    unsigned char pad15c[52];
    unsigned char active;        /* 0x190 */
    unsigned char pad191[3];
    unsigned int controls;       /* 0x194 */
    FrameInput input;            /* 0x198 */
    unsigned char pad1a0[28];
    float input_direction;       /* 0x1bc */
    unsigned char pad1c0[4];
    float distance;              /* 0x1c4 */
    float target_direction;      /* 0x1c8 */
} Frame;

typedef struct FrameUnit {
    unsigned char bytes[80];
    Frame frame;
} FrameUnit;

extern int gGameMode;
extern void bow_action(Frame *frame);
extern void normal_action(FrameUnit *unit);
extern void run_frame(Frame *frame);
extern void set_motion_effect(FrameUnit *unit);
extern void msSeOffId(int, int);
extern void AppearUnitItem(FrameUnit *unit);
extern void check_status(FrameUnit *unit);
extern int attack_action(FrameUnit *unit);
extern int CheckOfViewEmergency(void);

#endif
