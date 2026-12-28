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
    int z0, z1, x0, x1, z;
    BaseCell *base;
    float x, zf;

    stage_calc_wview_clip_corner(corner);
    EE_VU0_XZ_BOUNDS5(bounds, corner[0], corner[1], corner[2], corner[3], pos);
    scale[0] = 0.002f;
    scale[1] = 159.0f;
    EE_VU0_SCALE_CLAMP_FTOI0(cell, bounds, scale);
    Draw_cell[0] = cell[3];
    Draw_cell[1] = cell[0];
    Draw_cell[2] = cell[1];
    Draw_cell[3] = cell[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* Include the adjacent cells around the moving eye. The per-cell
       planes still make the final selection. Each row has 160 quads. */
    if (Draw_cell[0] > 0) --Draw_cell[0];
    if (Draw_cell[1] < 159) ++Draw_cell[1];
    if (Draw_cell[2] > 0) --Draw_cell[2];
    if (Draw_cell[3] < 159) ++Draw_cell[3];
#endif
    x0 = Draw_cell[0] / 10;
    x1 = Draw_cell[1] / 10;
    z0 = Draw_cell[2] / 10;
    z1 = Draw_cell[3] / 10;
    make_stage_clip_matrix();
    stage_init_link();
    base = Stg_basep;
    z = Draw_cell[2];
    base += Draw_cell[0] + z * 161;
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
