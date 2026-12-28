/* The map query also selects next tick's animated stage objects.
   A cinematic zoom may only change the screen and polygon matrices. */
#include <assert.h>
#include <string.h>
#define sceVu0MulMatrix dw2m_MulMatrix
#include "../../src/game_c/037_stageclp/make_stage_clip_matrix.c"

VuMatrix GsWVMATRIX, GsVWMATRIX, GsWCMATRIX1, GsWCMATRIX2, SCRNCLIP2;
float PROJECTION, dw2_picture_projection, Far_plus = 13000.0f;
volatile int gResH = 640, gResV = DW2_REGION >= DW2_REGION_EU ? 256 : 216;
static int pad;

int dw2_pc_wide(void) { return pad; }
void dw2_scene_stage_bounds(dw2_stage_view *bounds, float projection)
{
    assert(projection == PROJECTION);
    assert(bounds->width == 321.0f + pad);
    assert(bounds->height == DW2_CLIP_HH + 1);
    bounds->back = 96;
}

/* Record the inputs. Multiplication by the identity view preserves them. */
void setScreenClipMatrix(VuMatrix m, float w, float h, float proj, float sx, float sy,
                         float cx, float cy, float zscale, float zmax, float near_z, float far_z)
{
    ee_unit_matrix(m);
    m[0][0] = proj;
}
void setViewVolumeClipMatrix(VuMatrix m, float w, float h, float proj, float near_z, float far_z)
{
    ee_unit_matrix(m);
    m[0][0] = proj;
    m[1][0] = near_z;
    m[1][1] = far_z;
}
void set_mat2vu0reg(VuMatrix first, VuMatrix second)
{
    assert(first == GsWCMATRIX1 && second == GsWCMATRIX2);
}

static void check(float projection)
{
    VuMatrix corners, zoomed, coarse;
    float back = sizeof(void *) == 8 ? 96.0f : 0.0f;
    float far_z = Far_plus + 5000.0f;
    float span = (far_z + back) / projection;
    PROJECTION = dw2_picture_projection = projection;
    stage_calc_wview_clip_corner(corners);
    assert(corners[0][0] == -span * (321.0f + pad));
    assert(corners[0][1] == -span * (DW2_CLIP_HH + 1));
    assert(corners[3][0] == -corners[0][0] && corners[3][1] == -corners[0][1]);
    make_stage_clip_matrix();
    memcpy(coarse, GsWCMATRIX1, sizeof(coarse));

    if (pad) dw2_picture_projection = 400.0f * dw2_event_zoom(pad, gResV);
    stage_calc_wview_clip_corner(zoomed);
    make_stage_clip_matrix();
    assert(!memcmp(corners, zoomed, sizeof(corners)));
    assert(!memcmp(coarse, GsWCMATRIX1, sizeof(coarse)));
    assert(GsWCMATRIX1[0][0] == PROJECTION);
    assert(GsWCMATRIX1[1][0] == 64.0f + back && GsWCMATRIX1[1][1] == far_z + back);
    assert(GsWCMATRIX2[0][0] == dw2_picture_projection);
    assert(SCRNCLIP2[0][0] == dw2_picture_projection);
}

int main(void)
{
    const int widths[] = {0, 64, 107, 240};
    ee_unit_matrix(GsWVMATRIX);
    ee_unit_matrix(GsVWMATRIX);
    for (unsigned i = 0; i < sizeof(widths) / sizeof(*widths); ++i) {
        pad = widths[i];
        check(400.0f);
        check(300.0f);
    }
    return 0;
}
