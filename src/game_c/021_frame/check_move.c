#include "021_frame.h"
#include "region.h"

/* Europe (50 Hz): horizontal steps are the US value times 1.2 (PAL_SCALE), the jump and landing
   speeds (vy) the US value times 1.1 (folded in single precision: 7.0f * 1.1f is 0x40f66667). */
#if DW2_REGION >= DW2_REGION_EU
#define VY_SCALE(x) ((x) * 1.1f)
#else
#define VY_SCALE(x) (x)
#endif

void check_move(Frame *f)
{
    float mv[4], np[4], probe[4];
    float s, c, k, h, ax, ay, az, horiz, nx, nz;
    MotionEntry *e;
    int next;
    int flags;

    ee_vu0_sincos(f->move_angle, &s, &c);
    mv[1] = 0.0f;
    mv[0] = f->move_speed * s;
    mv[2] = f->move_speed * c;
    if (maindata.stage == 0 && maindata.area_se != 0) {
        unsigned char *area = pAreaSeHead;
        int ix = (int)((f->pivot_x) / (1000.0f)) * 80;
        int i = ix + (int)((f->pivot_z) / (1000.0f));

        if (area && i >= 0 && i < 6400 && (area[i] & 0x80))
            mv[2] -= PAL_SCALE(8.0f);
    }
    flags = f->entry->flags;
    e = f->entry;
    if (flags & 0x20)
        f->y -= f->vy;
    else {
        f->move_speed *= 0.5f;
        if (f->motion < 128) {
            if (e->flags & 0x80) {
                if (((gGameMode & 6) && !(gGameMode & 0x10)) || f == gPlayerData.frame)
                    k = PAL_SCALE(12.0f);
                else
                    k = PAL_SCALE(12.0f) - 1.0f;
                ee_vu0_sincos(f->angle, &s, &c);
                mv[0] += s * k;
                mv[2] += c * k;
            } else if (f->input_direction != 6.2831855f && (e->flags & 0x100)) {
                k = PAL_SCALE(8.0f);
                ee_vu0_sincos(f->input_direction, &s, &c);
                mv[0] += s * k;
                mv[2] += c * k;
            } else if (f->input_direction != 6.2831855f && (e->flags & 0x200000)) {
#if DW2_REGION < DW2_REGION_EU
                ee_vu0_sincos(f->input_direction, &s, &c);
#endif
#if DW2_REGION >= DW2_REGION_EU
                k = PAL_SCALE(2.0f);
                ee_vu0_sincos(f->input_direction, &s, &c);
                mv[0] += s * k;
                mv[2] += c * k;
#else
                mv[0] += s + s;
                mv[2] += c + c;
#endif
            }
        }
    }
    mv[1] = 0.0f;
    ee_vadd_xyzw(np, &f->x, mv);
    if (e->flags & 0x20) {
        ee_copy16(probe, np);
        probe[1] = f->pivot_y - f->vy;
        h = get_height2(probe, f->normal, &f->ground, (gGameMode & 0x12) == 2);
        if (h >= 0.0f)
            h = f->y;
        f->ground_y = h;
        nx = f->normal[0];
        ax = ee_fabs_mask(nx);
        ay = ee_fabs_mask(f->normal[1]);
        nz = f->normal[2];
        az = ee_fabs_mask(nz);
        horiz = ee_vu0_sqrt(nx * nx + nz * nz);
        if (h < f->y) {
            if (horiz > ay || f->vy >= 0.0f) {
                float push = ay * (f->y - h);

                mv[0] += push * nx * 1.2f;
                mv[2] += push * nz * 1.2f;
                if (f->vy >= 0.0f)
                    f->vy = VY_SCALE(-1.0f);
                else
                    f->move_speed = 0.0f;
                f->vy -= PAL_SCALE(1.0f);
                f->vy = f->vy > PAL_SCALE(-60.0f) ? f->vy : PAL_SCALE(-60.0f);
            } else {
                if (f->kind != 26 && (unsigned)((unsigned short)f->motion - 43) < 2) {
                    next = -1;
                    f->vy = 0.0f;
                } else if (f->entry->flags & 0x400) {
                    float sp = f->move_speed;

                    if (sp >= PAL_SCALE(14.0f) || f->vy <= PAL_SCALE(-20.0f)) {
                        f->move_speed = sp * 0.5f;
                        f->vy = VY_SCALE(7.0f);
                        next = (f->entry->flags & 0x1000000) ? 46 : 45;
                    } else {
                        f->move_speed = sp * 0.75f;
                        f->vy = VY_SCALE(5.0f);
                        next = (f->entry->flags & 0x1000000) ? 44 : 43;
                    }
                    if (f->active)
                        set_smoke_bound(f->ride, h);
                } else {
                    next = 140;
                    if (f->motion < 128) {
                        next = 14;
                        if (f->vy <= VY_SCALE(-24.0f))
                            next = 15;
                    }
                    f->vy = 0.0f;
                    f->move_speed = 0.0f;
                }
                if (next != -1) {
                    float cur = f->current;

                    f->next_motion = next;
                    f->end = (float)f->motion_set->frames < cur ? (float)f->motion_set->frames : cur;
                }
                f->y = h;
            }
        } else {
            if ((f->entry->flags & 0x400) || f->motion == 138)
                f->vy -= PAL_SCALE(0.5f);
            else
                f->vy -= PAL_SCALE(1.0f);
            f->vy = f->vy > PAL_SCALE(-60.0f) ? f->vy : PAL_SCALE(-60.0f);
        }
        f->x += mv[0];
        f->z += mv[2];
    } else {
        ax = ee_fabs_mask(f->normal[0]);
        ay = ee_fabs_mask(f->normal[1]);
        az = ee_fabs_mask(f->normal[2]);
        horiz = ee_vu0_sqrt(ax * ax + az * az);
        if (horiz > ay) {
            mv[0] = ((f->normal[0] * 4.0f) / (horiz));
            mv[2] = ((f->normal[2] * 4.0f) / (horiz));
        } else if (ay != mv[1]) {
            float r = 1.0f - ((horiz * 0.5f) / (ay));

            mv[0] *= r;
            mv[2] *= r;
        }
        f->x += mv[0];
        f->z += mv[2];
        if (!f->active && mv[0] != 0.0f && mv[2] != 0.0f) {
            h = get_height2(np, f->normal, &f->ground, (gGameMode & 0x12) == 2);
            if (h < 0.0f)
                f->y = h;
        }
    }
}
