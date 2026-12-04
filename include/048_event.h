#ifndef DW2_048_EVENT_H
#define DW2_048_EVENT_H
/* event.c: event robots (evrob), event camera playback and the event scheduler. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;

typedef struct EvMotionData {
    int reserved;
    int frames;                 /* 0x04 */
} EvMotionData;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the event robot's model is the battle unit (unit_algo_one.c's Unit) and its motion the unit's frame
   at 0x50: their pointers named (0x20-0x38 of the frame), the frame's 0x40 16-aligned as the unit's 0x90 is; the
   robot's list node's pointers named and the model 16-aligned at 0x20 on x86-64 (include/dw2_listobj.h) */
typedef struct EvMotion { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float frame;                /* 0x00 */
    char pad04[0x1c];
    void *dw2_p20[4];
    EvMotionData *data;         /* 0x30 */
    void *dw2_p34;
    struct EvMotion *weapon;    /* 0x38: horse / weapon motion */
    char gap3c[4];
    char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char dw2_gap40[4];
    float angle;                /* 0x44 */
    char gap48[8];
    float position[4];          /* 0x50 */
} EvMotion;
#else
typedef struct EvMotion {
    float frame;                /* 0x00 */
    char pad04[0x2c];
    EvMotionData *data;         /* 0x30 */
    char pad34[4];
    struct EvMotion *weapon;    /* 0x38: horse / weapon motion */
    char gap3c[8];
    float angle;                /* 0x44 */
    char gap48[8];
    float position[4];          /* 0x50 */
} EvMotion;
#endif

typedef struct EvModel {
    char pad[0x14];
    u8 id, pad15, visible, kind, pad18, pad19, state, pad1b, flag1c, flag1d;   /* 0x14 */
    char pad1e[7];
    u8 model, a, b, type, flag29, c;                                           /* 0x25 */
    char gap[0x25];
    EvMotion motion;            /* 0x50 */
} EvModel;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Evrob {
    char header[0x8];
    void *dw2_next, *dw2_prev;
    EvModel model;              /* 0x10 (0x20 on x86-64) */
} Evrob;
#else
typedef struct Evrob {
    char header[0x10];
    EvModel model;              /* 0x10 */
} Evrob;
#endif

extern Evrob *EvrobLiveID[50];
extern u8 EndEventDeadFlag_rob;

extern int fptosi(float value);
extern void KillHorse(EvMotion *horse);
extern void UnlinkList(void *object);
extern void run_frame(EvMotion *motion);
extern void set_motion_effect(EvModel *model);
extern void change_motion_type(EvMotion *motion, int type);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_next_motion(int motion, EvMotion *work, float frame);   /* as defined: the float last */
#define set_next_motion(f, m, w) (set_next_motion)(m, w, f)
#else
extern void set_next_motion(float frame, int motion, EvMotion *work);
#endif

#endif
