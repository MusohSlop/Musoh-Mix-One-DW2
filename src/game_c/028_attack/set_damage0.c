#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* set_damage0: apply one attack hit of unit u on unit v (damage, reaction motion, knock-back).
   wave6/big5d: first draft from m2c, layouts from kill_unit (026) and the 028 Motion block.
   big5f: damage/rate are separate addressable scalars and stagger a register local (reload spills it to 24(sp)). */
#include "ee_macros.h"
#include "region.h"
/* Europe (50 Hz): knock-back velocities x1.2, heights x1.1. */
#if DW2_PAL
#define PV(x) ((x) * 1.2f)
#define PH(x) ((x) * 1.1f)
#else
#define PV(x) (x)
#define PH(x) (x)
#endif
#define WRAP_ANGLE(result, value)              \
    if ((value) > 3.1415927f)                  \
        result = (value) - 6.2831855f;         \
    else {                                     \
        result = (value);                      \
        if (result <= -3.1415927f)             \
            result += 6.2831855f;              \
    }
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) : (v))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
typedef struct DmgAnim { unsigned int flags; int pad[3]; } DmgAnim;
typedef struct DmgClip { int pad; unsigned int length; } DmgClip;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct DmgMotion { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float frame, p4, speed, dir, velocity, height, knock, knockdir;
    DmgAnim *anims;
    unsigned int *state;
    char pad28[0]; void *dw2_p28[2];
    DmgClip *clip;
    char pad34[0]; void *dw2_p34;
    __INTPTR_TYPE__ horse;   /* (the horse it rides, pointer-sized) */
    short kind;
    char pad3e[2]; char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad3e_40[4];
    float angle;
    char pad48[120]; void *dw2_pc0[3]; char dw2_pad48_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad48_d0[128];
    float pos[4];
    char pad160[0x198 - 0x160];
    unsigned short hitflags;
    char pad19a[18]; void *dw2_p1ac; char dw2_pad19a_1b0[16];
    float stun, nearest, nearestdir;
} DmgMotion;
#else
typedef struct DmgMotion {
    float frame, p4, speed, dir, velocity, height, knock, knockdir;
    DmgAnim *anims;
    unsigned int *state;
    char pad28[8];
    DmgClip *clip;
    char pad34[4];
    int horse;
    short kind;
    char pad3e[6];
    float angle;
    char pad48[0x150 - 0x48];
    float pos[4];
    char pad160[0x198 - 0x160];
    unsigned short hitflags;
    char pad19a[0x1c0 - 0x19a];
    float stun, nearest, nearestdir;
} DmgMotion;
#endif
typedef struct DmgUnit {
    char pad0[0xc];
    short hp, pad0e, maxhp, pad12;
    unsigned char active, side, pad16, type;
    char pad18[4];
    unsigned char nokill, pad1d, level, defense;
    char pad20[6];
    unsigned char charid;
    char pad27[8];
    unsigned char hits;
    char pad30[0x20];
    DmgMotion motion;
} DmgUnit;
typedef struct DmgAttack {
    int pad0;
    unsigned short flags;
    char pad6[3];
    unsigned char power;
    char pada[3];
    signed char guardvel;
    char pade[2];
    signed char velocity, height;
    unsigned char anim, pad13, anim2;
    char pad15[7];
    int damage;
} DmgAttack;
typedef struct DmgPlayer { char pad0[0x16]; short maxhits; char pad18[8]; DmgUnit *unit; } DmgPlayer;
extern DmgPlayer gPlayerData;
extern int gGameMode;
extern int fptosi(float), rand(void);
extern void change_attack_target(DmgUnit *, DmgUnit *), set_player_target(DmgUnit *);
extern void IncreaseSpecialPower(DmgUnit *, int), ChangeHP(DmgUnit *, int);
extern void SetViewOfKO_Spot(float *, float *), kill_unit(DmgUnit *, DmgUnit *, int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void dismount_horse(DmgUnit *), set_motion(float, int, DmgMotion *), set_next_motion(int, DmgMotion *, float);
#define set_motion(m, v, f) (set_motion)(f, m, v)   /* PC: the definition takes the float first */
#else
extern void dismount_horse(DmgUnit *), set_motion(int, DmgMotion *, float), set_next_motion(int, DmgMotion *, float);
#endif
extern void set_damage_effects(DmgUnit *, DmgUnit *, DmgAttack *, int, int);

static __inline__ void calc_damage(DmgUnit *u, DmgUnit *v, DmgAttack *atk, int bit, int *damage, float *rate)
{
    float lv = u->level, df = v->defense;
    float r = lv * lv / df / df;
    int dmg = fptosi(r * atk->power);
    if (*v->motion.state & 0x20) { dmg /= 2; if (dmg <= bit) dmg = 1; }
    if (u->motion.hitflags & 4) dmg *= 2;
    if (v->motion.hitflags & 8) { dmg /= 2; if (dmg <= bit) dmg = 1; }
    if (u->type) {
        unsigned char t = v->type;
        if ((unsigned)(t - 1) < 3) { dmg /= 2; if (dmg <= bit) dmg = 1; }
        if (gPlayerData.unit->side != v->side && t == 1) {
            int hp = v->hp;
            if (hp - dmg < 100) {
                if (hp - 100 < dmg) dmg = hp - 100;
                if (dmg < 0) dmg = 0;
            }
        }
    }
    *rate = r;
    *damage = dmg;
}

void set_damage0(DmgUnit *u, DmgUnit *v, DmgAttack *atk, float *point)
{
    float diff[4] __attribute__((aligned(16)));
    int damage;
    float rate;
    DmgMotion *um = &u->motion, *vm = &v->motion;
    float angle, a;
    int back, guard, dead, anim, bit, stagger;

    stagger = 0;
    ee_vsub_xyzw(diff, vm->pos, point);
    angle = ee_vu0_atan2(diff[0], diff[2]);
    a = angle - vm->angle;
    if (a > 3.1415927f) a -= 6.2831855f;
    else if (a <= -3.1415927f) a += 6.2831855f;
    back = 1;
    if (a > -1.5707964f && a < 1.5707964f) back = 0;

    bit = atk->flags & 0x100;
    if (bit) {
        damage = atk->damage;
        rate = 1.0f;
    } else {
        calc_damage(u, v, atk, bit, &damage, &rate);
    }
    if ((u->charid == 12 || u->charid == 20) && (atk->flags & 0x4000)) damage *= 2;
    if (!(atk->flags & 0x8000)) {
        change_attack_target(u, v);
        um->hitflags |= 2;
    }
    if (!u->type && u->side != v->side) set_player_target(v);
    dead = 0;
    /* NO GUARD BREAKING (0x23ef0c, 0x23ef30): a guard holds whatever the damage, with the light guard's motion */
    if (!(atk->flags & 0x8000) && (*vm->state & 0x10) && back && MOD_PICK(NO_GUARD_BREAK, damage <= 80, 1)) {
        guard = 1;
        anim = 96;
        if (!(*vm->state & 0x8000000)) {
            anim = MOD_PICK(NO_GUARD_BREAK, damage <= 40, 1) ? 16 : 49;
            vm->velocity = PV(atk->guardvel);
            vm->dir = angle;
        }
    } else {
        if (um->kind != 136 && !(atk->flags & 0x8008) && v->maxhp) {
            int sp = v->hp * 100 / v->maxhp;
            if (sp < 30) sp = damage * 4;
            else if (sp < 60) sp = damage * 2;
            else sp = damage;
            IncreaseSpecialPower(v, sp);
            IncreaseSpecialPower(u, damage / 8);
        }
        if (!u->type) {
            v->hits++;
            if (v->hits > gPlayerData.maxhits) gPlayerData.maxhits = v->hits;
        }
        guard = 0;
        if (!(gGameMode & 0x10)) ChangeHP(v, -damage);
        vm->dir = angle;
        vm->velocity = PV(atk->velocity);
        vm->height = PH(atk->height);
        if ((*vm->state & 0x40000) && !(vm->anims[atk->anim].flags & 0x400)) {
            anim = back ? 37 : 38;
            vm->height = PH(10.0f);
            vm->velocity = vm->velocity / 10.0f;
        } else if (*vm->state & 0x8000000) {
            anim = 92;
            if (vm->anims[atk->anim].flags & 0x400) {
                anim = 37;
                if (!atk->height) {
                    vm->velocity = PV(12.0f);
                    vm->height = PH(3.0f);
                }
            }
        } else if (*vm->state & 0x20) {
            anim = atk->anim2;
            if (atk->flags & 0x800) {
                vm->velocity = vm->velocity / 10.0f;
                /* PLAYER JUGGLE, CPU JUGGLE (0x23f164, 0x23f160): everyone launches as the player does, or as
                   the computer's units do */
                vm->height = MOD_IF(MOD_ON(PLAYER_JUGGLE) || MOD_ON(CPU_JUGGLE), !u->type, MOD_ON(PLAYER_JUGGLE))
                             ? PH(7.0f) : PH(2.0f);
            } else if ((unsigned)(atk->anim - 25) < 2) {
                vm->height = vm->height - PH(20.0f);
                vm->velocity = PV(16.0f);
            } else {
                vm->height = PH(atk->height) * 0.5f;
            }
        } else {
            anim = atk->anim;
        }
        if (!back) anim++;
        if (v->hp <= 0) {
            unsigned int st;
            dead = 1;
            if (!v->nokill) {
                if (!u->type && v->type < 5) SetViewOfKO_Spot(vm->pos, diff);
                kill_unit(u, v, atk->flags & 0x8000);
            }
            st = *vm->state;
            if (st & 0x8000000) {
                anim = back ? 37 : 38;
                vm->velocity = PV(10.0f);
                vm->height = PH(8.0f);
            } else if (!(st & 0x40020) && !(vm->anims[anim].flags & 0x400)) {
                switch (rand() % 3) {
                case 0:
                    anim = 37;
                    vm->velocity = PV(10.0f);
                    vm->height = PH(8.0f);
                    break;
                case 1:
                    anim = 116;
                    vm->height = 0.0f;
                    vm->velocity = PV(30.0f);
                    break;
                default:
                    anim = 118;
                    vm->height = 0.0f;
                    vm->velocity = PV(30.0f);
                    break;
                }
                if (!back) anim++;
            }
        } else {
            unsigned short fl = atk->flags;
            if (fl & 0x4000) {
                if (*vm->state & 0x40820) {
                    anim = back ? 37 : 38;
                    vm->velocity = PV(3.0f);
                    if ((unsigned)((unsigned short)vm->kind - 37) < 2) vm->height = PH(3.0f);
                    else vm->height = PH(8.0f);
                } else if (fl & 1) {
                    if (*vm->state & 0x40020) {
                        anim = back ? 35 : 36;
                        vm->velocity = PV(10.0f);
                        vm->height = PH(8.0f);
                    }
                } else if (rate >= 2.0f || (*vm->state & 0x8000000)) {
                    anim = back ? 35 : 36;
                    vm->velocity = PV(10.0f);
                    vm->height = PH(8.0f);
                }
            } else if (rate <= 0.5f && !(*vm->state & 0x8040020) && !(fl & 0xc000)) {
                if ((fl & 1) || (vm->anims[atk->anim].flags & 0x400)) {
                    anim = back ? 17 : 18;
                    vm->velocity = PV(30.0f);
                } else {
                    anim = -1;
                    vm->velocity = PV(20.0f);
                    vm->stun = 5.0f;
                }
                vm->height = 0.0f;
                stagger = 1;
            }
        }
    }
    if (!(atk->flags & 0x4000) && !(vm->anims[anim].flags & 0x40020)) {
        float t = vm->angle - angle;
        WRAP_ANGLE(a, t);
        if (ee_fabs_mask(a) >= 1.5707964f) {
            WRAP_ANGLE(vm->knockdir, angle + 3.1415927f);
        } else {
            vm->knockdir = angle;
        }
        vm->knock = 10.0f;
    } else {
        vm->knock = 0.0f;
        vm->knockdir = vm->angle;
    }
    if (!dead && !(atk->flags & 0xc000)) {
        float dist;
        float t = angle - um->angle;
        WRAP_ANGLE(a, t);
        dist = ee_vu0_dist2d(vm->pos, um->pos);
        /* NO TURN LOCK (0x23f604): the attacker does not keep facing the nearest one it has hit */
        if (MOD_PICK(NO_TURNLOCK, dist < um->nearest, 0) && a >= -0.7853982f && a <= 0.7853982f) {
            um->nearest = dist;
            um->nearestdir = angle;
        }
    }
    if (anim != -1) {
        if (vm->horse && !(vm->anims[anim].flags & 0x8000000)) {
            dismount_horse(v);
            set_motion(anim, vm, 0.0f);
        } else {
            set_next_motion(anim, vm, vm->frame);
        }
        if (!(vm->anims[anim].flags & 0x400)) {
            float len = vm->clip->length;
            float s = damage * 0.5f;
            if (guard) { s *= 0.5f; if (s < 0.0f) s = 0.0f; s = s > 10.0f ? 10.0f : s; }
            else { s = s < 0.0f ? 0.0f : s; s = s > 25.0f ? 25.0f : s; }
            vm->speed = len / (s + len);
        }
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* HIT SPARKS FOR EVERYONE (set_damage_effects, 0x23e864 and 0x23e89c): the target counts as the player's
           where the effect is chosen, so the full spark is made; the two light effects ask this while it runs
           (effect_hit_light, effect_gurd_light) */
        extern int dw2_mod_sparks;
        dw2_mod_sparks = MOD_ON(CPU_HIT_SPARKS);
        set_damage_effects(u, v, atk, guard, stagger);
        dw2_mod_sparks = 0;
    }
#else
    set_damage_effects(u, v, atk, guard, stagger);
#endif
}
