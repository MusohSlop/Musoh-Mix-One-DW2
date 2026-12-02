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
    float w;                    /* 0x10 */
} StageLink;

extern StageLink *NowDtLink;
extern StageLink *StLink;
extern StageLink *StSciLink;
extern StageLink *BsStLink;
extern StageLink *BsSciLink;
extern VuMatrix GsWCMATRIX1;
extern VuMatrix GsWCMATRIX2;
extern void draw_stage_by_link_base(StageLink *, StageLink *);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (native plan Step 9.2): the draw-link list lives in memory of the port's (port/src/ps2mem.c, outside the RAM
   window) instead of the scratchpad, with the same room: the nodes from 0x70000000 up to the one that starts at
   0x70002260, 441 of them. Only the CPU reads the list. */
extern StageLink *dw2_stage_link_last;
extern StageLink *dw2_stage_link_start(unsigned int node_size);
#define STAGE_LINK_START dw2_stage_link_start(sizeof(StageLink))
#define STAGE_LINK_FULL(link) ((link) > dw2_stage_link_last)
#endif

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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (STAGE_LINK_FULL(NowDtLink)) {
        draw_stage_by_link_base(BsStLink, BsSciLink);
        NowDtLink = STAGE_LINK_START;
#else
    if ((unsigned int)NowDtLink > 0x70002260) {
        draw_stage_by_link_base(BsStLink, BsSciLink);
        NowDtLink = (StageLink *)0x70000000;
#endif
        StLink = 0;
        StSciLink = 0;
        BsStLink = 0;
        BsSciLink = 0;
        ee_vu0_load_wc_matrices(GsWCMATRIX1, GsWCMATRIX2);
    }
}

/* Statement-macro form of stage_push_link for functions whose original keeps several
   complete copies of the append + flush (general_object_clip2): each expansion gets its own
   EE_VU0_LOAD_WC_MATRICES asm, so cross-jumping does not merge the copies. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#define STAGE_PUSH_LINK(obj, link_type) { \
    NowDtLink->object = (obj); \
    NowDtLink->next = 0; \
    NowDtLink->type = (link_type); \
    if (StLink == 0) { \
        StLink = NowDtLink; \
        BsStLink = NowDtLink; \
    } else { \
        StLink->next = NowDtLink; \
        StLink = NowDtLink; \
    } \
    NowDtLink++; \
    if (STAGE_LINK_FULL(NowDtLink)) { \
        draw_stage_by_link_base(BsStLink, BsSciLink); \
        NowDtLink = STAGE_LINK_START; \
        StLink = 0; \
        StSciLink = 0; \
        BsStLink = 0; \
        BsSciLink = 0; \
        EE_VU0_LOAD_WC_MATRICES(GsWCMATRIX1, GsWCMATRIX2); \
    } \
}
#else
#define STAGE_PUSH_LINK(obj, link_type) { \
    NowDtLink->object = (obj); \
    NowDtLink->next = 0; \
    NowDtLink->type = (link_type); \
    if (StLink == 0) { \
        StLink = NowDtLink; \
        BsStLink = NowDtLink; \
    } else { \
        StLink->next = NowDtLink; \
        StLink = NowDtLink; \
    } \
    NowDtLink++; \
    if ((unsigned int)NowDtLink > 0x70002260) { \
        draw_stage_by_link_base(BsStLink, BsSciLink); \
        NowDtLink = (StageLink *)0x70000000; \
        StLink = 0; \
        StSciLink = 0; \
        BsStLink = 0; \
        BsSciLink = 0; \
        EE_VU0_LOAD_WC_MATRICES(GsWCMATRIX1, GsWCMATRIX2); \
    } \
}
#endif

/* Append object to the scissor (scissor != 0) or opaque draw list with its z/w keys. */
static __inline__ void stage_push_link_zw(void *object, int type, int scissor, float z, float w)
{
    NowDtLink->object = object;
    NowDtLink->z = z;
    NowDtLink->w = w;
    NowDtLink->next = 0;
    NowDtLink->type = type;
    if (scissor) {
        if (StSciLink == 0) {
            StSciLink = NowDtLink;
            BsSciLink = NowDtLink;
        } else {
            StSciLink->next = NowDtLink;
            StSciLink = NowDtLink;
        }
    } else {
        if (StLink == 0) {
            StLink = NowDtLink;
            BsStLink = NowDtLink;
        } else {
            StLink->next = NowDtLink;
            StLink = NowDtLink;
        }
    }
    NowDtLink++;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (STAGE_LINK_FULL(NowDtLink)) {
        draw_stage_by_link_base(BsStLink, BsSciLink);
        NowDtLink = STAGE_LINK_START;
#else
    if ((unsigned int)NowDtLink > 0x70002260) {
        draw_stage_by_link_base(BsStLink, BsSciLink);
        NowDtLink = (StageLink *)0x70000000;
#endif
        StLink = 0;
        StSciLink = 0;
        BsStLink = 0;
        BsSciLink = 0;
        ee_vu0_load_wc_matrices(GsWCMATRIX1, GsWCMATRIX2);
    }
}

/* Inline copy of the exact init_stglink_pointer: empty draw lists, matrices into VF1..VF8. */
static __inline__ void stage_init_link(void)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    NowDtLink = STAGE_LINK_START;
#else
    NowDtLink = (StageLink *)0x70000000;
#endif
    StLink = 0;
    StSciLink = 0;
    BsStLink = 0;
    BsSciLink = 0;
    ee_vu0_load_wc_matrices(GsWCMATRIX1, GsWCMATRIX2);
}

#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
extern int dw2_pc_wide(void);   /* port/src/services.c: columns a wide picture has on each side of the 640 */
#endif
/* Inline copy of the exact calc_wview_clip_corner (inlined into stage_clip_and_draw; the
   out-of-line copy is emitted after it, as for the other inline helpers of this file).
   Native division: built with 2.9-ee-990721-divnop, which prints the nop;nop prefix. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"
#endif
static __inline__ void stage_calc_wview_clip_corner(VuMatrix out)
{
    VuVector corner;
    VuMatrix m;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* DRAW DISTANCE, WIDER FIELD OF VIEW (0x253d24): the stage is kept for the whole angle of view, not half */
    float half = GetViewFov() * ((MOD_ON(DRAW_DISTANCE) || MOD_ON(FOV)) ? 1.0f : 0.5f);
#else
    float half = GetViewFov() * 0.5f;
#endif
    float z = Far_plus + 5000.0f;
#if DW2_PLATFORM == DW2_PLATFORM_PC
    /* PC: a wide picture (16:9, 21:9) shows more of the stage at the sides (004_view/SetView.c) */
    float x = z * tanf(half) * (640.0f + 2.0f * (float)dw2_pc_wide()) / 640.0f;
#else
    float x = z * tanf(half);
#endif
    float y = z / PROJECTION * (gResV + 2);

    ee_unit_matrix(m);
    corner[0] = x;
    corner[1] = y;
    corner[2] = z;
    corner[3] = 1.0f;
    ee_copy16(m[0], corner);
    m[0][0] = -x;
    m[0][1] = 0.0f;
    ee_copy16(m[1], corner);
    m[1][1] = 0.0f;
    ee_copy16(m[2], corner);
    m[2][0] = -x;
    ee_copy16(m[3], corner);
    sceVu0MulMatrix(out, GsVWMATRIX, m);
}

/* Inline copies of the exact vu0_getBoundingBoxVec / vu0_clip4boundingBox4WCMATRIX1/2
   (inlined into fix_object_clip2 and general_object_clip2). */
static __inline__ void stage_bbox_vec(void *lo, void *hi)
{
    ee_vu0_bbox_corners(lo, hi);
}

static __inline__ long stage_bbox_clip1(void)
{
    int first, second;

    ee_vu0_clip_bbox8_wcm1(&first, &second);
    return ((long)first << 24) | second;
}

static __inline__ long stage_bbox_clip2(void)
{
    int first, second;

    ee_vu0_clip_bbox8_wcm2(&first, &second);
    return ((long)first << 24) | second;
}

/* Classify a box from its CLIP flags against both matrices: 0 = outside, 1 = draw,
   2 = draw with scissoring (unless attr bit 0x1000 forbids it). One scissor assignment per
   condition, as in the exact set_drawing_mode (out-of-line copy of this classification). */
static __inline__ int stage_bbox_type(long clip1, long clip2, unsigned int attr)
{
    int type = 0;

    if ((clip1 | 0xffffbefbefbefbefL) != -1 && (clip1 | 0xffff7df7df7df7dfL) != -1 &&
        (clip1 | 0xfffffbefbefbefbeL) != -1 && (clip1 | 0xfffff7df7df7df7dL) != -1 &&
        (clip1 | 0xffffefbefbefbefbL) != -1 && (clip1 | 0xffffdf7df7df7df7L) != -1) {
        if ((clip1 & 0x820820820820L) && clip2)
            type = (attr & 0x1000) ? 1 : 2;
        else if ((clip1 & 0x041041041041L) && (clip2 & 0x041041041041L))
            type = (attr & 0x1000) ? 1 : 2;
        else if ((clip1 & 0x082082082082L) && (clip2 & 0x082082082082L))
            type = (attr & 0x1000) ? 1 : 2;
        else if ((clip1 & 0x104104104104L) && (clip2 & 0x104104104104L))
            type = (attr & 0x1000) ? 1 : 2;
        else if ((clip1 & 0x208208208208L) && (clip2 & 0x208208208208L))
            type = (attr & 0x1000) ? 1 : 2;
        else
            type = 1;
    }
    return type;
}

/* Same classification written with one || chain and a single scissor assignment
   (general_object_clip2 scores 30 with it, 41 with the per-condition form above). */
static __inline__ int stage_bbox_type_or(long clip1, long clip2, unsigned int attr)
{
    int type = 0;

    if ((clip1 | 0xffffbefbefbefbefL) != -1 && (clip1 | 0xffff7df7df7df7dfL) != -1 &&
        (clip1 | 0xfffffbefbefbefbeL) != -1 && (clip1 | 0xfffff7df7df7df7dL) != -1 &&
        (clip1 | 0xffffefbefbefbefbL) != -1 && (clip1 | 0xffffdf7df7df7df7L) != -1) {
        if (((clip1 & 0x820820820820L) && clip2) ||
            ((clip1 & 0x041041041041L) && (clip2 & 0x041041041041L)) ||
            ((clip1 & 0x082082082082L) && (clip2 & 0x082082082082L)) ||
            ((clip1 & 0x104104104104L) && (clip2 & 0x104104104104L)) ||
            ((clip1 & 0x208208208208L) && (clip2 & 0x208208208208L)))
            type = (attr & 0x1000) ? 1 : 2;
        else
            type = 1;
    }
    return type;
}

#endif
