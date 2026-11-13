#include "ee_macros.h"
#include "026_unitalgo.h"

int check_contact_unit(Group *g, Unit *u, Units *units, Unit *t)
{
    int ret = 0;
    int wide, mask, mounted, same;
    float d2, dx, dz, dy, limit;
    float *pa, *pb;
    float dist;

    u->range = 1000000.0f;
    u->face = 0.0f;
    if ((field_wall_data[u->cell[0] * 2 + 1][u->cell[1] * 2 + 1] & 4) && (u->kind == 2 || u->kind == 3))
        goto end;
    if (field_wall_data[t->cell[0] * 2 + 1][t->cell[1] * 2 + 1] & 4) goto end;
    if (t->dead && !t->visible) goto end;
    wide = 0;
    if (u->kind == 2 || u->kind == 3) {
        mask = 2;
        if (u->speed & t->speed & 3) {
            if (u->speed & 1) mask = 6;
        } else {
            mask = 0x22;
        }
        wide = 1;
    } else {
        mask = (u->speed == 1) ? 0x26 : 0x16;
    }
    if (mask & CollisionDetectUnitLine(u->pos, t->pos, wide)) goto end;
    dx = u->pos[0] - t->pos[0];
    dz = u->pos[2] - t->pos[2];
    d2 = dx * dx + dz * dz;
    switch (u->kind) {
    case 2:
        limit = 36000000.0f;
        break;
    case 3:
        limit = 36000000.0f;
        break;
    case 4:
        limit = 4000000.0f;
        break;
    default:
        limit = 360000.0f;
        break;
    }
    mounted = 0;
    if ((unsigned short)(u->motion - 1) < 5) mounted = 1;
    else if ((*u->status & 0x08000000) && u->mount) mounted = (unsigned short)(u->mount->kind - 7) < 7;
    if (!mounted) limit += 10000.0f;
    if (d2 < limit) {
        pa = u->pos;
        pb = t->pos;
        if (get_direction(&u->face, pa, pb)) u->face = 0.0f;
        dy = u->pos[1] - t->pos[1];
        if (u->kind == 2 || u->kind == 3) {
            if (t->pos[0] == u->pos[0] && pb[2] == pa[2]) {
                same = 1;
            } else {
                same = 0;
                dist = ee_vu0_sqrt((pb[2] - pa[2]) * (pb[2] - pa[2])
                                   + (t->pos[0] - u->pos[0]) * (t->pos[0] - u->pos[0]));
                u->pitch = ee_vu0_atan2(-(pb[1] - pa[1]), dist);
            }
            if (same) {
                u->pitch = 0.0f;
                ret = 1;
                u->range = d2 + dy * dy;
            } else if (u->pitch >= -0.87266463f) {
                ret = 1;
                u->range = d2 + dy * dy;
            }
        } else {
            if (!(*t->status & 0x20)) u->range = d2 + dy * dy;
            else u->range = d2;
            ret = 1;
        }
    }
end:
    return ret;
}
