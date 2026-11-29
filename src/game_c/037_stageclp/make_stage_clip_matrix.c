#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define DW2_CLIP_HH 280.0f
#else
#define DW2_CLIP_HH 240.0f
#endif
/* stageclp.c: make_stage_clip_matrix */
#include "037_stageclp.h"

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
    setScreenClipMatrix(SCRNCLIP2, 2043.0f, height, PROJECTION, gResH / 640.0f, gResV / 480.0f,
                        2048.0f, 2048.0f, 1.0f, 65000.0f, 64.0f, Far_plus + 6000.0f);
#if DW2_PLATFORM == DW2_PLATFORM_PC
    /* PC: the view volume of a wide picture (16:9, 21:9) is wider by its columns on each side */
    setViewVolumeClipMatrix(clip, 317.0f + (float)dw2_pc_wide(), DW2_CLIP_HH, PROJECTION, 64.0f, Far_plus + 5000.0f);
#else
    setViewVolumeClipMatrix(clip, 317.0f, DW2_CLIP_HH, PROJECTION, 64.0f, Far_plus + 5000.0f);
#endif
    sceVu0MulMatrix(GsWCMATRIX1, clip, GsWVMATRIX);
    setViewVolumeClipMatrix(clip, 2043.0f, height, PROJECTION, 64.0f, Far_plus + 6000.0f);
    sceVu0MulMatrix(GsWCMATRIX2, clip, GsWVMATRIX);
    set_mat2vu0reg(GsWCMATRIX1, GsWCMATRIX2);
}
