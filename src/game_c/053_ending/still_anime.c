#include "053_ending.h"

void still_anime(int frame, int unused, unsigned index)
{
    StillAnim *anim;
    StillBody *p;
    unsigned alpha;
    int t, x, y, w;

    if (index >= 8)
        return;
    anim = &ecp->anim[index];
    p = &ecp->packet[frame][index].body;
    if (anim->active != 1)
        return;
    t = anim->time;
    if (t <= anim->duration) {
        alpha = 0;
        if ((unsigned)t < 60)
            alpha = Kajyuu(0, 60 - t, 128, t);
        else if ((unsigned)(t - 60) < 120)
            alpha = 128;
        else if ((unsigned)(t -= 180) < 60)
            alpha = Kajyuu(128, 60 - t, 0, t);
        still_color(p, ((u64)alpha << 24) | 0x100808080ULL);
        x = Kajyuu(anim->x0, anim->duration - anim->time, anim->x1, anim->time);
        y = Kajyuu(anim->y0, anim->duration - anim->time, anim->y1, anim->time);
        w = still_wxy[index][0];
        x += gScreenX;
        y = gScreenY + y / gResV_div;
        still_coordinates(p, x, y, w, still_wxy[index][1] / gResV_div);
    } else {
        anim->active = 0;
    }
    anim->time++;
}
