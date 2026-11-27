#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define RS_SPIN 0.0761598274f
#else
#define RS_SPIN 0.083775803f
#endif
#include "004_view.h"

int SetViewOfRambu_Spot(const ViewVec *effect_origin, const ViewVec *actor_rotation, int enable)
{
    ViewVec min_x_max_z, min_x_min_z, max_x_max_z, max_x_min_z;
    ViewVec surface_normal, hit;
    float hit_distance;
    int ok, found;
    ColliObj *obj;
    View *view = &GameView;
    View *dst;
    int index;

    (void)actor_rotation;
    if (ViewDebFlag)
        return 0;
    ee_copy16(&min_x_max_z, effect_origin);
    ee_copy16(&min_x_min_z, effect_origin);
    ee_copy16(&max_x_max_z, effect_origin);
    ee_copy16(&max_x_min_z, effect_origin);
    min_x_max_z.v.x -= 525.0f;
    min_x_max_z.v.z += 525.0f;
    min_x_min_z.v.x -= 525.0f;
    min_x_min_z.v.z -= 525.0f;
    max_x_max_z.v.x += 525.0f;
    max_x_max_z.v.z += 525.0f;
    max_x_min_z.v.x += 525.0f;
    max_x_min_z.v.z -= 525.0f;
    ok = enable != 0;

    found = CollisionDetectFobjCamera(hit.f, surface_normal.f, min_x_max_z.f, min_x_min_z.f);
    obj = CollisionDetectCobjCameraTrans(hit.f, surface_normal.f, min_x_max_z.f, min_x_min_z.f, &hit_distance);
    if (found)
        ok = 0;
    if (obj && !(obj->flags & 0x20) && (!obj->model || (obj->flags & 4)))
        ok = 0;
    if (ok) {
        found = CollisionDetectFobjCamera(hit.f, surface_normal.f, min_x_min_z.f, max_x_min_z.f);
        obj = CollisionDetectCobjCameraTrans(hit.f, surface_normal.f, min_x_min_z.f, max_x_min_z.f, &hit_distance);
        if (found)
            ok = 0;
        if (obj && !(obj->flags & 0x20) && (!obj->model || (obj->flags & 4)))
            ok = 0;
        if (ok) {
            found = CollisionDetectFobjCamera(hit.f, surface_normal.f, max_x_min_z.f, max_x_max_z.f);
            obj = CollisionDetectCobjCameraTrans(hit.f, surface_normal.f, max_x_min_z.f, max_x_max_z.f, &hit_distance);
            if (found)
                ok = 0;
            if (obj && !(obj->flags & 0x20) && (!obj->model || (obj->flags & 4)))
                ok = 0;
            if (ok) {
                found = CollisionDetectFobjCamera(hit.f, surface_normal.f, max_x_max_z.f, min_x_max_z.f);
                obj = CollisionDetectCobjCameraTrans(hit.f, surface_normal.f, max_x_max_z.f, min_x_max_z.f, &hit_distance);
                if (found)
                    ok = 0;
                if (obj && !(obj->flags & 0x20) && (!obj->model || (obj->flags & 4)))
                    ok = 0;
                if (ok) {
                if (StackViewID >= 4)
                    StackViewID = 3;
                index = StackViewID;
                dst = &StackView[index];
                COPY_VIEW(dst, &GameView);
                StackViewID = index + 1;
                view->fb0 = RS_SPIN;
                view->fac = 500.0f;
                view->pos.v.y = view->v70.v.y - 30.0f;
                view->mode = 105;
                view->fov = 41.539f;
                }
            }
        }
    }
    return ok;
}
