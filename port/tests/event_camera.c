/* A scripted shot changes the image. It must leave the volume used by
   footsteps and dust, and the chase camera's angular limits, untouched. */
#include <assert.h>
#include <string.h>
#define sceVu0OuterProduct dw2m_OuterProduct
#define sceVu0Normalize dw2m_Normalize
#define sceVu0TransMatrix dw2m_TransMatrix
#define sceVu0InversMatrix dw2m_InversMatrix
#define sceVu0MulMatrix dw2m_MulMatrix
#define sceVu0ViewScreenMatrix dw2m_ViewScreenMatrix
#define sceVu0ScaleVector dw2m_ScaleVector
#define sceVu0ApplyMatrix dw2m_ApplyMatrix

void PopOfViewData(void);
#include "../../src/game_c/004_view/SetView.c"

View GameView;
VuMatrix GsWVMATRIX, GsVWMATRIX, GsVCMATRIX, GsWSMATRIX, GsWCMATRIX;
int StackViewID, gGameMode, dw2_mods[DW2_MOD_COUNT];
float PROJECTION, MAX_XZANG, MAX_YZANG, dw2_picture_projection;
float dw2_mod_view_far = 12000.0f;
volatile int gResH = 640, gResV = DW2_VIEW_H;
static int stage, pad;
static float band_x, band_y;

int dw2_pc_wide(void) { return pad; }
int dw2_stage_event(void) { return stage; }
void PopOfViewData(void) { assert(0); }
void GetViewRvec(VuVector out) { memcpy(out, GsVWMATRIX[0], sizeof(VuVector)); }
void init_sun(VuVector pos) {}
void dw2_unit_view_step(float sx, float sy, float yaw, float pitch)
{
    band_x = sx;
    band_y = sy;
}
void dw2m_rot_axis(int axis, void *dst, const void *src, float angle)
{
    assert(angle == 0);
    memmove(dst, src, sizeof(VuMatrix));
}

static void compare(int fov)
{
    VuMatrix volume, picture, particles;
    GameView = (View){0};
    GameView.fov = 45;
    GameView.pos.v.w = 1;
    dw2_mods[MOD_FOV] = fov;
    gGameMode = 0;
    SetView();
    float base = PROJECTION, yaw = MAX_XZANG, pitch = MAX_YZANG;
    float sx = band_x, sy = band_y;
    memcpy(volume, GsVCMATRIX, sizeof(volume));
    memcpy(picture, GsWSMATRIX, sizeof(picture));
    memcpy(particles, GsWCMATRIX, sizeof(particles));
    assert(base > 0 && dw2_picture_projection == base);

    gGameMode = 2;
    SetView();
    assert(PROJECTION == base && MAX_XZANG == yaw && MAX_YZANG == pitch);
    assert(sx == band_x && sy == band_y);
    assert(!memcmp(volume, GsVCMATRIX, sizeof(volume)));
    if (pad && (stage || fov)) {
        assert(dw2_picture_projection > base);
        assert(GsWSMATRIX[0][0] == dw2_picture_projection);
        assert(GsWCMATRIX[0][0] > particles[0][0]);
        assert(GsWCMATRIX[1][1] > particles[1][1]);
    } else {
        assert(dw2_picture_projection == base);
        assert(!memcmp(picture, GsWSMATRIX, sizeof(picture)));
    }

    gGameMode = 0x12;
    SetView();
    assert(dw2_picture_projection == base);
    assert(!memcmp(picture, GsWSMATRIX, sizeof(picture)));
    assert(!memcmp(particles, GsWCMATRIX, sizeof(particles)));
}

int main(void)
{
    const int pads[] = {0, 64, 107, 240};
    for (int i = 0; i < 4; i++) {
        pad = pads[i];
        for (stage = 0; stage <= 1; stage++) {
            compare(0);
            compare(1);
        }
    }
    return 0;
}
