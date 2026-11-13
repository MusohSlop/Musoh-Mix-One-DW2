#include "004_view.h"

extern float PROJECTION;
extern void GetViewRvec(VuVector out);

/* Body of ColliCheckTransparent (0x2021b8 region), expanded inline here. */
static __inline__ int colli_check_transparent(VuVector from, VuVector to, VuVector pos, VuVector normal,
                                              int need_model)
{
    VuVector hit0, hit1, norm0, norm1;
    float dist;
    int found;
    ColliObj *obj;

    found = CollisionDetectFobjCamera(hit0, norm0, from, to);
    obj = CollisionDetectCobjCameraTrans(hit1, norm1, from, to, &dist);
    if (obj) {
        if (obj->flags & 0x20)
            obj = 0;
        else if (need_model) {
            if (obj->model && !(obj->flags & 4))
                obj = 0;
        } else if (dist < 465.0f)
            obj = 0;
    }
    if (found && obj) {
        if (DistVector3D(from, hit0) < DistVector3D(from, hit1)) {
            ee_copy16(pos, hit0);
            ee_copy16(normal, norm0);
        } else {
            ee_copy16(pos, hit1);
            ee_copy16(normal, norm1);
        }
    } else if (obj) {
        found = 1;
        ee_copy16(pos, hit1);
        ee_copy16(normal, norm1);
    } else if (found) {
        ee_copy16(pos, hit0);
        ee_copy16(normal, norm0);
    }
    return found;
}

void CheckColliOfView(View *view)
{
    VuVector hit;
    VuVector normal;
    VuVector rv;
    VuVector lv;
    VuVector rp;
    VuVector lp;
    VuVector p;
    float len;
    int hitR, hitL;
    float y, d;

    sceVu0ScaleVector(p, view->zd.f, PROJECTION * 0.08f);
    len = 51.199997f;
    ee_vadd_xyzw(p, p, &view->pos);
    GetViewRvec(rv);
    sceVu0ScaleVector(lv, rv, -1.0f);
    sceVu0ScaleVector(rp, rv, len);
    ee_vadd_xyzw(rp, rp, p);
    sceVu0ScaleVector(lp, lv, len);
    ee_vadd_xyzw(lp, lp, p);
    hitR = colli_check_transparent(p, rp, hit, normal, 1);
    hitL = colli_check_transparent(p, lp, hit, normal, 1);
    if (hitR) {
        if (!hitL) {
            d = ee_vu0_dist3d(hit, p);
            sceVu0ScaleVector(rp, lv, (len - d) * 0.5f);
            ee_vadd_xyzw(&view->pos, rp, &view->pos);
        }
    } else if (hitL) {
        d = ee_vu0_dist3d(hit, p);
        sceVu0ScaleVector(lp, rv, (len - d) * 0.5f);
        ee_vadd_xyzw(&view->pos, lp, &view->pos);
    }
    y = get_height2(view->pos.f, normal, 0, 0) - 30.0f;
    if (y < view->pos.v.y && ee_fabs_mask(y - view->pos.v.y) < 200.0f)
        view->pos.v.y = y;
}
