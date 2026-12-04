#include "frame_parity.h"
#ifndef DW2_021_FRAME_H
#define DW2_021_FRAME_H
/* Shared declarations for /home/asuzuki/act3/sc/frame.c (TU 021).
 * renew_frame: 990721 frontend with ee_div_s (matches); revise_angle scores best under
 * 991111-01 -fno-gcse (nonmatching). */
#include "ee_macros.h"

typedef struct Animation {
    int cond;                    /* 0x00: >= 0 control bits required, < 0 bits (<<10) that must be clear */
    unsigned short flags;        /* 0x04 */
    unsigned char from;          /* 0x06: motion this entry chains from */
    unsigned char window;        /* 0x07 */
    unsigned char pad8[2];
    unsigned char start_frame;   /* 0x0a */
    unsigned char first_frame;   /* 0x0b */
    unsigned char pad0c[9];
    unsigned char voice;         /* 0x15: voice mode (0, 1: random) */
    unsigned char voice_frame;   /* 0x16 */
    unsigned char pad17[9];
} Animation;                     /* 32 bytes */

typedef union FrameInput {
    unsigned long long bits;
    struct { unsigned int other; short y, x; } axes;
    unsigned short half[4];
} FrameInput;

/* One entry of a unit's motion table (16 bytes). */
typedef struct MotionEntry {
    int flags;                   /* 0x00 */
    int param;                   /* 0x04 */
    unsigned char next;          /* 0x08 */
    unsigned char blend;         /* 0x09 */
    unsigned short se;           /* 0x0a */
    unsigned short se_frame;     /* 0x0c */
    unsigned char pad0e[2];
} MotionEntry;

/* 64-bit view of an entry's flag words (normal_action's mask == value tests read it with ld). */
typedef union MotionBits {
    MotionEntry e;
    unsigned long bits;
} MotionBits;

/* Ride link of a mounted unit (fields used here). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the horse model's coordinate nodes (009_gsfunc GsCoord, 0xa0 bytes on x86-64): dirty at 0x98, node 1 at
   0xa0, node 10 at 0x640 */
typedef struct RideMount {
    unsigned char pad0[16];
    float dx;                    /* 0x10 */
    unsigned char pad14[4];
    float dz;                    /* 0x18 */
    unsigned char pad1c[__SIZEOF_POINTER__ == 8 ? 124 : 112];
    unsigned char moved;         /* 0x8c */
    unsigned char pad8d[__SIZEOF_POINTER__ == 8 ? 7 : 3];
    float angle;                 /* 0x90 */
    unsigned char pad94[__SIZEOF_POINTER__ == 8 ? 0x640 - 0xa4 : 1292];
    float head_angle;            /* 0x5a0 */
} RideMount;
#else
typedef struct RideMount {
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
} RideMount;
#endif
struct Frame;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct RideInfo { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8]; void *dw2_p8;
    RideMount *horse;            /* 0x0c */
    unsigned char pad10[0]; void *dw2_p10[2];
    struct Frame *body;          /* 0x18 */
    unsigned char pad1c[0]; void *dw2_p1c; unsigned char dw2_pad1c_20[16]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad1c_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad1c_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad1c_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad1c_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad1c_2128[8];
    char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float depth;                 /* 0x2130 */
    unsigned char pad2134[20]; void *dw2_p2148; unsigned char dw2_pad2134_214c[28]; void *dw2_p2168; unsigned char dw2_pad2134_216c[28]; void *dw2_p2188; unsigned char dw2_pad2134_218c[28]; void *dw2_p21a8; unsigned char dw2_pad2134_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad2134_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad2134_21c4[18];
    short side;                  /* 0x21d6 */
    int locked;                  /* 0x21d8 */
    unsigned int flags;          /* 0x21dc: bits 5-6 ground type */
} RideInfo;
#else
typedef struct RideInfo {
    unsigned char pad0[12];
    RideMount *horse;            /* 0x0c */
    unsigned char pad10[8];
    struct Frame *body;          /* 0x18 */
    unsigned char pad1c[0x2130 - 0x1c];
    float depth;                 /* 0x2130 */
    unsigned char pad2134[0x21d6 - 0x2134];
    short side;                  /* 0x21d6 */
    int locked;                  /* 0x21d8 */
    unsigned int flags;          /* 0x21dc: bits 5-6 ground type */
} RideInfo;
#endif

typedef struct MotionSet {
    int pad0;
    unsigned int frames;         /* 0x04 */
} MotionSet;

/* Motion/frame state of a unit (lives at unit + 0x50). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Frame { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float current;               /* 0x000 */
    float end;                   /* 0x004 */
    float speed;                 /* 0x008 */
    float move_angle;            /* 0x00c */
    float move_speed;            /* 0x010 */
    float vy;                    /* 0x014 */
    float step;                  /* 0x018 */
    float direction;             /* 0x01c */
    MotionEntry *motions;        /* 0x020 */
    MotionEntry *entry;          /* 0x024 */
    Animation *animations;       /* 0x028: motions >= 128 index from it */
    Animation *animation;        /* 0x02c */
    struct MotionSet *motion_set; /* 0x030 */
    RideInfo *ride;              /* 0x034 */
    struct Frame *rider;         /* 0x038 */
    short motion;                /* 0x03c */
    short next_motion;           /* 0x03e */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: 16-aligned in 64-bit, as the views that read a vector here have it (m64_views.py; a no-op in 32-bit) */
    char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
#endif
    unsigned char pad40[4];
    float angle;                 /* 0x044 */
    unsigned char pad48[8];
    float x, y, z, w;            /* 0x050 */
    unsigned char pad60[96]; void *dw2_pc0[3]; unsigned char dw2_pad60_cc[4];
    char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float matrix[2][4][4];       /* 0x0d0: local matrices, double-buffered by DW2_FRAME_PARITY */
    float pivot_x, pivot_y, pivot_z, pivot_w; /* 0x150 */
    float prev[4];               /* 0x160 */
    float normal[4];             /* 0x170 */
    float base_y;                /* 0x180 */
    unsigned char pad184[4];
    float ground_y;              /* 0x188 */
    unsigned char pad18c[2];
    signed char kind;            /* 0x18e */
    signed char voice;           /* 0x18f */
    unsigned char active;        /* 0x190 */
    unsigned char pad191;
    unsigned char motion_flags;  /* 0x192 */
    unsigned char alt_motion;    /* 0x193 */
    unsigned int controls;       /* 0x194 */
    FrameInput input;            /* 0x198 */
    unsigned char pad1a0[12];
    void *ground;                /* 0x1ac */
    short press;                 /* 0x1b0 */
    short hold;                  /* 0x1b2 */
    short count;                 /* 0x1b4 */
    short charge;                /* 0x1b6 */
    unsigned char pad1b8[4];
    float input_direction;       /* 0x1bc */
    float wait;                  /* 0x1c0 */
    float distance;              /* 0x1c4 */
    float target_direction;      /* 0x1c8 */
    struct Frame *partner;       /* 0x1cc */
    int view_time;               /* 0x1d0 */
    float view_angle;            /* 0x1d4 */
    unsigned char pad1d8[8];
    int view_count;              /* 0x1e0 */
    float view_base;             /* 0x1e4 */
} Frame;
#else
typedef struct Frame {
    float current;               /* 0x000 */
    float end;                   /* 0x004 */
    float speed;                 /* 0x008 */
    float move_angle;            /* 0x00c */
    float move_speed;            /* 0x010 */
    float vy;                    /* 0x014 */
    float step;                  /* 0x018 */
    float direction;             /* 0x01c */
    MotionEntry *motions;        /* 0x020 */
    MotionEntry *entry;          /* 0x024 */
    Animation *animations;       /* 0x028: motions >= 128 index from it */
    Animation *animation;        /* 0x02c */
    struct MotionSet *motion_set; /* 0x030 */
    RideInfo *ride;              /* 0x034 */
    struct Frame *rider;         /* 0x038 */
    short motion;                /* 0x03c */
    short next_motion;           /* 0x03e */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: 16-aligned in 64-bit, as the views that read a vector here have it (m64_views.py; a no-op in 32-bit) */
    char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
#endif
    unsigned char pad40[4];
    float angle;                 /* 0x044 */
    unsigned char pad48[8];
    float x, y, z, w;            /* 0x050 */
    unsigned char pad60[0x70];
    float matrix[2][4][4];       /* 0x0d0: local matrices, double-buffered by DW2_FRAME_PARITY */
    float pivot_x, pivot_y, pivot_z, pivot_w; /* 0x150 */
    float prev[4];               /* 0x160 */
    float normal[4];             /* 0x170 */
    float base_y;                /* 0x180 */
    unsigned char pad184[4];
    float ground_y;              /* 0x188 */
    unsigned char pad18c[2];
    signed char kind;            /* 0x18e */
    signed char voice;           /* 0x18f */
    unsigned char active;        /* 0x190 */
    unsigned char pad191;
    unsigned char motion_flags;  /* 0x192 */
    unsigned char alt_motion;    /* 0x193 */
    unsigned int controls;       /* 0x194 */
    FrameInput input;            /* 0x198 */
    unsigned char pad1a0[12];
    void *ground;                /* 0x1ac */
    short press;                 /* 0x1b0 */
    short hold;                  /* 0x1b2 */
    short count;                 /* 0x1b4 */
    short charge;                /* 0x1b6 */
    unsigned char pad1b8[4];
    float input_direction;       /* 0x1bc */
    float wait;                  /* 0x1c0 */
    float distance;              /* 0x1c4 */
    float target_direction;      /* 0x1c8 */
    struct Frame *partner;       /* 0x1cc */
    int view_time;               /* 0x1d0 */
    float view_angle;            /* 0x1d4 */
    unsigned char pad1d8[8];
    int view_count;              /* 0x1e0 */
    float view_base;             /* 0x1e4 */
} Frame;
#endif

typedef struct FrameUnit {
    unsigned char bytes[80];
    Frame frame;
} FrameUnit;

extern int gGameMode;
extern void bow_action(Frame *frame);
extern int normal_action(FrameUnit *unit);
extern void run_frame(Frame *frame);
extern void set_motion_effect(FrameUnit *unit);
extern void msSeOffId(int, int);
extern void AppearUnitItem(FrameUnit *unit);
extern void check_status(FrameUnit *unit);
extern int attack_action(FrameUnit *unit);
extern int CheckOfViewEmergency(void);
extern void revise_angle(Frame *frame);
/* Callers load $f12 (blend) before a0 (normal_action) and pass the motion without extension. */
extern void set_motion(float blend, int motion, Frame *frame);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_interpolate_motion(MotionSet *set, RideInfo *ride, int, int, float);
#define set_interpolate_motion(s, r, f, l, flag, t) (set_interpolate_motion)(s, r, f, l, t)   /* (the definition takes no flag) */
#else
extern void set_interpolate_motion(MotionSet *set, RideInfo *ride, int, int, int, float);
#endif
extern void check_move(Frame *frame);
extern float fmodf(float, float);
extern float get_height2(float *pos, float *normal, void **ground, int mode);
extern void set_smoke_bound(RideInfo *ride, float height);
extern unsigned char *pAreaSeHead;
typedef struct FrameMainData {
    unsigned char pad0[0x3e8c];
    int area_se;                 /* 0x3e8c */
    unsigned char pad3e90;
    unsigned char stage;         /* 0x3e91 */
} FrameMainData;
extern FrameMainData maindata;
typedef struct FramePlayerData {
    unsigned char pad0[36];
    Frame *frame;                /* 0x24 */
} FramePlayerData;
extern FramePlayerData gPlayerData;
extern int CollisionDetectLine(float *hit, float *normal, float *from, float *to, int mode);

#endif
