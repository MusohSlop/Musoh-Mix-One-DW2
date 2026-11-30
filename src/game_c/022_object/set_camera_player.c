#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "022_object.h"
#include "region.h"
#include "platform.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* the pad's work data (013_padfunc): at 0x10a the count of frames L1 has been held */
extern unsigned char g_aPadWorkData[];
#define L1_CENTRES (MOD_ON(L1_CAMERA) && (unsigned char)(g_aPadWorkData[0x10a] - 1) < 15)
#endif
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* port/src/camera.c: the right stick turns the view about the player, and lifts what the view aims at when it
   looks up further than the camera can come down */
extern void dw2_pc_camera_orbit(const float *target);
extern void dw2_pc_camera_aim(float *target);
#endif
#if DW2_PAL
extern int fptosi(float);
/* EU: the hit-spot camera fires on the 50 Hz frame count (frame / 1.2 == 1) instead of frame == speed */
#define AT_SPOT_FRAME(a) (fptosi((a)->frame / 1.2f) == 1)
#else
#define AT_SPOT_FRAME(a) ((a)->frame == (a)->speed)
#endif

void set_camera_player(Player *p)
{
    Actor *a = p->actor;
    ObjVec target;
    union { short motion; unsigned short code; } animation;

    animation.motion = a->motion;

    if ((unsigned)animation.code - 57 < 4) {
        StartWinOfView();
        return;
    }
    if ((unsigned short)(animation.code - 61) < 2) {
        StartLoseOfView();
        return;
    }
    if (!p->shift && a->ground - a->aim.f[1] >= 1000.0f)
        SetViewOfFall_Spot(&a->aim, &a->rot);
    else if (AT_SPOT_FRAME(a)) {
        if (a->motion == 132 || a->motion == 135)
            SetViewOfCharge_Spot(&a->aim, &a->rot);
        else if (a->motion == 103 || a->motion == 105)
            SetViewOfUtiai_Spot(&a->aim, &a->rot);
        else if (a->motion == 108)
            SetViewOfTsubazeri(&a->aim, &a->rot);
    }
    if (p->unit->dead) {
        DeadOfView_Target(&a->aim);
        return;
    }
    {
        int state_flags;

        if (p->actor->mount && p->actor->motion != 80 && p->actor->motion != 79) {
            if (!(gGameMode & 1024)
                && ((a->commands & 16384 && p->actor->mount->state->flags & 1) || (p->actor->mount->state->flags & 0x20100)))
                p->shift = 1;
            else if (p->actor->keys & 0xffffffff00000000ULL)
                p->shift = 0;
        } else if (p->actor->state->flags & 0x20100)
            p->shift = 1;
        else if ((gGameMode & 1024) || (p->actor->keys & 0xffffffff00000000ULL))
            p->shift = 0;
        target.f[0] = p->actor->pos.f[0];
        state_flags = p->actor->state->flags;
        target.f[1] = p->actor->pos.f[1] - 100.0f;
        target.f[2] = p->actor->pos.f[2];
        target.f[3] = 1.0f;
        if (state_flags < 0) {
            BowOfView_Target(&p->actor->aim, &p->actor->bow);
            return;
        }
        if (!(state_flags & 0x08000000) && p->actor->motion >= 128 && p->actor->frame < p->actor->action->frame
            && (p->actor->action->flags & 1)) {
            target.f[0] = p->actor->aim.f[0];
            target.f[2] = p->actor->aim.f[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            /* L1 CAMERA CENTRE WHILE FIGHTING (0x22e74c, 0x22e7e4): for the first quarter second L1 is held, the
               view swings behind the player as it does when he stands */
            if (L1_CENTRES)
                ShiftOfView_Target(&target, &p->actor->rot);
            else
#endif
            ChargeOfView_Target(&target, &p->actor->rot);
            return;
        }
#if DW2_PLATFORM == DW2_PLATFORM_PC
        if (!p->shift)
            dw2_pc_camera_orbit(target.f);
#endif
        if (p->shift) {
            if (p->actor->state->flags & 0x08000000)
                p->shift = !ShiftOfView_Target_h(&target, &p->actor->rot);
            else
                p->shift = !ShiftOfView_Target(&target, &p->actor->rot);
        } else {
            Actor *c = p->actor;

            if (!(c->state->flags & 1))
                ee_copy16(&target, &c->aim);
#if DW2_PLATFORM == DW2_PLATFORM_PC
            if (c->mount) {
                ObjVec aim;

                ee_copy16(&aim, &c->aim);
                dw2_pc_camera_aim(aim.f);
                ChaseOfView_Target_h(&aim, &c->rot);
            } else {
                dw2_pc_camera_aim(target.f);
                if (L1_CENTRES)
                    ShiftOfView_Target(&target, &c->rot);
                else
                    ChaseOfView_Target(&target, &c->rot);
            }
#else
            if (c->mount)
                ChaseOfView_Target_h(&c->aim, &c->rot);
            else
                ChaseOfView_Target(&target, &c->rot);
#endif
            p->shift = 0;
        }
    }
}
