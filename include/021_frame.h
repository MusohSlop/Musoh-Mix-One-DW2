#ifndef DW2_021_FRAME_H
#define DW2_021_FRAME_H
/* Shared declarations for /home/asuzuki/act3/sc/frame.c (TU 021).
 * renew_frame: 990721 frontend with ee_div_s (matches); revise_angle scores best under
 * 991111-01 -fno-gcse (nonmatching). */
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

/* One entry of a unit's motion table (16 bytes). */
typedef struct MotionEntry {
    int flags;                   /* 0x00 */
    int param;                   /* 0x04 */
    unsigned char next;          /* 0x08 */
    unsigned char blend;         /* 0x09 */
    unsigned char pad0a[6];
} MotionEntry;

/* Ride link of a mounted unit (fields used here). */
typedef struct RideHorse {
    unsigned char pad0[16];
    float dx;                    /* 0x10 */
    unsigned char pad14[4];
    float dz;                    /* 0x18 */
    unsigned char pad1c[112];
    unsigned char moved;         /* 0x8c */
    unsigned char pad8d[3];
    float angle;                 /* 0x90 */
    unsigned char pad94[1292];
    float head_angle;            /* 0x5a0 */
} RideHorse;
struct Frame;
typedef struct RideInfo {
    unsigned char pad0[12];
    RideHorse *horse;            /* 0x0c */
    unsigned char pad10[8];
    struct Frame *body;          /* 0x18 */
    unsigned char pad1c[0x21d8 - 0x1c];
    int locked;                  /* 0x21d8 */
} RideInfo;

/* Motion/frame state of a unit (lives at unit + 0x50). */
typedef struct Frame {
    float current;               /* 0x000 */
    float end;                   /* 0x004 */
    float speed;                 /* 0x008 */
    unsigned char pad0c[12];
    float step;                  /* 0x018 */
    float direction;             /* 0x01c */
    MotionEntry *motions;        /* 0x020 */
    MotionEntry *entry;          /* 0x024 */
    unsigned char pad28[4];
    Animation *animation;        /* 0x02c */
    int motion_set;              /* 0x030 */
    RideInfo *ride;              /* 0x034 */
    struct Frame *rider;         /* 0x038 */
    short motion;                /* 0x03c */
    short next_motion;           /* 0x03e */
    unsigned char pad40[4];
    float angle;                 /* 0x044 */
    unsigned char pad48[8];
    float x, y, z, w;            /* 0x050 */
    unsigned char pad60[240];
    float pivot_x, pivot_y, pivot_z, pivot_w; /* 0x150 */
    float prev[4];               /* 0x160 */
    unsigned char pad170[30];
    signed char kind;            /* 0x18e */
    unsigned char pad18f;
    unsigned char active;        /* 0x190 */
    unsigned char pad191[2];
    unsigned char alt_motion;    /* 0x193 */
    unsigned int controls;       /* 0x194 */
    FrameInput input;            /* 0x198 */
    unsigned char pad1a0[28];
    float input_direction;       /* 0x1bc */
    float wait;                  /* 0x1c0 */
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
extern void revise_angle(Frame *frame);
extern void set_motion(int motion, Frame *frame, float blend);
extern void set_interpolate_motion(int set, RideInfo *ride, int, int, int);
extern void check_move(Frame *frame);
extern float fmodf(float, float);
extern int CollisionDetectLine(float *hit, float *normal, float *from, float *to, int mode);

#endif
