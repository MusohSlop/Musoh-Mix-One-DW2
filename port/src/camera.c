/* port/src/camera.c: the right stick turns the battle camera (PC build only).

   The PS2 game has no camera control beyond the guard button, which swings the view behind the player. Here the
   right stick moves it as in later games: left and right turn the view about the player, up and down tilt it (the
   camera comes down to look up and rises to look down). The game's own camera stays in charge: its chase camera keeps the camera's place relative to the
   player from frame to frame (it only swings behind when the player runs out of view), so turning is nothing but
   moving that place about the player before the chase camera runs (022_object/set_camera_player.c), and it
   handles walls, the ground and the distance as always. The height is an offset the chase camera's level control
   aims for (004_view/LevelContOfView.c).

   The setting is the host's (DW2_OPT_CAMSTICK, on unless the user turns it off: Options > CONTROLLER). */
#include "dw2_host.h"

/* scePadRead's newest sticks (services.c): right x, right y, left x, left y; 0x80 is the centre */
unsigned char dw2_pad_sticks[4] = { 0x80, 0x80, 0x80, 0x80 };

/* the camera state of 004_view.h (View): pos at 0x30, mode at 0xa8 */
extern struct { float up[4], zd[4], rot[4], pos[4], at[4]; char more[0xa8 - 0x50]; int mode; } GameView;
extern int ViewDebFlag;

static float pitch;                 /* the height the stick has given the camera, as an angle: higher is positive */

static int enabled(void)
{
    return dw2_host && dw2_host->version >= 5 && dw2_host->setting && dw2_host->setting(DW2_OPT_CAMSTICK);
}

/* a stick axis as -1..1 with a dead zone, eased so that small movements are fine ones */
static float axis(unsigned char v)
{
    float a = ((float)v - 127.5f) / 127.5f, m = a < 0 ? -a : a;
    if (m < 0.22f)
        return 0.0f;
    m = (m - 0.22f) / 0.78f;
    m = m * (0.4f + 0.6f * m);
    return a < 0 ? -m : m;
}

/* set_camera_player, before the chase camera: `target` is the player */
void dw2_pc_camera_orbit(const float *target)
{
    float x, y, dx, dz, a, c, s;
    if (!enabled()) {
        pitch = 0.0f;
        return;
    }
    if (ViewDebFlag || GameView.mode)
        return;
    x = axis(dw2_pad_sticks[0]);
    y = axis(dw2_pad_sticks[1]);
    if (y != 0.0f) {
        pitch += y * 0.014f;            /* stick up: the view looks up (the camera comes down), as in later games */
        if (pitch > 0.50f) pitch = 0.50f;
        if (pitch < -0.16f) pitch = -0.16f;
    }
    if (x == 0.0f)
        return;
    a = x * 0.042f;                     /* about 145 degrees a second at 60 ticks */
    s = a - a * a * a / 6.0f;           /* sine and cosine of an angle this small (no library call: the two
                                           together would become one the Windows host does not have) */
    c = 1.0f - a * a / 2.0f + a * a * a * a / 24.0f;
    dx = GameView.pos[0] - target[0];
    dz = GameView.pos[2] - target[2];
    GameView.pos[0] = target[0] + dx * c + dz * s;
    GameView.pos[2] = target[2] - dx * s + dz * c;
}

/* LevelContOfView: how much higher the view should be than the game puts it, as an angle */
float dw2_pc_camera_pitch(void)
{
    return pitch;
}
