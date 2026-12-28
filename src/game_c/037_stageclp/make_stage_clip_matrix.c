#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define DW2_CLIP_HH 280.0f
#else
#define DW2_CLIP_HH 240.0f
#endif
/* stageclp.c: make_stage_clip_matrix */
#include "037_stageclp.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_event_view.h"
#else
#define dw2_picture_projection PROJECTION
#endif

extern VuMatrix SCRNCLIP2;
extern VuMatrix GsWCMATRIX1;
extern VuMatrix GsWCMATRIX2;
extern VuMatrix GsWVMATRIX;
extern volatile int gResH;
extern void setScreenClipMatrix(VuMatrix m, float w, float h, float proj, float sx, float sy,
                                float cx, float cy, float zscale, float zmax, float near_z, float far_z);
extern void setViewVolumeClipMatrix(VuMatrix m, float w, float h, float proj, float near_z, float far_z);
extern void set_mat2vu0reg(VuMatrix m1, VuMatrix m2);

void make_stage_clip_matrix(void)
{
    VuMatrix clip;
    float height;

    height = 2040.0f;
    setScreenClipMatrix(SCRNCLIP2, 2043.0f, height, dw2_picture_projection, gResH / 640.0f, gResV / 480.0f,
                        2048.0f, 2048.0f, 1.0f, 65000.0f, 64.0f, Far_plus + 6000.0f);
#if DW2_PLATFORM == DW2_PLATFORM_PC
    dw2_stage_view bounds = stage_view();
    /* The coarse test sets the animation bits consumed by
       every_stage_anim_renew. Keep it on the simulation view so flags
       keep moving during a close-up. Screen and polygon clipping above
       and below use the narrower picture. Offset both depth planes
       with the apex so their positions in the world stay fixed. */
    setViewVolumeClipMatrix(clip, bounds.width, bounds.height, PROJECTION,
                            64.0f + bounds.back, Far_plus + 5000.0f + bounds.back);
    clip[3][2] += bounds.back * clip[2][2];
    clip[3][3] = bounds.back;
#else
    setViewVolumeClipMatrix(clip, 317.0f, DW2_CLIP_HH, PROJECTION, 64.0f, Far_plus + 5000.0f);
#endif
    sceVu0MulMatrix(GsWCMATRIX1, clip, GsWVMATRIX);
    setViewVolumeClipMatrix(clip, 2043.0f, height, dw2_picture_projection, 64.0f, Far_plus + 6000.0f);
    sceVu0MulMatrix(GsWCMATRIX2, clip, GsWVMATRIX);
    set_mat2vu0reg(GsWCMATRIX1, GsWCMATRIX2);
}
