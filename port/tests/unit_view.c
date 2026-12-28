/* Exercise the real list entry and release checks in clip coordinates. */
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include "dw2_host.h"
#include "../../src/game_c/025_dispunit/CheckDispUnit.c"

dw2_host_api *dw2_host;
int gGameMode, dw2_disp_more, dw2_frame_parity, dw2_mods[DW2_MOD_COUNT];
StageFogInfo Fog_inf;
float PROJECTION = 844;
sceVu0FMATRIX GsVCMATRIX;
PlayerData gPlayerData;
static Disp slots[60];
Disp *gDData = slots;
static DisplayFrame player, frame;
static GsCoord coord;
static Owner owner;
static float ground_change, pitch;

extern int bInViewVolumeXZ(float *);
int fptosi(float f) { return (int)f; }
float get_height2(float *p, float *a, float *b, int mode) { return p[1] + ground_change; }
void sceVu0ApplyMatrix(float *out, float (*m)[4], float *in)
{
    memmove(out, in, 3 * sizeof(float));
    out[2] += in[1] * pitch;
    out[3] = out[2];
}
Disp *SetDispModel(Owner *o) { assert(0); return 0; }
struct HorseDisplay *SetDispHorse(HorseInfo *h) { assert(0); return 0; }
void revise_motion_pos(Disp *d) { assert(0); }
void AppearUnitItem(Owner *o) { assert(0); }
void SortDispList(void) {}

static void enter(void)
{
    owner.alive = owner.check = 1;
    slots[0].visible = frame.visible = 1;
    slots[0].actor.frame = &frame;
    slots[0].coord = &coord;
    slots[0].owner = &owner;
    frame.display = slots;
}

int main(void)
{
    assert(offsetof(DisplayFrame, root) == (sizeof(void *) == 8 ? 0x70 : 0x50));
    assert(offsetof(DisplayFrame, pos) == (sizeof(void *) == 8 ? 0x180 : 0x150));
    Fog_inf.ffar = 36000;
    player.visible = 1;
    gPlayerData.body = &player;
    for (int side = -1; side <= 1; side += 2) {
        float p[4] = {side * 21000, 0, 20000, 1};
        dw2_disp_more = 0;
        MOD(UNIT_PERCENT) = 100;
        assert(!bInViewVolumeXZ(p) && !bInViewVolumeHorse(p));
        dw2_disp_more = 2;
        for (int value = 0; value < 100; ++value) {
            MOD(UNIT_PERCENT) = value;
            assert(!bInViewVolumeXZ(p) && !bInViewVolumeHorse(p));
        }
        MOD(UNIT_PERCENT) = 100;
        dw2_unit_view_step(844.0f / 427, 844.0f / 216, 0, 0);
        assert(bInViewVolumeXZ(p) && bInViewVolumeHorse(p));
        /* The candidate's old height was in range, but at this pitch the
           true ground shortens W enough that it is outside the entry band. */
        pitch = 0.5f;
        ground_change = -2000;
        assert(!bInViewVolumeXZ(p));
        ground_change = -400;
        assert(bInViewVolumeXZ(p));
        pitch = ground_change = 0;
        enter();
        /* A small oscillation outside the entry limit retains this pose. */
        for (int i = 0; i < 50; ++i) {
            p[0] = side * (i & 1 ? 21800 : 21700);
            assert(!bInViewVolumeXZ(p));
            memcpy(frame.pos, p, sizeof p);
            memcpy(frame.root, p, sizeof p);
            CheckDispUnit();
            assert(frame.display == slots && slots[0].visible && slots[0].level);
        }
        frame.pos[0] = frame.root[0] = side * 22200;
        CheckDispUnit();
        assert(!slots[0].visible && !frame.display);
    }
    /* A grounded entry with its animated pivot above the upper edge. */
    enter();
    frame.root[0] = frame.pos[0] = 0;
    frame.root[1] = -20680;
    frame.pos[1] = -21400;
    assert(bInViewVolumeXZ(frame.root));
    CheckDispUnit();
    assert(frame.display == slots && slots[0].screen[1] == frame.pos[1]);
    frame.root[2] = frame.pos[2] = Fog_inf.ffar;
    assert(!bInViewVolumeXZ(frame.root));
    CheckDispUnit();
    assert(!slots[0].visible && !frame.display);
    /* Grounding must not extend the fog cutoff in a pitched view. */
    float distant[4] = {0, 0, 35900, 1};
    assert(bInViewVolumeXZ(distant));
    pitch = 0.5f;
    ground_change = 400;
    assert(!bInViewVolumeXZ(distant));
    pitch = ground_change = 0;
    /* The same turn covers more of a 4:3 view than of a wide picture.
       A single slow tick in the middle of a reversal must not drop it. */
    float turn[4] = {24400, 0, 20000, 1};
    assert(!bInViewVolumeXZ(turn));
    dw2_unit_view_step(844.0f / 320, 844.0f / 216, -0.0846f, 0.041f);
    assert(bInViewVolumeXZ(turn) && dw2_unit_band_y > 0.16f);
    dw2_unit_view_step(844.0f / 320, 844.0f / 216, 0, 0);
    assert(bInViewVolumeXZ(turn));
    for (int i = 0; i < 32; ++i)
        dw2_unit_view_step(844.0f / 560, 844.0f / 216, 0, 0);
    assert(!bInViewVolumeXZ(turn));
    dw2_unit_view_step(844.0f / 560, 844.0f / 216, 0.0846f, 0);
    assert(!bInViewVolumeXZ(turn));
    dw2_unit_view_step(844.0f / 320, 844.0f / 216, 3, 2);
    assert(dw2_unit_band_x <= 0.32f && dw2_unit_band_y <= 0.32f);
    MOD(UNIT_PERCENT) = 99;
    assert(!bInViewVolumeXZ(turn));
    return 0;
}
