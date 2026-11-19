#include "004_view.h"

int ColliSetTransparent(void *unused, VuVector from, VuVector to, VuVector pos, VuVector normal, int force)
{
    VuVector hit0, hit1, norm0, norm1;
    float dist;
    int found;
    ColliObj *obj;

    found = CollisionDetectFobjCamera(hit0, norm0, from, to);
    obj = CollisionDetectCobjCameraTrans(hit1, norm1, from, to, &dist);
    if (obj) {
        unsigned short object_flags = obj->flags;
        if (object_flags & 0x20)
            obj = 0;
        else {
            ColliModel *model = obj->model;
            unsigned int skip_model = object_flags & 4;
            if (model && !skip_model && !(model->flags & 0x4000)) {
                model->flags |= 4;
                if (force) {
                discard:
                    obj = 0;
                } else if (dist < 465.0f)
                    goto discard;
            }
        }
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
