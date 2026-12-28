/* port/src/camera.c: the right stick turns the battle camera (PC build only).

   The PS2 game has no camera control beyond the guard button, which swings the view behind the player. Here the
   right stick moves it as in later games: left and right turn the view about the player, up and down tilt it
   (stick up looks up: the camera comes down, and once it is near the ground the view turns up over the player).

   The game's own camera stays in charge. Its chase camera keeps the camera's place relative to the player from
   frame to frame (it only swings behind when the player runs out of view), so turning is nothing but moving that
   place about the player before the chase camera runs (022_object/set_camera_player.c), and it handles walls, the
   ground and the distance as always. The view always looks at the player, so its pitch is where the camera
   stands: the tilt is an offset to the height the chase camera's level control aims for
   (004_view/LevelContOfView.c). That control closes a thirty-fifth of what is left each tick, which is right for
   ground that rises and far too slow for a hand on a stick, so while the stick tilts it closes faster
   (dw2_pc_camera_frames). The camera cannot go under the ground: from where it is as low as it goes, looking
   further up lifts the point the view aims at over the player instead (dw2_pc_camera_aim), the camera staying
   where it is.

   The stick: one dead zone for both axes together (a circle, so a diagonal is a diagonal), a curve that makes
   small movements fine ones, and a short ease in and out so a turn does not start or stop with a jerk. Each
   axis has a speed setting of the host's, 0 to 15 (DW2_OPT_CAMSPEED_X, _Y: Options > CONTROLLER).

   The setting is the host's (DW2_OPT_CAMSTICK, on unless the user turns it off: Options > CONTROLLER). */
#include "dw2_host.h"
#include "dw2_scene.h"
#include "dw2_unit_view.h"
#include "dw2_event_view.h"

/* scePadRead's newest sticks (services.c): right x, right y, left x, left y; 0x80 is the centre */
unsigned char dw2_pad_sticks[4] = { 0x80, 0x80, 0x80, 0x80 };

/* the camera state of 004_view.h (View): pos at 0x30, mode at 0xa8 */
extern struct { float up[4], zd[4], rot[4], pos[4], at[4]; char more[0xa8 - 0x50]; int mode; } GameView;
extern int ViewDebFlag;

#define TURN_RATE 0.047f            /* radians a tick at full stick and speed 7: about 160 degrees a second */
#define STICK_RESPONSE 0.35f
#define TILT_RATE 0.024f            /* about 80 degrees a second */
#define TILT_UP (-0.60f)            /* how far the view tilts up from the game's own: to some 17 degrees over
                                       level, where the player still stands at the picture's lower edge */
#define TILT_DOWN 0.62f             /* and down: 35 degrees */
#define LOWER_MOST (-0.40f)         /* the tilt at which the camera is as low as it goes (about a metre over the
                                       ground); further up only the view turns */
#define HEIGHT_PER_TILT 500.0f      /* the camera's height for a radian of tilt */
#define AIM_PER_TILT 760.0f         /* the aim's height for a radian of tilt beyond LOWER_MOST: the camera's
                                       distance, and a little for the angle's tangent */

static float tilt;                  /* what the stick has added to the view's pitch: looking down is positive */
static float vel_x, vel_y;          /* the stick as it is felt: eased towards where it is held */
static int tilt_idle = 1000;        /* ticks since the stick last tilted the view */

static int setting(int which, int otherwise)
{
    return dw2_host && dw2_host->version >= 5 && dw2_host->setting ? dw2_host->setting(which) : otherwise;
}

static float root(float v)          /* (no library call: this image has none of the host's) */
{
    float r = v > 1.0f ? v : 1.0f;
    int i;
    if (v <= 0.0f)
        return 0.0f;
    for (i = 0; i < 6; i++)
        r = 0.5f * (r + v / r);
    return r;
}

/* a speed setting, 0 to 15, as a factor: 7 is 1, 0 is 0.3, 15 is 1.8 */
static float speed(int which)
{
    int v = dw2_host && dw2_host->version >= 8 ? setting(which, 7) : 7;
    return 0.3f + 0.1f * (float)(v < 0 ? 0 : v > 15 ? 15 : v);
}

/* SetView writes these once for each camera on the game thread. */
float dw2_picture_projection;
float dw2_unit_band_x, dw2_unit_band_y;

/* Rotating an edge ray with tangent 1/s by a small angle a moves its
   projection out by (s + 1/s) tan(a) / (1 - tan(a)/s). Bound camera cuts
   and degenerate projections so a cut cannot pull in the whole stage. */
static float edge_motion(float s, float angle)
{
    float t, margin;
    if (!(s > 0.25f && s < 16.0f)) return 0;
    if (angle > 0.11f) angle = 0.11f;
    t = angle + angle * angle * angle * (1.0f / 3);
    margin = t * (s + 1.0f / s) / (1.0f - t / s);
    return margin > 0.32f ? 0.32f : margin;
}

void dw2_unit_view_step(float sx, float sy, float yaw, float pitch)
{
    float x, y, stick;
    if (!dw2_full_crowd()) {
        dw2_unit_band_x = dw2_unit_band_y = 0;
        return;
    }
    yaw = __builtin_fabsf(yaw);
    if (yaw > 3.14159265f) yaw = __builtin_fabsf(yaw - 6.28318531f);
    /* A wall can stop the camera while the stick is still turning. Keep
       enough space for the first step after the camera clears that wall.
       One tick can add 0.35 * 1.8 * TURN_RATE, plus a little for movement. */
    stick = __builtin_fabsf(vel_x) * TURN_RATE * speed(DW2_OPT_CAMSPEED_X);
    if (yaw < stick) yaw = stick;
    x = edge_motion(sx, (1.0f - STICK_RESPONSE) * yaw + 0.033f);
    y = edge_motion(sy, __builtin_fabsf(pitch) + 0.009f);
    /* Ease inward through a reversal. The two fields on opposite sides
       of a brief stop may still need the same pose. */
    if (x < 0.92f * dw2_unit_band_x) x = 0.92f * dw2_unit_band_x;
    if (y < 0.85f * dw2_unit_band_y) y = 0.85f * dw2_unit_band_y;
    dw2_unit_band_x = x > 0.08f ? x : 0.08f;
    dw2_unit_band_y = y > 0.038f ? y : 0.038f;
}

/* DW2_CAMLOG=1: a line a tick to the log, in hundredths: the right stick, the camera's place from the player
   (x, height, z), its pitch and yaw, and where it looks from the player (height) */
char *getenv(const char *name);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
void dw2_log(const char *a, const char *b);
unsigned int dw2_vblanks(void);
static void cam_log(const float *target)
{
    static int on = -1;
    char line[160];
    if (on < 0)
        on = getenv("DW2_CAMLOG") != 0;
    if (!on)
        return;
    snprintf(line, sizeof line, "%u %d %d  %d %d %d  %d %d  %d", dw2_vblanks(), dw2_pad_sticks[0], dw2_pad_sticks[1],
             (int)((GameView.pos[0] - target[0]) * 100), (int)((GameView.pos[1] - target[1]) * 100),
             (int)((GameView.pos[2] - target[2]) * 100), (int)(GameView.rot[0] * 10000), (int)(GameView.rot[1] * 10000),
             (int)((GameView.at[1] - target[1]) * 100));
    dw2_log("cam ", line);
}

/* set_camera_player, before the chase camera: `target` is the player */
void dw2_pc_camera_orbit(const float *target)
{
    float x, y, m, k, dx, dz, a, c, s;
    cam_log(target);
    if (!setting(DW2_OPT_CAMSTICK, 0)) {
        tilt = vel_x = vel_y = 0.0f;
        tilt_idle = 1000;
        return;
    }
    if (ViewDebFlag || GameView.mode)
        return;
#if __SIZEOF_POINTER__ == 8
    if (__atomic_load_n(&dw2_scene_enabled, __ATOMIC_ACQUIRE))
        dw2_scene_orbit(target);
#endif
    /* the stick: -1..1 each way, nothing inside the dead circle, small movements fine */
    x = ((float)dw2_pad_sticks[0] - 127.5f) / 127.5f;
    y = ((float)dw2_pad_sticks[1] - 127.5f) / 127.5f;
    m = root(x * x + y * y);
    if (m < 0.20f) {
        x = y = 0.0f;
    } else {
        k = (m > 1.0f ? 1.0f : m);
        k = (k - 0.20f) / 0.80f;
        k = k * (0.5f + 0.5f * k) / m;          /* the length the stick counts for, over the length it has */
        x *= k;
        y *= k;
    }
    vel_x += (x - vel_x) * STICK_RESPONSE;
    vel_y += (y - vel_y) * STICK_RESPONSE;
    if (x == 0.0f && vel_x < 0.004f && vel_x > -0.004f) vel_x = 0.0f;
    if (y == 0.0f && vel_y < 0.004f && vel_y > -0.004f) vel_y = 0.0f;
    if (vel_y != 0.0f) {
        tilt += vel_y * TILT_RATE * speed(DW2_OPT_CAMSPEED_Y);
        if (tilt > TILT_DOWN) tilt = TILT_DOWN;
        if (tilt < TILT_UP) tilt = TILT_UP;
        tilt_idle = 0;
    } else if (tilt_idle < 1000) {
        tilt_idle++;
    }
    if (vel_x == 0.0f)
        return;
    a = vel_x * TURN_RATE * speed(DW2_OPT_CAMSPEED_X);
    s = a - a * a * a / 6.0f;           /* sine and cosine of an angle this small (no library call: the two
                                           together would become one the Windows host does not have) */
    c = 1.0f - a * a / 2.0f + a * a * a * a / 24.0f;
    dx = GameView.pos[0] - target[0];
    dz = GameView.pos[2] - target[2];
    GameView.pos[0] = target[0] + dx * c + dz * s;
    GameView.pos[2] = target[2] - dx * s + dz * c;
}

/* LevelContOfView: what the stick adds to the pitch the view aims for (looking down is positive) */
float dw2_pc_camera_pitch(void)
{
    return tilt;
}

/* how far over the player the view aims: nothing until the camera is as low as it goes */
static float aim_lift(void)
{
    return tilt < LOWER_MOST && setting(DW2_OPT_CAMSTICK, 0) ? (LOWER_MOST - tilt) * AIM_PER_TILT : 0.0f;
}

/* set_camera_player, the chase camera's target (the game's own copy, never the player's): up is less */
void dw2_pc_camera_aim(float *target)
{
    target[1] -= aim_lift();
}

/* LevelContOfView: how much higher the camera should be than the game puts it over its target (which
   dw2_pc_camera_aim may have lifted: the camera does not go up with it) */
float dw2_pc_camera_height(void)
{
    return (tilt < LOWER_MOST ? LOWER_MOST : tilt) * HEIGHT_PER_TILT - aim_lift();
}

/* LevelContOfView: in how many ticks' share the level control closes on its aim (the game's own count unless the
   stick is tilting the view, or has just done) */
int dw2_pc_camera_frames(int frames)
{
    return tilt_idle < 12 ? 5 : tilt_idle < 30 ? 5 + (frames - 5) * (tilt_idle - 12) / 18 : frames;
}
