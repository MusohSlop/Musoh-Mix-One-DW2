#include "ee_macros.h"
#include "059_evefunc.h"

enum {
    GOBJ_HIDDEN = 0x20000,
    CATAPULT_RELEASE_TICK = 31
};

static __inline__ void make_attached_stone_matrix(Gobj *stone, Gobj *bucket, float *translation)
{
    sceVu0FVECTOR zero;

    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    zero[3] = 0.0f;
    ee_vu0_rotzyx_trans(stone->matrix, zero, translation);
    sceVu0MulMatrix(stone->matrix, bucket->matrix, stone->matrix);
}

void _EventCatapultExec(void)
{
    sceVu0FVECTOR v;
    struct Catapult *c;
    Gobj *arm, *bucket, *stone, *base;
    int i, n;
    float numerator, denominator;

    for (i = 0, c = _sMotEveData.catapult; i < 7; i++, c++) {
        if (!c->active) {
            continue;
        }
        n = c->count++;
        base = c->base;
        arm = c->arm;
        bucket = c->bucket;
        stone = c->stone;
        if (n < CATAPULT_RELEASE_TICK) {
            float square;
            denominator = 15.0f;
            square = (float)(n * n);
            numerator = square + square;
            goto arm_angle_ready;
        } else if (n > 32) {
            if (n < 73) {
                int remaining;
                float square;
                denominator = 40.0f;
                remaining = 72 - n;
                square = (float)(remaining * remaining);
                numerator = square * 3.0f;
                goto arm_angle_ready;
            }
        }
        goto arm_angle_done;
arm_angle_ready: {
        float degrees = numerator / denominator;
        arm->rotation[2] = degrees * 3.1415927410125732f / 180.0f;
    }
arm_angle_done:
        arm->rotation[2] = eve_normalize_angle(arm->rotation[2]);
        if (n < 21) {
            bucket->rotation[2] = 0.0f;
        } else if (n < 36) {
            int elapsed = n - 20;
            float square = (float)(elapsed * elapsed);
            float degrees = (square + square) / 3.0f;
            bucket->rotation[2] = degrees * 3.1415927410125732f / 180.0f;
            if (n == CATAPULT_RELEASE_TICK) {
                c->launched = 1;
            }
        } else if (n > 65) {
            if (n < 96) {
                int elapsed = n - 65;
                float square = (float)(elapsed * elapsed);
                float offset = square / 6.0f;
                float degrees = 150.0f - offset;
                bucket->rotation[2] = degrees * 3.1415927410125732f / 180.0f;
            }
        }
        {
            float angle = bucket->rotation[2];
            float result;
            if (angle > 3.1415927410125732f)
                result = angle - 6.2831854820251465f;
            else {
                result = angle;
                if (result <= -3.1415927410125732f)
                    result += 6.2831854820251465f;
            }
            bucket->rotation[2] = result;
        }
        v[0] = 0.0f;
        v[1] = -372.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        ee_vu0_rotzyx_trans(arm->matrix, arm->rotation, v);
        sceVu0MulMatrix(arm->matrix, base->matrix, arm->matrix);
        v[0] = -376.5f;
        v[1] = 184.5f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        ee_vu0_rotzyx_trans(bucket->matrix, bucket->rotation, v);
        sceVu0MulMatrix(bucket->matrix, arm->matrix, bucket->matrix);
        {
            int timer = c->timer;

            if (timer && (c->timer = timer - 1) == 0) {
                stone->flags |= GOBJ_HIDDEN;
            }
        }
        if (stone->flags & GOBJ_HIDDEN) {
            continue;
        }
        if (!c->launched) {
            v[0] = 0.0f;
            v[1] = 100.0f;
            v[2] = 0.0f;
            v[3] = 1.0f;
            make_attached_stone_matrix(stone, bucket, v);
        } else {
            sceVu0FMATRIX m;

            v[0] = 1.0f;
            v[1] = 0.0f;
            v[2] = 0.0f;
            v[3] = 0.0f;
            ee_unit_matrix(m);
            ee_vu0_rot_matrix_y(m, m, c->rot_y);
            ee_vu0_rot_matrix_z(m, m, c->rot_x);
            sceVu0ApplyMatrix(v, m, v);
            ee_vscale_xyz(v, v, c->speed);
            stone->matrix[3][0] += v[0];
            stone->matrix[3][1] += v[1];
            stone->matrix[3][2] += v[2];
        }
    }
}
