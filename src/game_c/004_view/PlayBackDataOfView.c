#include "004_view.h"

/* Recorded camera track. */
typedef struct ViewPlayback {
    int pad0[2];
    unsigned int frames;    /* 0x08 */
} ViewPlayback;

extern VuMatrix ViewBaseMATRIX;
extern void playback_camera(ViewPlayback *data, View *camera, float frame);
extern void SetCameraPos(VuVector pos);
extern void SetCameraInt(VuVector at);
extern void SetCameraVsAng(float angle);
extern void SetCameraZAng(float angle);

int PlayBackDataOfView(View *view, ViewPlayback *data)
{
    View camera;
    float last, frame;
    int done;

    if (data == 0)
        return 1;
    last = data->frames;
    frame = (unsigned int)view->ia4;
    done = 0;
    if (last <= frame) {
        done = 1;
        frame = last - 1.0f;
    }
    playback_camera(data, &camera, frame);
    view->ia4++;
    camera.pos.v.w = 1.0f;
    camera.at.v.w = 1.0f;
    sceVu0ApplyMatrix(camera.pos.f, ViewBaseMATRIX, camera.pos.f);
    sceVu0ApplyMatrix(camera.at.f, ViewBaseMATRIX, camera.at.f);
    SetCameraPos(camera.pos.f);
    SetCameraInt(camera.at.f);
    SetCameraVsAng(camera.fov);
    SetCameraZAng(camera.rot.v.z);
    return done;
}
