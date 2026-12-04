#include "022_object.h"

typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef float f32;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the actor is the unit's motion frame (021_frame.h's Frame: its motion at 0x58, its angles at 0x60 on
   x86-64); the player's 0x0c is before its pointers */
#define DW2_BOW(o) (__SIZEOF_POINTER__ == 4 ? (o) : (o) == 0x3C ? 0x58 : (o) == 0x40 ? 0x60 : (o) == 0x44 ? 0x64 : (o))
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + DW2_BOW(offset)))
#else
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

typedef struct BowAimSettings {
    struct GameStatus common;
    int invert_horizontal;
} BowAimSettings;

/* FAKEMATCH: the original tail-calls BowLockOn(player) with the player still in a0 and no argument move
   in the jump delay slot; an unprototyped declaration and an argument-less call reproduce that.
   PC: an argument is a stack word that somebody has to write. The call without one made BowLockOn read whatever
   lay there as its player (the first time the bow was aimed with nothing locked: a crash), so the PC build
   passes the player, which is what the PS2's register holds. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void BowLockOn(BowPlayer *player);
#define BOW_LOCK_ON(p) BowLockOn(p)
#else
extern void BowLockOn();
#define BOW_LOCK_ON(p) BowLockOn()
#endif

#define BOW_PI 3.1415927f
#define BOW_PI2 6.2831855f

void BowAiming(BowPlayer *player)
{
    BowActor *actor = player->actor;
    float base, aim;
    /* One wrapped-delta variable serves both axes. */
    f32 temp_f2_3, temp_f1_2, temp_f2_4, wrapped_delta, var_f2;

    if (M2C_FIELD(actor, s16 *, 0x3C) == 0x4C) {
        player->lock = 0;
    } else if (M2C_FIELD(player, s64 *, 8) == 0) {
        BOW_LOCK_ON(player);
        return;
    } else {
        player->lock = 0;
    }
    if (((const BowAimSettings *)&gstatus)->invert_horizontal == 1)
        actor->aim_x -= (float)M2C_FIELD(player, s32 *, 0xC) / 127.0f * BOW_PI / 180.0f;
    else
        actor->aim_x += (float)M2C_FIELD(player, s32 *, 0xC) / 127.0f * BOW_PI / 180.0f;
    {
        float yaw = M2C_FIELD(actor, f32 *, 0x40);
        aim = actor->aim_x - yaw;
    }
    base = M2C_FIELD(actor, f32 *, 0x40);
    if (aim > BOW_PI) {
        wrapped_delta = aim - BOW_PI2;
    } else {
        wrapped_delta = aim;
        if (wrapped_delta <= -BOW_PI)
            wrapped_delta += BOW_PI2;
    }
    if (wrapped_delta < -0.5235988f)
    {
        float t = base - 0.5235988f, r;
        if (t > BOW_PI) {
            r = t - BOW_PI2;
        } else {
            r = t;
            if (r <= -BOW_PI)
                r += BOW_PI2;
        }
        actor->aim_x = r;
    }
    else if (wrapped_delta > 0.5235988f)
    {
        float t = base + 0.5235988f, r;
        if (t > BOW_PI) {
            r = t - BOW_PI2;
        } else {
            r = t;
            if (r <= -BOW_PI)
                r += BOW_PI2;
        }
        actor->aim_x = r;
    }
    temp_f1_2 = actor->aim_y + ((((f32) (s32) M2C_FIELD(player, s64 *, 8) / 127.0f) * 3.1415927f) / 180.0f);
    temp_f2_4 = temp_f1_2 - M2C_FIELD(actor, f32 *, 0x44);
    temp_f2_3 = M2C_FIELD(actor, f32 *, 0x44);
    actor->aim_y = temp_f1_2;
    if (temp_f2_4 > 3.1415927f) {
        wrapped_delta = temp_f2_4 - 6.2831855f;
    } else {
        wrapped_delta = temp_f2_4;
        if (wrapped_delta <= -3.1415927f) {
            wrapped_delta += 6.2831855f;
        }
    }
    if (wrapped_delta < -0.7853982f) {
        var_f2 = temp_f2_3 - 0.7853982f;
        if (var_f2 > 3.1415927f)
            goto block_35;
        goto block_36;
    }
    if (wrapped_delta > 0.7853982f) {
        var_f2 = temp_f2_3 + 0.7853982f;
        if (var_f2 > 3.1415927f) {
block_35:
            var_f2 -= 6.2831855f;
        } else {
block_36:
            if (var_f2 <= -3.1415927f) {
                var_f2 += 6.2831855f;
            }
        }
block_38:
        actor->aim_y = var_f2;
    }
}
