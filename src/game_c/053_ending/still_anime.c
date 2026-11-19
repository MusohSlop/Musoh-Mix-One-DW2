#include "053_ending.h"
#include "069_setprim.h"

enum {
    STILL_FADE_FRAMES = 60,
    STILL_HOLD_FRAMES = 120,
    STILL_FADE_OUT_START = STILL_FADE_FRAMES + STILL_HOLD_FRAMES,
    STILL_OPAQUE = 128
};

void still_anime(int frame, unsigned int sequence_time, unsigned int index)
{
    StillAnim *anim;
    StillBody *p;
    unsigned alpha;
    int elapsed, x, y, width, height, height_divisor;

    if (index >= 8)
        return;
    anim = &ecp->anim[index];
    p = &ecp->packet[frame][index].body;
    if (anim->active != 1)
        return;
    elapsed = anim->time;
    if (elapsed <= anim->duration) {
        alpha = 0;
        if ((unsigned)elapsed < STILL_FADE_FRAMES)
        {
            int rest = STILL_FADE_FRAMES - elapsed;
            /* FAKEMATCH: empty loop is a sched1 barrier after the li, so the subu issues before the a3 copy and elapsed keeps a3 */
            do {} while (0);
            alpha = Kajyuu(0, rest, STILL_OPAQUE, elapsed);
        }
        else if ((unsigned)(elapsed - STILL_FADE_FRAMES) < 120)
            alpha = STILL_OPAQUE;
        else {
            int fade_elapsed = elapsed - STILL_FADE_OUT_START;
            int fade_frames = STILL_FADE_FRAMES;
            if ((unsigned)fade_elapsed < STILL_FADE_FRAMES)
                alpha = Kajyuu(STILL_OPAQUE, fade_frames - fade_elapsed, 0, fade_elapsed);
        }
        still_color(p, GSPRM_RGBAQ(128, 128, 128, alpha, 1));
        x = Kajyuu(anim->x0, anim->duration - anim->time, anim->x1, anim->time);
        y = Kajyuu(anim->y0, anim->duration - anim->time, anim->y1, anim->time);
        width = still_wxy[index][0];
        x += gScreenX;
        y = gScreenY + y / gResV_div;
        height = still_wxy[index][1];
        height_divisor = gResV_div;
        still_coordinates(p, x, y, width, height / height_divisor);
    } else {
        anim->active = 0;
    }
    anim->time++;
}
