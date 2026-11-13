#include "037_stageclp.h"

extern void *NowDtLink;
extern void *StLink;
extern void *StSciLink;
extern void *BsStLink;
extern void *BsSciLink;
extern VuMatrix GsWCMATRIX1;
extern VuMatrix GsWCMATRIX2;
extern int Draw_cell[4];
extern void water_object_clip2(int);
extern void general_object_clip2(int, int, int, int, int);
extern void draw_stage_by_link_object(void *, int);

void stage_clip_and_draw_transparent(void)
{
    int x0, z0, x1, z1;

    z1 = Draw_cell[3] / 10;
    z0 = Draw_cell[1] / 10;
    x1 = Draw_cell[2] / 10;
    x0 = Draw_cell[0] / 10;
    NowDtLink = (void *)0x70000000;
    StLink = 0;
    StSciLink = 0;
    BsStLink = 0;
    BsSciLink = 0;
    ee_vu0_load_wc_matrices(GsWCMATRIX1, GsWCMATRIX2);
    water_object_clip2(1);
    general_object_clip2(x0, x1, z0, z1, 2);
    general_object_clip2(x0, x1, z0, z1, 1);
    draw_stage_by_link_object(BsStLink, 1);
}
