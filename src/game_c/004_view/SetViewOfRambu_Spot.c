#include "004_view.h"

int SetViewOfRambu_Spot(VuVector pos, VuVector dir, int enable)
{
    VuVector p0, p1, p2, p3, norm, hit;
    float dist;
    int ok, found;
    ColliObj *obj;
    View *dst;
    int index;

    if (ViewDebFlag)
        return 0;
    ee_copy16(p0, pos);
    ee_copy16(p1, pos);
    ee_copy16(p2, pos);
    ee_copy16(p3, pos);
    p0[0] -= 525.0f;
    p0[2] += 525.0f;
    p1[0] -= 525.0f;
    p1[2] -= 525.0f;
    p2[0] += 525.0f;
    p2[2] += 525.0f;
    p3[0] += 525.0f;
    p3[2] -= 525.0f;
    ok = enable != 0;

    found = CollisionDetectFobjCamera(hit, norm, p0, p1);
    obj = CollisionDetectCobjCameraTrans(hit, norm, p0, p1, &dist);
    if (found)
        ok = 0;
    if (obj && !(obj->flags & 0x20) && (!obj->model || (obj->flags & 4)))
        ok = 0;
    if (ok) {
        found = CollisionDetectFobjCamera(hit, norm, p1, p3);
        obj = CollisionDetectCobjCameraTrans(hit, norm, p1, p3, &dist);
        if (found)
            ok = 0;
        if (obj && !(obj->flags & 0x20) && (!obj->model || (obj->flags & 4)))
            ok = 0;
        if (ok) {
            found = CollisionDetectFobjCamera(hit, norm, p3, p2);
            obj = CollisionDetectCobjCameraTrans(hit, norm, p3, p2, &dist);
            if (found)
                ok = 0;
            if (obj && !(obj->flags & 0x20) && (!obj->model || (obj->flags & 4)))
                ok = 0;
            if (ok) {
                found = CollisionDetectFobjCamera(hit, norm, p2, p0);
                obj = CollisionDetectCobjCameraTrans(hit, norm, p2, p0, &dist);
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
                GameView.pos.v.y = GameView.v70.v.y - 30.0f;
                GameView.mode = 105;
                GameView.fov = 41.539f;
                GameView.fb0 = 0.083775803f;
                GameView.fac = 500.0f;
                }
            }
        }
    }
    return ok;
}
