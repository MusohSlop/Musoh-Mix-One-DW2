#ifndef DW2_037_STAGECLP_H
#define DW2_037_STAGECLP_H
/* Shared declarations for /home/asuzuki/act3/sc/stageclp.c (TU 037). */
#include "ee_macros.h"

typedef float VuVector[4] __attribute__((aligned(16)));
typedef float VuMatrix[4][4] __attribute__((aligned(16)));

extern void sceVu0MulMatrix(VuMatrix m0, VuMatrix m1, VuMatrix m2);
extern float tanf(float);
extern float GetViewFov(void);

extern float Far_plus;
extern float PROJECTION;
extern volatile int gResV;
extern VuMatrix GsVWMATRIX;

/* Draw-link node in scratchpad (0x70000000..0x70002260), 20 bytes. */
typedef struct StageLink {
    void *object;               /* 0x00 */
    int type;                   /* 0x04 */
    struct StageLink *next;     /* 0x08 */
    float z;                    /* 0x0c */
    int pad;
} StageLink;

extern StageLink *NowDtLink;
extern StageLink *StLink;
extern StageLink *StSciLink;
extern StageLink *BsStLink;
extern StageLink *BsSciLink;
extern VuMatrix GsWCMATRIX1;
extern VuMatrix GsWCMATRIX2;
extern void draw_stage_by_link_base(StageLink *, StageLink *);

/* Append object to the opaque draw list; flush the scratchpad list when full.
   Written against the global (not a local copy): 990721 gcse then keeps the
   NowDtLink load for the node stores and a reaching copy for the list ops. */
static __inline__ void stage_push_link(void *object, int type)
{
    NowDtLink->object = object;
    NowDtLink->next = 0;
    NowDtLink->type = type;
    if (StLink == 0) {
        StLink = NowDtLink;
        BsStLink = NowDtLink;
    } else {
        StLink->next = NowDtLink;
        StLink = NowDtLink;
    }
    NowDtLink++;
    if ((unsigned int)NowDtLink > 0x70002260) {
        draw_stage_by_link_base(BsStLink, BsSciLink);
        NowDtLink = (StageLink *)0x70000000;
        StLink = 0;
        StSciLink = 0;
        BsStLink = 0;
        BsSciLink = 0;
        ee_vu0_load_wc_matrices(GsWCMATRIX1, GsWCMATRIX2);
    }
}

#endif
