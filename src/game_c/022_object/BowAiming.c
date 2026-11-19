#include "022_object.h"

typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef float f32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

typedef struct BowAimSettings {
    struct GameStatus common;
    int invert_horizontal;
} BowAimSettings;

extern void BowLockOn(BowPlayer *player);

void BowAiming(BowPlayer *player)
{
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    f32 negative_limit;
    BowActor *actor;

    actor = player->actor;
    if (M2C_FIELD(actor, s16 *, 0x3C) == 0x4C) {
        player->lock = 0;
        goto aim;
    }
    if (M2C_FIELD(player, s64 *, 8) == 0) {
        BowLockOn(player);
        return;
    }
    player->lock = 0;
aim:
    {
        temp_f1 = actor->aim_x;
        if (((const BowAimSettings *)&gstatus)->invert_horizontal == 1) {
            var_f1 = temp_f1 - ((((f32) M2C_FIELD(player, s32 *, 0xC) / 127.0f) * 3.1415927f) / 180.0f);
        } else {
            var_f1 = temp_f1 + ((((f32) M2C_FIELD(player, s32 *, 0xC) / 127.0f) * 3.1415927f) / 180.0f);
        }
        actor->aim_x = var_f1;
        temp_f0 = M2C_FIELD(actor, f32 *, 0x40);
        temp_f2 = actor->aim_x - temp_f0;
        if (temp_f2 > 3.1415927f) {
            var_f1_2 = temp_f2 - 6.2831855f;
        } else {
            var_f1_2 = temp_f2;
            if (var_f1_2 <= -3.1415927f) {
                var_f1_2 += 6.2831855f;
            }
        }
        if (var_f1_2 < -0.5235988f) {
            temp_f2_2 = temp_f0 - 0.5235988f;
            if (temp_f2_2 > 3.1415927f) {
                var_f1_3 = temp_f2_2 - 6.2831855f;
            } else {
                var_f1_3 = temp_f2_2;
                negative_limit = -3.1415927f;
                goto block_23;
            }
            goto block_25;
        }
        if (var_f1_2 > 0.5235988f) {
            var_f1_3 = temp_f0 + 0.5235988f;
            if (var_f1_3 > 3.1415927f) {
                var_f1_3 -= 6.2831855f;
            } else {
                negative_limit = -3.1415927f;
block_23:
                if (var_f1_3 <= negative_limit) {
                    var_f1_3 += 6.2831855f;
                }
            }
block_25:
            actor->aim_x = var_f1_3;
        }
        temp_f2_3 = M2C_FIELD(actor, f32 *, 0x44);
        temp_f1_2 = actor->aim_y + ((((f32) (s32) M2C_FIELD(player, s64 *, 8) / 127.0f) * 3.1415927f) / 180.0f);
        temp_f2_4 = temp_f1_2 - temp_f2_3;
        actor->aim_y = temp_f1_2;
        if (temp_f2_4 > 3.1415927f) {
            var_f1_4 = temp_f2_4 - 6.2831855f;
        } else {
            var_f1_4 = temp_f2_4;
            if (var_f1_4 <= -3.1415927f) {
                var_f1_4 += 6.2831855f;
            }
        }
        if (var_f1_4 < -0.7853982f) {
            var_f2 = temp_f2_3 - 0.7853982f;
            if (var_f2 > 3.1415927f)
                goto block_35;
            goto block_36;
        }
        if (var_f1_4 > 0.7853982f) {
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
}
