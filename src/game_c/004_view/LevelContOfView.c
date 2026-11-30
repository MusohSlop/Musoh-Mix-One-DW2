#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
#if DW2_PAL
#define DW2_LV_FRAMES 29
#else
#define DW2_LV_FRAMES 35
#endif
#include "004_view.h"
#include "042_maindata.h"
#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* port/src/camera.c: what the right stick adds to the view's pitch and to the camera's height, and how fast the
   level control closes on its aim while the stick tilts the view */
extern float dw2_pc_camera_pitch(void), dw2_pc_camera_height(void);
extern int dw2_pc_camera_frames(int frames);
#endif

void LevelContOfView(View *view, VuVector target, float off, float range)
{
    VuVector normal;
    VuVector d;
    float a, h, dy, ang, py, ty, t;

    ee_vsub_xyzw(d, target, &view->pos);
    d[1] = 0.0f;
    sceVu0Normalize(d, d);
    sceVu0ScaleVector(d, d, 300.0f);
    ee_vadd_xyzw(d, d, target);
    d[0] = (int)d[0];
    d[1] += -200.0f;
    d[2] = (int)d[2];
    {
        int ground = 1;
        int *groundp = &ground;

        h = get_height2(target, normal, &groundp, 1);
    }
    {
        int ground = 1;
        int *groundp = &ground;

        dy = get_height2(d, normal, &groundp, 1);
    }
    if (maindata.scenario != 0 && maindata.scenario != 2 && maindata.scenario != 5) {
        if (h == 0.0f)
            h = target[1];
        if (dy == 0.0f)
            dy = target[1];
    }
    dy = h - dy;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* HIGHER CAMERA (0x2033d0, 0x2033e0): the cheat's branch that is gone leaves its delay slot, which stores the
       limit, now 20, whatever the difference of the heights is */
    if (MOD_ON(HIGH_CAMERA))
        dy = 20.0f;
    else
#endif
    if (dy > 100.0f)
        dy = 100.0f;
    else if (maindata.scenario == 4) {
        if (dy < -10.0f)
            dy = -10.0f;
    } else if (dy < -400.0f)
        dy = -400.0f;
    /* FAKEMATCH: the do-while(0) loop notes raise flow's loop depth, so the 300.0 input and
       the atan2 result are counted at depth 3 and local-alloc gives that quantity f0 before the
       py-ty-t chain; the outer loop end makes the ty load a sched barrier (original order). */
    do {
        /* FAKEMATCH: inner loop, second level of loop depth for the atan2 refs */
        do {
            a = ee_vu0_atan2(dy, 300.0f);
        } while (0);
        py = view->pos.v.y;
#if DW2_PLATFORM == DW2_PLATFORM_PC
        t = off + dy - dw2_pc_camera_height();
#else
        t = off + dy;
#endif
    } while (0);
    ty = target[1];
#if DW2_PLATFORM == DW2_PLATFORM_PC
    ang = a + -0.2923426628112793f - dw2_pc_camera_pitch();
#else
    ang = a + -0.2923426628112793f;
#endif
    if (ee_fabs_mask(py - ty - t) > 15.0f
        || ee_fabs_mask(ang - view->rot.v.x) > 0.01745329424738884f)
#if DW2_PLATFORM == DW2_PLATFORM_PC
        view->i98 = dw2_pc_camera_frames(DW2_LV_FRAMES);
#else
        view->i98 = DW2_LV_FRAMES;
#endif
    else
        view->i98 = 0;
    if (view->i98) {
        /* the delta reuses ty, so global-alloc gives it ty's f3 instead of t's f12 */
        ty = ty + t - py;
        view->pos.v.y = py + (ty / ((float)(unsigned int)view->i98));
        if (ee_vu0_dist2d(&view->pos, target) > range) {
            view->rot.v.x += ((ang - view->rot.v.x) / ((float)(unsigned int)view->i98));
            view_rt2atp(view);
        }
        view->i98--;
    }
}
