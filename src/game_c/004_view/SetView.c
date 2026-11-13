#include "004_view.h"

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
    VuVector s;
    VuVector r;
    float w, h, rx, ry, zero, y, proj;

    w = 320.0f;
    h = 216.0f;
    PROJECTION = (w / tanf(view->fov * 3.1415927f / 180.0f * 0.5f));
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
    sceVu0ApplyMatrix(view->up.f, m2, yd);
    ee_unit_matrix(GsWVMATRIX);
    sceVu0OuterProduct(s, view->up.f, view->zd.f);
    sceVu0Normalize(GsWVMATRIX[0], s);
    ee_copy16(GsWVMATRIX[2], &view->zd);
    ee_copy16(GsWVMATRIX[1], &view->up);
    zero = 0.0f;
    sceVu0TransMatrix(GsVWMATRIX, GsWVMATRIX, view->pos.f);
    sceVu0InversMatrix(GsWVMATRIX, GsVWMATRIX);
    sceVu0ViewScreenMatrix(sc, PROJECTION, ((float)gResH / 640.0f), ((float)gResV / 480.0f),
                           2048.0f, 2048.0f, zero, 65535.0f, 64.0f, 12000.0f);
    proj = PROJECTION;
    ee_unit_matrix(vc);
    w = (proj / w);
    vc[0][0] = w;
    vc[1][1] = (proj / 236.0f);
    vc[2][2] = 1.0000305f;
    vc[3][2] = -2.0000305f;
    vc[2][3] = 1.0f;
    vc[3][3] = zero;
    ee_unit_matrix(cm);
    cm[0][0] = w;
    cm[1][1] = (proj / h);
    cm[3][2] = zero * -2.0f;
    cm[2][3] = 1.0f;
    cm[2][2] = 1.0f;
    cm[3][3] = zero;
    sceVu0MulMatrix(GsVCMATRIX, cm, GsWVMATRIX);
    sceVu0MulMatrix(GsWSMATRIX, sc, GsWVMATRIX);
    sceVu0MulMatrix(GsWCMATRIX, vc, GsWVMATRIX);
    ee_copy16(&view->v50, &view->pos);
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
