#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
#include "dw2_unit_view.h"
#include "dw2_event_view.h"
#else
#define dw2_picture_projection PROJECTION
#endif
#if DW2_REGION >= DW2_REGION_EU
#define DW2_CLIP_H 276.0f
#else
#define DW2_CLIP_H 236.0f
#endif
#if DW2_REGION >= DW2_REGION_EU
#define DW2_VIEW_H 256.0f
#else
#define DW2_VIEW_H 216.0f
#endif
#include "004_view.h"
#include "ee_float.h"   /* (EE_FDIV: the EE's division; the plain operation on the PS2) */

extern float PROJECTION;
extern volatile int gResH, gResV;
extern VuMatrix GsVWMATRIX, GsVCMATRIX, GsWSMATRIX, GsWCMATRIX;
extern float tanf(float x);
extern float atanf(float x);
extern void sceVu0OuterProduct(VuVector v0, VuVector v1, VuVector v2);
extern void sceVu0TransMatrix(VuMatrix m0, VuMatrix m1, VuVector tv);
extern void sceVu0InversMatrix(VuMatrix m0, VuMatrix m1);
extern void sceVu0MulMatrix(VuMatrix m0, VuMatrix m1, VuMatrix m2);
extern void sceVu0ViewScreenMatrix(VuMatrix sc, float scrz, float ax, float ay, float cx, float cy,
                                   float zmin, float zmax, float nearz, float farz);
extern void GetViewRvec(VuVector out);
extern void init_sun(VuVector pos);

static __inline__ void set_clip_depth(VuMatrix matrix, float depth, float bias, float zero)
{
    matrix[2][2] = depth;
    matrix[3][2] = bias;
    matrix[2][3] = 1.0f;
    matrix[3][3] = zero;
}

static __inline__ void set_camera_depth(VuMatrix matrix, float zero)
{
    matrix[3][2] = zero * -2.0f;
    matrix[2][2] = 1.0f;
    matrix[2][3] = 1.0f;
}

static __inline__ void set_right_axis(VuMatrix matrix, VuVector up, VuVector forward)
{
    VuVector temp;
    sceVu0OuterProduct(temp, up, forward);
    sceVu0Normalize(matrix[0], temp);
}

void SetView(void)
{
    static VuVector zd = { 0.0f, 0.0f, 1.0f, 0.0f };
    static VuVector yd = { 0.0f, 1.0f, 0.0f, 0.0f };
    View *view = &GameView;
    VuMatrix sc;
    VuMatrix vc;
    VuMatrix cm;
    VuMatrix m1;
    VuMatrix m2;
    float w, h, rx, ry, zero, y, proj, clip_height;
    float *position;
    float (*world)[4], (*inverse)[4], (*camera)[4];

    w = 320.0f;
    h = DW2_VIEW_H;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* WIDER FIELD OF VIEW (0x20263c, 0x202650): the tangent of the half angle is divided by 0.75 */
    /* (an angle of 0: the EE's division by zero gives the largest value, not infinity: ee_float.h; the French
       soak's float survey trapped here and in setScreenClipMatrix, which divides by this) */
    int pad = dw2_pc_wide();
    float tangent = tanf(view->fov * 3.1415927f / 180.0f * 0.5f);
    /* Keep the view used by game logic. Changing it changes which
       footsteps play and which dust effects consume the battle RNG. */
    PROJECTION = EE_FDIV(w, tangent / MOD_PICK(FOV, 1.0f, 0.75f));
    dw2_picture_projection = PROJECTION;
    if (dw2_wide_event(gGameMode, pad)) {
        /* Fit the scripted aperture without applying the battle FOV a
           second time. Officer close-ups need the full original height. */
        float zoom = dw2_stage_event() ? dw2_event_zoom(pad, (int)h) : 1.0f;
        dw2_picture_projection = EE_FDIV(w * zoom, tangent);
    }
#else
    PROJECTION = (w / tanf(view->fov * 3.1415927f / 180.0f * 0.5f));
#endif
    MAX_XZANG = ee_fabs_mask(atanf(42.666666666666664 / PROJECTION));
    MAX_YZANG = ee_fabs_mask(atanf(60.0 / PROJECTION));
    ee_unit_matrix(m1);
    ee_unit_matrix(m2);
    rx = view->rot.v.x;
    ee_vu0_rot_matrix_x(m1, m1, rx);
    ry = view->rot.v.y;
    ee_vu0_rot_matrix_y(m1, m1, ry);
    ee_vu0_rot_matrix_z(m2, m2, view->rot.v.z);
    ee_vu0_rot_matrix_x(m2, m2, rx);
    ee_vu0_rot_matrix_y(m2, m2, ry);
    sceVu0ApplyMatrix(view->zd.f, m1, zd);
    position = view->pos.f;
    sceVu0ApplyMatrix(view->up.f, m2, yd);
    world = GsWVMATRIX;
    inverse = GsVWMATRIX;
    ee_unit_matrix(world);
    {
        float *const forward_axis = view->zd.f;
        set_right_axis(world, view->up.f, forward_axis);
        ee_copy16(world[2], forward_axis);
    }
    ee_copy16(world[1], &view->up);
    zero = 0.0f;
    sceVu0TransMatrix(inverse, world, position);
    sceVu0InversMatrix(world, inverse);
    sceVu0ViewScreenMatrix(sc, dw2_picture_projection, ((float)gResH / 640.0f), ((float)gResV / 480.0f),
                           2048.0f, 2048.0f, zero, 65535.0f, 64.0f,
                           DW2_VIEW_FAR);
    clip_height = DW2_CLIP_H;
    proj = PROJECTION;
    ee_unit_matrix(vc);
#if DW2_PLATFORM == DW2_PLATFORM_PC
    /* Both volumes have the same aspect. Only the particle clip
       matrix follows the picture. Actor admission stays on the wider
       simulation volume so the whole cast is ready at the edges. */
    float aspect = 640.0f / (640.0f + 2.0f * (float)pad);
    vc[0][0] = (dw2_picture_projection / w) * aspect;
    vc[1][1] = dw2_picture_projection / clip_height;
    w = (proj / w) * aspect;
#else
    w = (proj / w);
    clip_height = proj / clip_height;
    vc[0][0] = w;
    vc[1][1] = clip_height;
#endif
    set_clip_depth(vc, 1.0000305f, -2.0000305f, zero);
    ee_unit_matrix(cm);
    cm[0][0] = w;
    cm[1][1] = (proj / h);
    camera = cm;
    set_camera_depth(camera, zero);
    cm[3][3] = zero;
    sceVu0MulMatrix(GsVCMATRIX, cm, world);
    sceVu0MulMatrix(GsWSMATRIX, sc, world);
    sceVu0MulMatrix(GsWCMATRIX, vc, world);
#if DW2_PLATFORM == DW2_PLATFORM_PC
    dw2_unit_view_step(cm[0][0], cm[1][1], ry - view->v60.v.y, rx - view->v60.v.x);
#endif
    ee_copy16(&view->v50, position);
    ee_copy16(&view->v60, &view->rot);
    if (!(gGameMode & 3)) {
        if (view->mode) {
            view->i9c = 0;
            if (view->mode == 1) {
                PopOfViewData();
                view->mode = 0;
                view->fac = zero;
                StackViewID = 0;
            } else
                view->mode--;
        }
    }
    if (view->i9c)
        view->i9c--;
    if ((unsigned int)view->i9c > 10)
        view->i9c = 0;
    if (view->ia0)
        view->ia0--;
    {
        VuVector s, r;
        y = -3500.0f;
        ee_copy16(s, &view->zd);
        s[1] = 0.0f;
        sceVu0Normalize(s, s);
        sceVu0ScaleVector(s, s, 2275.0f);
        ee_vadd_xyzw(s, s, &view->pos);
        GetViewRvec(r);
        sceVu0ScaleVector(r, r, 525.0f);
        ee_vadd_xyzw(s, s, r);
        s[1] = view->pos.v.y + y;
        init_sun(s);
    }
}
