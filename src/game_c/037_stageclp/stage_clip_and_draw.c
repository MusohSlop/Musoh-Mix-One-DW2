#include "037_stageclp.h"

extern int Draw_cell[4];
extern struct BaseCell *Stg_basep;
extern void mark_field2(struct BaseCell *cell, float x, float z);
extern void make_stage_clip_matrix(void);
extern void fix_object_clip2(int x0, int z0, int x1, int z1);
extern void general_object_clip2(int x0, int z0, int x1, int z1, int mode);
extern void water_object_clip2(int mode);
extern void vertex_anim_object_clip2(void);
extern void draw_stage_by_link_object(StageLink *, int);

typedef struct BaseCell {
    unsigned char pad[24];
} BaseCell;

/* Clip the stage against the view: draw-cell range from the far-plane corners and the
   camera position, then queue field cells, fixed objects and general objects. */
void stage_clip_and_draw(VuVector pos)
{
    VuMatrix corner;
    VuVector bounds;
    VuVector scale;
    int cell[4];
    int x0, z0, x1, z1, z;
    BaseCell *base;
    float x, zf;

    stage_calc_wview_clip_corner(corner);
    /* Original: one VU0 block (5 lqc2, vmax.xz x4, vmini.xz x4, vmr32.yw, sqc2) and one
       (vmulx, vmaxx vf0x, vminiy, vftoi0); no ee_macros.h primitive yet, so plain C here. */
    bounds[0] = bounds[3] = pos[0];
    bounds[2] = bounds[1] = pos[2];
    for (z = 0; z < 4; z++) {
        if (corner[z][0] > bounds[0]) bounds[0] = corner[z][0];
        if (corner[z][0] < bounds[3]) bounds[3] = corner[z][0];
        if (corner[z][2] > bounds[2]) bounds[2] = corner[z][2];
        if (corner[z][2] < bounds[1]) bounds[1] = corner[z][2];
    }
    scale[0] = 0.002f;
    scale[1] = 159.0f;
    for (z = 0; z < 4; z++) {
        x = bounds[z] * scale[0];
        if (x < 0.0f) x = 0.0f;
        if (x > scale[1]) x = scale[1];
        cell[z] = x;
    }
    Draw_cell[0] = cell[3];
    Draw_cell[1] = cell[0];
    Draw_cell[3] = cell[2];
    Draw_cell[2] = cell[1];
    x0 = Draw_cell[0] / 10;
    x1 = Draw_cell[1] / 10;
    z1 = Draw_cell[3] / 10;
    z0 = Draw_cell[2] / 10;
    make_stage_clip_matrix();
    stage_init_link();
    z = Draw_cell[2];
    base = &Stg_basep[Draw_cell[0] + z * 161];
    x = Draw_cell[0] * 500.0f;
    zf = z * 500.0f;
    for (; z <= Draw_cell[3]; z++) {
        mark_field2(base, x, zf);
        base += 161;
        zf += 500.0f;
    }
    fix_object_clip2(x0, z0, x1, z1);
    draw_stage_by_link_base(BsStLink, BsSciLink);
    stage_init_link();
    general_object_clip2(x0, z0, x1, z1, 0);
    water_object_clip2(0);
    vertex_anim_object_clip2();
    draw_stage_by_link_object(BsStLink, 0);
}
