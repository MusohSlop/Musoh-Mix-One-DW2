#include "004_view.h"

/* Free-camera translation from the pad (debug camera): forward/side on the xz plane, then up/down. */
typedef struct { float x, y, z, w; } MoveVec __attribute__((aligned(16)));

void MoveOfView(float speed)
{
    MoveVec forward, side, normal;
    View *view = &GameView;

    if (speed == 0.0f)
        speed = 10.0f;
    forward.x = 0.0f; forward.y = 0.0f; forward.z = 0.0f; forward.w = 0.0f;
    side.x = 0.0f; side.y = 0.0f; side.z = 0.0f; side.w = 0.0f;
    ee_copy16(&normal, &view->zd);
    normal.y = 0.0f;
    sceVu0Normalize((float *)&normal, (float *)&normal);
    if (pad_data & 0x00400000) { forward.x = -normal.x; forward.z = -normal.z; forward.y = 0.0f; forward.w = 0.0f; }
    if (pad_data & 0x00100000) { forward.x = normal.x; forward.z = normal.z; forward.y = 0.0f; forward.w = 0.0f; }
    if (pad_data & 0x00200000) { side.x = normal.z; side.z = -normal.x; side.y = 0.0f; side.w = 0.0f; }
    if (pad_data & 0x00800000) { side.x = -normal.z; side.z = normal.x; side.y = 0.0f; side.w = 0.0f; }
    ee_vadd_xyzw(&forward, &side, &forward);
    sceVu0Normalize((float *)&forward, (float *)&forward);
    sceVu0ScaleVector((float *)&forward, (float *)&forward, speed);
    ee_vadd_xyzw(&view->pos, &view->pos, &forward);
    ee_vadd_xyzw(&view->at, &view->at, &forward);
    if (pad_data & 0x10000000) {
        view->pos.v.y -= speed;
        view->at.v.y -= speed;
    } else if (pad_data & VIEW_PAD_CANCEL) {
        view->pos.v.y += speed;
        view->at.v.y += speed;
    }
}
