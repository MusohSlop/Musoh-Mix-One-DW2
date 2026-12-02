#include "frame_parity.h"
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* frame.c: normal_action. Rewritten from the wave-2 m2c draft on the original control flow
   (switch on the current motion through a 125-entry jump table). */
#include "021_frame.h"
#include "region.h"
/* Europe runs at 50 Hz: per-frame speeds, steps and the motion thresholds tied to them are the US value
   times 1.2 (folded in single precision: 14.0f * 1.2f is 16.8f's 0x41866667). */
#ifndef PAL_SCALE
#if DW2_PAL
#define PAL_SCALE(x) ((x) * 1.2f)
#else
#define PAL_SCALE(x) (x)
#endif
#endif

#if DW2_PAL
#define TURN_MAX 0.20943951f   /* Europe: 12 degrees a frame (US 10) */
#else
#define TURN_MAX 0.17453294f
#endif
#if DW2_PAL
/* Europe: "the last frame of the motion" is tested on whole frames, fptosi(current) >= fptosi(frames - speed),
   and the first arrow frame on the 50 Hz frame number fptosi(current / 1.2f) */
extern int fptosi(float);
#define AT_LAST_FRAME(f) (fptosi((f)->current) >= fptosi(FRAMES(f) - (f)->speed))
#endif

#define BUF (DW2_FRAME_PARITY)
#define PI 3.1415927f
#define PI2 6.2831855f
#define FRAMES(f) ((float)(f)->motion_set->frames)

extern void msSeOnId(int, int, int, int, int, int);
extern void msSeOn3D(int, int, unsigned char, float *);
extern Frame *SearchHorse(float *pos);
extern int RideHorse(FrameUnit *unit, Frame *horse);
extern void dismount_horse(FrameUnit *unit);
extern void GetViewAtp(float *pos);
extern void effect_rambu_color(float *pos, int color);
extern void SetVibration(int, int, int);
extern int check_player_arrow(void);
extern void IncreaseSpecialPower(FrameUnit *unit, int);
extern void PushOfViewData(void);
extern void sceVu0ApplyMatrix(float *out, float (*m)[4], float *in);
extern int rand(void);

typedef float NaVector[4] __attribute__((aligned(16)));

#define LIFE(u) (*(short *)&(u)->bytes[18])
#define LIFE_MAX(u) (*(short *)&(u)->bytes[16])

int normal_action(FrameUnit *u)
{
    NaVector d, pos, v;
    Frame *f = &u->frame;
    int input = 1;
    int next = 511;
    int change;
    float diff, blend;

    if (f->input_direction == PI2)
        input = 0;
    {
        float t = f->input_direction - f->angle;

        if (t > PI)
            diff = t - PI2;
        else {
            diff = t;
            if (diff <= -PI)
                diff += PI2;
        }
    }
    blend = f->current;
    change = 1;
    if (input && (((MotionBits *)f->entry)->bits & 0x420) == 0x20) {
        float ms, mc, is, ic, x, z, d;

        ee_vu0_sincos(f->move_angle, &ms, &mc);
        ee_vu0_sincos(f->input_direction, &is, &ic);
        x = f->move_speed * ms + is * PAL_SCALE(0.2f);
        z = f->move_speed * mc + ic * PAL_SCALE(0.2f);
        v[0] = x;
        v[2] = z;
        f->move_angle = ee_vu0_atan2(x, z);
        d = x * x + z * z;
        f->move_speed = (ee_vu0_sqrt(d) < PAL_SCALE(12.0f)) ? ee_vu0_sqrt(d) : PAL_SCALE(12.0f);
    }
    if ((f->controls & 0x20) && (f->entry->flags & 8)) {
        float speed, x, y, z;

        ee_vsub_xyzw(v, &f->pivot_x, f->prev);
        x = v[0];
        y = v[1];
        z = v[2];
        f->move_speed = ee_vu0_sqrt(x * x + y * y + z * z);
        if (ee_fabs_mask(f->move_speed) < 1.0f)
            f->move_speed = 0.0f;
        speed = f->move_speed;
        if (speed != 0.0f)
            f->move_angle = ee_vu0_atan2(x, z);
        if (input) {
            f->move_angle = f->input_direction;
            f->move_speed = speed + 4.0f;
        }
        next = 11;
        f->vy = PAL_SCALE(14.0f);
    }
    if ((f->controls & 4) && LIFE(u) < LIFE_MAX(u)) {
        if (f->entry->flags & 8) {
            next = 123;
            f->charge = 0;
        } else if ((((MotionBits *)f->entry)->bits & 0x08000004) == 0x08000004) {
            f->charge = 0;
            next = 124;
        } else {
            goto no_charge;
        }
        if (!u->bytes[23])
            msSeOnId(0, 30, 80, 64, 60, 1);
    no_charge:;
    }
    if (f->controls & 0x20) {
        Frame *horse = f->rider;

        if (horse && f->motion == 81 && (horse->entry->flags & 1)) {
            ee_copy16(pos, &horse->x);
            dismount_horse(u);
            ee_copy16(&f->x, pos);
            next = 82;
        } else if (!horse && f->motion == 0) {
            pos[0] = f->pivot_x;
            pos[1] = f->base_y;
            pos[2] = f->pivot_z;
            horse = SearchHorse(pos);
            if (horse && RideHorse(u, horse)) {
                NaVector ofs = {100.0f, 0.0f, -12.55f, 1.0f};
                NaVector normal;
                float t;

                ee_vsub_xyzw(d, &f->pivot_x, &horse->pivot_x);
                diff = ee_vu0_atan2(d[0], d[2]);
                {
                    float w = diff - horse->angle;

                    if (w > PI)
                        t = w - PI2;
                    else {
                        t = w;
                        if (t <= -PI)
                            t += PI2;
                    }
                }
                diff = t;
                next = 79;
                if (diff < 0.0f) {
                    f->angle = horse->angle + 1.5707964f;
                } else {
                    next = 80;
                    f->angle = horse->angle - 1.5707964f;
                    ofs[0] = -ofs[0];
                }
                sceVu0ApplyMatrix(ofs, horse->matrix[BUF], ofs);
                if (CollisionDetectLine(pos, normal, &f->pivot_x, ofs, !u->bytes[23] ? 2 : 1))
                    ee_copy16(ofs, pos);
                ee_vsub_xyzw(ofs, ofs, &f->pivot_x);
                f->rider = horse;
                f->direction = f->angle;
                f->x += ofs[0];
                f->z += ofs[2];
                f->step = 0.0f;
            }
        }
    }
    if ((f->entry->flags & 2) && (f->controls & 0x4000))
        next = (f->entry->flags & 0x08000000) ? 88 : 6;
    if (f->entry->flags & 0x80) {
        if (input) {
            float t;

            if (diff > TURN_MAX)
                t = TURN_MAX;
            else if (diff < -TURN_MAX)
                t = -TURN_MAX;
            else
                t = diff;
            f->angle += t;
        } else {
            next = (f->entry->flags & 0x08000000) ? 81 : 0;
        }
    }
    if ((((MotionBits *)f->entry)->bits & 0x0a000000) == 0x02000000) {
        if (f->entry->flags < 0) {
            if (!(f->controls & 0x2000))
                next = 69;
        } else if (f->controls & 0x2000) {
            if (!u->bytes[23])
                PushOfViewData();
            next = 67;
            f->view_count = 0;
            f->view_base = f->angle;
            f->view_angle = f->angle;
            f->view_time = 0;
        }
    }
    if ((f->entry->flags & 0x04000000) && (f->controls & 7) && (u->bytes[23] || check_player_arrow())) {
        if (f->entry->flags & 0x08000000) {
            next = 100;
        } else if (f->controls & 1) {
            next = 74;
        } else if (f->next_motion != 75 && (f->controls & 2)) {
            next = 75;
            f->speed = PAL_SCALE(0.02f);
            blend = f->current + PAL_SCALE(1.0f);
            msSeOn3D(u->bytes[23] != 0, 22, 60, &f->pivot_x);
        } else if (LIFE(u) == LIFE_MAX(u) && (f->controls & 4)) {
            f->speed = 2.5f;
            next = 76;
            if (!u->bytes[23]) {
                NaVector atp;

                GetViewAtp(atp);
                effect_rambu_color(atp, u->bytes[41]);
                SetVibration(1, 40, 255);
                SetVibration(0, 60, 1);
            }
            LIFE(u) -= 100;
            msSeOn3D(u->bytes[23] != 0, 23, rand() % 4 + 58, &f->pivot_x);
        }
    }
    if (next == 511) {
        switch (f->motion) {
        case 0: case 120: case 121: case 122:
            if (input) {
                next = 1;
                if (!(ee_fabs_mask(diff) <= 0.7853982f)) {
                    if (ee_fabs_mask(diff) >= 2.3561945f)
                        next = 2;
                    else if (diff > 0.7853982f)
                        next = 4;
                    else
                        next = 3;
                }
                f->direction = f->input_direction;
                f->step = 3.0f;
            }
            break;
        case 81:
            if (f->rider && input && (f->rider->entry->flags & 1)) {
                next = 83;
                if (!(ee_fabs_mask(diff) <= 0.7853982f)) {
                    if (ee_fabs_mask(diff) >= 2.3561945f)
                        next = 84;
                    else if (diff > 0.7853982f)
                        next = 86;
                    else
                        next = 85;
                }
                f->direction = f->input_direction;
                f->step = 3.0f;
            }
            break;
        case 1: case 2: case 3: case 4:
            if (!input)
                next = 0;
            break;
        case 6:
            if (f->controls & 0x4000) {
                if (input) {
                    next = (f->controls & 0x10000) ? 112 : 7;
                    if (!(ee_fabs_mask(diff) <= 0.7853982f)) {
                        if (ee_fabs_mask(diff) >= 2.3561945f)
                            next += 1;
                        else if (diff > 0.7853982f)
                            next += 3;
                        else
                            next += 2;
                    }
                }
            } else {
                next = 0;
            }
            break;
        case 7: case 8: case 9: case 10:
        case 112: case 113: case 114: case 115:
            next = 0;
            if (f->controls & 0x4000) {
                if (input) {
                    next = (f->controls & 0x10000) ? MOD_PICK(AI_ATTACKS, 112, 128) : 7;   /* AI ATTACKS INSTEAD OF AI WALK (0x22c5ec to 0x22c660) */
                    if (!(ee_fabs_mask(diff) <= 0.7853982f)) {
                        if (ee_fabs_mask(diff) >= 2.3561945f)
                            next += MOD_PICK(AI_ATTACKS, 1, 0);
                        else if (diff > 0.7853982f)
                            next += MOD_PICK(AI_ATTACKS, 3, 0);
                        else
                            next += MOD_PICK(AI_ATTACKS, 2, 0);
                    }
                    f->move_angle = f->input_direction;
                    if (next == f->motion)
                        next = 511;
                } else {
                    next = 6;
                }
            }
            break;
        case 11:
            if (f->vy == PAL_SCALE(14.0f) - PAL_SCALE(1.0f) && (f->controls & 0x8000))
                f->vy = PAL_SCALE(14.0f);
#if DW2_PAL
            if (AT_LAST_FRAME(f)) {
#else
            if (f->current == FRAMES(f) - f->speed) {
#endif
                change = 0;
                next = f->entry->next;
                blend = -f->vy;
            }
            break;
        case 51:
            if ((float)f->hold >= 15300.0f || f->count >= 10)
                next = 52;
            break;
        case 47: case 48:
            if (!u->bytes[28]) {
                if (f->hold < 300) {
                    float hold;

                    if (!(f->controls & 0x3f) && !input)
                        break;
                    hold = f->hold;
                    if (!(hold >= 30.0f)) {
                        if (!(hold >= 10.0f) || f->count < 10)
                            break;
                    }
                }
                next = (f->motion == 47) ? 53 : 55;
            }
            break;
        case 68: case 70: case 71: case 72: case 73:
            next = 68;
            if ((f->controls & 0x4000) && input) {
                if (ee_fabs_mask(diff) <= 0.7853982f)
                    next = 70;
                else if (ee_fabs_mask(diff) >= 2.3561945f)
                    next = 71;
                else if (diff > 0.7853982f)
                    next = 73;
                else
                    next = 72;
                f->move_angle = f->input_direction;
            }
            if (next == f->motion)
                next = 511;
            break;
        case 89:
            if (!input)
                next = 88;
            /* fall through */
        case 88:
            if (!(f->controls & 0x4000))
                next = 81;
            else if (input)
                next = 89;
            break;
        case 123: case 124:
            if ((f->controls & 0x1000) && LIFE(u) < LIFE_MAX(u)) {
#if DW2_PAL
                if (++f->charge > DW2_FRAMES(30) && !((f->charge - 30) & 3))
#else
                if (++f->charge >= 31 && !((f->charge - 30) & 3))
#endif
                    IncreaseSpecialPower(u, 1);
            } else {
                next = (f->entry->flags & 0x08000000) ? 81 : f->alt_motion;
            }
            break;
        case 76:
            if (!LIFE(u))
                next = 77;
            else if (!(f->controls & 0x1000))
                next = 77;
#if DW2_PAL
            else if (!u->bytes[23] && fptosi(f->current / 1.2f) == 1 && !check_player_arrow())
#else
            else if (!u->bytes[23] && f->current == f->speed && !check_player_arrow())
#endif
                next = 77;
            break;
        case 108:
#if DW2_PAL
            if (AT_LAST_FRAME(f)) {
#else
            if (f->current == FRAMES(f) - f->speed) {
#endif
                Frame *p = f->partner;

                next = (p->count < f->count) ? 109 : 110;
                f->partner = 0;
                break;
            }
            if (f->controls & 7)
                f->count++;
            break;
        case 107:
#if DW2_PAL
            if (fptosi(f->current / 1.2f) == DW2_FRAMES(27)) {
#else
            if (f->current == 27.0f) {
#endif
                Frame *p = f->partner;

                if (f->count < p->count)
                    next = 110;
                f->partner = 0;
            }
            /* fall through */
        case 103: case 105:
            if (f->controls & 7)
                f->count++;
            break;
        }
        if (next == 511)
            return 0;
    }
    if (change) {
        f->next_motion = next;
        f->end = (FRAMES(f) < blend) ? FRAMES(f) : blend;
    } else {
        set_motion(blend, next, f);
    }
    return 1;
}
