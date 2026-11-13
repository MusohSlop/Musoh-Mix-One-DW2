/* set_damage0: apply one attack hit of unit u on unit v (damage, reaction motion, knock-back).
   wave6/big5d: first draft from m2c, layouts from kill_unit (026) and the 028 Motion block. */
#include "ee_macros.h"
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
typedef struct DmgResult { int damage; float rate; int stagger; } DmgResult;
extern DmgPlayer gPlayerData;
extern int gGameMode;
extern int fptosi(float), rand(void);
extern void change_attack_target(DmgUnit *, DmgUnit *), set_player_target(DmgUnit *);
extern void IncreaseSpecialPower(DmgUnit *, int), ChangeHP(DmgUnit *, int);
extern void SetViewOfKO_Spot(float *, float *), kill_unit(DmgUnit *, DmgUnit *, int);
extern void dismount_horse(DmgUnit *), set_motion(int, DmgMotion *, float), set_next_motion(int, DmgMotion *, float);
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
    DmgResult d;
    DmgMotion *um = &u->motion, *vm = &v->motion;
    float angle, a;
    int back, guard, dead, anim, bit;
    unsigned int *state;

    d.stagger = 0;
    ee_vsub_xyzw(diff, vm->pos, point);
    angle = ee_vu0_atan2(diff[0], diff[2]);
    a = angle - vm->angle;
    if (a > 3.1415927f) a -= 6.2831855f;
    else if (a <= -3.1415927f) a += 6.2831855f;
    back = 1;
    if (a > -1.5707964f && a < 1.5707964f) back = 0;

    bit = atk->flags & 0x100;
    if (bit) {
        d.damage = atk->damage;
        d.rate = 1.0f;
    } else {
        int *pdamage = &d.damage;
        float *prate = &d.rate;
        calc_damage(u, v, atk, bit, pdamage, prate);
    }
    if ((u->charid == 12 || u->charid == 20) && (atk->flags & 0x4000)) d.damage *= 2;
    if (!(atk->flags & 0x8000)) {
        change_attack_target(u, v);
        um->hitflags |= 2;
    }
    if (!u->type && u->side != v->side) set_player_target(v);
    dead = 0;
    if (!(atk->flags & 0x8000) && (*vm->state & 0x10) && back && d.damage <= 80) {
        guard = 1;
        anim = 96;
        if (!(*vm->state & 0x8000000)) {
            anim = d.damage <= 40 ? 16 : 49;
            vm->velocity = atk->guardvel;
            vm->dir = angle;
        }
    } else {
        if (um->kind != 136 && !(atk->flags & 0x8008) && v->maxhp) {
            int pct = v->hp * 100 / v->maxhp;
            int sp;
            if (pct < 30) sp = d.damage * 4;
            else if (pct < 60) sp = d.damage * 2;
            else sp = d.damage;
            IncreaseSpecialPower(v, sp);
            IncreaseSpecialPower(u, d.damage / 8);
        }
        if (!u->type) {
            v->hits++;
            if (gPlayerData.maxhits < v->hits) gPlayerData.maxhits = v->hits;
        }
        guard = 0;
        if (!(gGameMode & 0x10)) ChangeHP(v, -d.damage);
        vm->dir = angle;
        state = vm->state;
        vm->velocity = atk->velocity;
        vm->height = atk->height;
        if ((*state & 0x40000) && !(vm->anims[atk->anim].flags & 0x400)) {
            anim = back ? 37 : 38;
            vm->height = 10.0f;
            vm->velocity = vm->velocity / 10.0f;
        } else if (*state & 0x8000000) {
            anim = 92;
            if (vm->anims[atk->anim].flags & 0x400) {
                anim = 37;
                if (!atk->height) {
                    vm->velocity = 12.0f;
                    vm->height = 3.0f;
                }
            }
        } else if (*state & 0x20) {
            anim = atk->anim2;
            if (atk->flags & 0x800) {
                vm->velocity = vm->velocity / 10.0f;
                vm->height = !u->type ? 7.0f : 2.0f;
            } else if ((unsigned)(atk->anim - 25) < 2) {
                vm->height = vm->height - 20.0f;
                vm->velocity = 16.0f;
            } else {
                vm->height = atk->height * 0.5f;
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
                vm->velocity = 10.0f;
                vm->height = 8.0f;
            } else if (!(st & 0x40020) && !(vm->anims[anim].flags & 0x400)) {
                switch (rand() % 3) {
                case 0:
                    anim = 37;
                    vm->velocity = 10.0f;
                    vm->height = 8.0f;
                    break;
                case 1:
                    anim = 116;
                    vm->height = 0.0f;
                    vm->velocity = 30.0f;
                    break;
                default:
                    anim = 118;
                    vm->height = 0.0f;
                    vm->velocity = 30.0f;
                    break;
                }
                if (!back) anim++;
            }
        } else {
            unsigned short fl = atk->flags;
            if (fl & 0x4000) {
                if (*state & 0x40820) {
                    anim = back ? 37 : 38;
                    vm->velocity = 3.0f;
                    if ((unsigned)((unsigned short)vm->kind - 37) < 2) vm->height = 3.0f;
                    else vm->height = 8.0f;
                } else if (fl & 1) {
                    if (*state & 0x40020) {
                        anim = back ? 35 : 36;
                        vm->velocity = 10.0f;
                        vm->height = 8.0f;
                    }
                } else if (d.rate >= 2.0f || (*state & 0x8000000)) {
                    anim = back ? 35 : 36;
                    vm->velocity = 10.0f;
                    vm->height = 8.0f;
                }
            } else if (d.rate <= 0.5f && !(*state & 0x8040020) && !(fl & 0xc000)) {
                if ((fl & 1) || (vm->anims[atk->anim].flags & 0x400)) {
                    anim = back ? 17 : 18;
                    vm->velocity = 30.0f;
                } else {
                    anim = -1;
                    vm->velocity = 20.0f;
                    vm->stun = 5.0f;
                }
                vm->height = 0.0f;
                d.stagger = 1;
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
        if (dist < um->nearest && a >= -0.7853982f && a <= 0.7853982f) {
            um->nearestdir = angle;
            um->nearest = dist;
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
            float s = d.damage * 0.5f;
            if (guard) { s *= 0.5f; if (s < 0.0f) s = 0.0f; s = s > 10.0f ? 10.0f : s; }
            else { s = s < 0.0f ? 0.0f : s; s = s > 25.0f ? 25.0f : s; }
            vm->speed = len / (s + len);
        }
    }
    set_damage_effects(u, v, atk, guard, d.stagger);
}
